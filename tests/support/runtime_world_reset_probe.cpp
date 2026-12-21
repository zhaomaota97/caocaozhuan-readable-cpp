#include <caocao/native/runtime_world_reset.hpp>
#include <caocao/native/game_status.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
struct Vector {
  std::string name;
  std::uint32_t seed_mask;
  std::uint16_t seed_selected;
  std::uint16_t seed_mode;
  std::uint32_t loaded_cursor;
  std::uint32_t saved_cursor;
  std::uint32_t second_cursor_return;
};

struct Runtime {
  const Vector* vector = nullptr;
  std::size_t cursor_calls = 0;
  std::string trace;
};

Runtime runtime;

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("bad hex value");
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<std::string> split_row(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("vector file missing");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto field = split_row(line);
    if (field.size() != 7) throw std::runtime_error("bad vector row");
    vectors.push_back({field[0], parse_hex(field[1]),
                       static_cast<std::uint16_t>(parse_hex(field[2])),
                       static_cast<std::uint16_t>(parse_hex(field[3])),
                       parse_hex(field[4]), parse_hex(field[5]),
                       parse_hex(field[6])});
  }
  return vectors;
}

std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

void event(const std::string& text) {
  if (!runtime.trace.empty()) runtime.trace.push_back('/');
  runtime.trace += text;
}

void* __stdcall load_cursor(void* instance, const void* name) noexcept {
  event("load:" + hex(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(instance)), 8) +
        ":" + hex(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(name)), 8) + ":" +
        hex(runtime.vector->loaded_cursor, 8));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(runtime.vector->loaded_cursor));
}

void* __stdcall set_cursor(void* cursor) noexcept {
  const auto returned = runtime.cursor_calls++ == 0
      ? runtime.vector->saved_cursor : runtime.vector->second_cursor_return;
  event("cursor:" + hex(static_cast<std::uint32_t>(
                           reinterpret_cast<std::uintptr_t>(cursor)), 8) +
        ":" + hex(returned, 8));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(returned));
}

void __cdecl reset_grid() noexcept { event("reset-grid"); }
void __cdecl generate_triangle() noexcept { event("triangle"); }
void __cdecl load_map() noexcept { event("map"); }
void __cdecl clear_globals() noexcept { event("globals"); }
void __cdecl finish_transition() noexcept { event("transition"); }

void run_case(const Vector& vector) {
  using namespace caocao::native;
  runtime = {};
  runtime.vector = &vector;

  set_status_action_mask_498070(vector.seed_mask);
  set_selected_status_record_word_49cee4(vector.seed_selected);
  set_status_mode_49cee0(vector.seed_mode);

  reset_runtime_world_reset_dependencies();
  auto& hooks = runtime_world_reset_dependencies();
  hooks.load_cursor_4863b0 = &load_cursor;
  hooks.set_cursor_486294 = &set_cursor;
  hooks.reset_map_grid_state_4297ca = &reset_grid;
  hooks.generate_triangle_table_427b5c = &generate_triangle;
  hooks.load_map_resource_428857 = &load_map;
  hooks.clear_initialization_globals_4297a8 = &clear_globals;
  hooks.finish_status_transition_42a054 = &finish_transition;

  reset_runtime_world_429ff6();

  const auto globals = global_state_snapshot();
  const auto status = game_status_snapshot();
  std::cout << "case=" << vector.name << " mask=" << hex(globals.value_498070, 8)
            << " selected=" << hex(status.selected_word_49cee4, 4)
            << " mode=" << hex(status.status_mode_49cee0, 4)
            << " trace=" << runtime.trace << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector : load_vectors(argv[1])) run_case(vector);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
