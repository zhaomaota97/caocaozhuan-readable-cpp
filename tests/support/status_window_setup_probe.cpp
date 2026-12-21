#include <caocao/native/status_window_setup.hpp>
#include <caocao/native/window_module_state.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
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
  std::uint32_t function;
  std::array<std::uint32_t, 4> handles;
  std::uint8_t byte10;
  std::int32_t wait_after_each;
  std::vector<std::uint32_t> creates;
  std::vector<std::uint32_t> peek200;
  std::vector<std::uint32_t> peek100;
  std::int32_t x;
  std::int32_t y;
  std::uint32_t selector;
  std::uint32_t first;
  std::uint32_t last;
  std::uint32_t module;
  std::uint32_t resource_id;
  std::uint32_t load_result;
  std::uint32_t refresh_result;
  std::uint32_t detach_result;
};

struct Runtime {
  const Vector* vector = nullptr;
  std::size_t create_index = 0;
  std::size_t peek200_index = 0;
  std::size_t peek100_index = 0;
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

std::int32_t parse_signed_hex(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

std::vector<std::uint32_t> parse_list(std::string text) {
  std::vector<std::uint32_t> values;
  if (text.empty() || text == "-") return values;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(',', start);
    values.push_back(parse_hex(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start)));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return values;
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
    if (field.size() != 18) throw std::runtime_error("bad vector row");
    const auto handles = parse_list(field[2]);
    if (handles.size() != 4) throw std::runtime_error("bad handles");
    vectors.push_back({
        field[0], parse_hex(field[1]),
        {handles[0], handles[1], handles[2], handles[3]},
        static_cast<std::uint8_t>(parse_hex(field[3])),
        parse_signed_hex(field[4]), parse_list(field[5]),
        parse_list(field[6]), parse_list(field[7]),
        parse_signed_hex(field[8]), parse_signed_hex(field[9]),
        parse_hex(field[10]), parse_hex(field[11]), parse_hex(field[12]),
        parse_hex(field[13]), parse_hex(field[14]), parse_hex(field[15]),
        parse_hex(field[16]), parse_hex(field[17])});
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

std::uint32_t next_peek_value(const Vector& vector, std::uint32_t first) {
  if (first == 0x200U) {
    if (runtime.peek200_index >= vector.peek200.size()) return 0;
    return vector.peek200[runtime.peek200_index++];
  }
  if (runtime.peek100_index >= vector.peek100.size()) return 0;
  return vector.peek100[runtime.peek100_index++];
}

std::intptr_t __stdcall create_dialog(
    void* instance, const char* resource, void* parent, void* procedure,
    std::intptr_t parameter) noexcept {
  const auto value = runtime.create_index < runtime.vector->creates.size()
      ? runtime.vector->creates[runtime.create_index++]
      : 0U;
  event("create:" + hex(static_cast<std::uint32_t>(
                            reinterpret_cast<std::uintptr_t>(instance)), 8) +
        ":" + hex(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(parent)), 8) +
        ":" + hex(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(resource)), 8) +
        ":" + hex(static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(procedure)), 8) +
        ":" + hex(static_cast<std::uint32_t>(parameter), 8) +
        ":" + hex(value, 8));
  return value;
}

std::int32_t __stdcall peek_message(
    caocao::native::NativeWindowMessage*, void* parent, std::uint32_t first,
    std::uint32_t last, std::uint32_t remove) noexcept {
  const auto value = next_peek_value(*runtime.vector, first);
  event("peek:" + hex(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(parent)), 8) +
        ":" + hex(first, 8) + ":" + hex(last, 8) + ":" +
        hex(remove, 8) + ":" + hex(value, 8));
  return static_cast<std::int32_t>(value);
}

std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  event("move:" + hex(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(window)), 8) +
        ":" + hex(static_cast<std::uint32_t>(x), 8) + ":" +
        hex(static_cast<std::uint32_t>(y), 8) + ":" +
        hex(static_cast<std::uint32_t>(width), 8) + ":" +
        hex(static_cast<std::uint32_t>(height), 8) + ":" +
        hex(static_cast<std::uint32_t>(repaint), 8));
  return 1;
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("show:" + hex(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(window)), 8) +
        ":" + hex(static_cast<std::uint32_t>(command), 8));
  return 1;
}

std::int32_t __stdcall redraw_window(
    void* window, void*, void*, std::uint32_t flags) noexcept {
  event("redraw:" + hex(static_cast<std::uint32_t>(
                           reinterpret_cast<std::uintptr_t>(window)), 8) +
        ":" + hex(flags, 8));
  return 1;
}

void __fastcall set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  (void)timing;
  event("deadline:4b1b18:" + hex(amount, 8));
}

void __cdecl wait_for_deadline() noexcept {
  event("wait");
}

std::uint32_t __cdecl rebuild_action_table() noexcept {
  event("rebuild");
  return 0x55U;
}

std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  event("end:" + hex(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(window)), 8) +
        ":" + hex(static_cast<std::uint32_t>(result), 8));
  return 1;
}

std::uint32_t load_surface_word(void* surface, std::size_t index) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<std::uint8_t*>(surface) + index * 4U,
              sizeof(value));
  return value;
}

void store_surface_word(
    void* surface, std::size_t index, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(surface) + index * 4U, &value,
              sizeof(value));
}

void* __fastcall initialize_surface(void* surface, void*) noexcept {
  for (std::size_t index = 0; index < 7; ++index) {
    store_surface_word(
        surface, index, static_cast<std::uint32_t>(0x11111111U + index));
  }
  event("init");
  return surface;
}

bool __fastcall load_surface(void* surface, void*, void* module,
                             std::uint32_t resource_id) noexcept {
  event("load:" + hex(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(module)), 8) +
        ":" + hex(resource_id, 8) + ":" +
        hex(load_surface_word(surface, 0), 8) + ":" +
        hex(load_surface_word(surface, 1), 8));
  return runtime.vector->load_result != 0U;
}

void* __fastcall refresh_surface(void* surface, void*) noexcept {
  event("refresh:" + hex(load_surface_word(surface, 0), 8));
  store_surface_word(surface, 0, 0x33333333U);
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      runtime.vector->refresh_result));
}

std::uint32_t __fastcall detach_surface(void* surface, void*) noexcept {
  event("detach:" + hex(load_surface_word(surface, 0), 8) + ":" +
        hex(load_surface_word(surface, 1), 8));
  store_surface_word(surface, 0, 0U);
  return runtime.vector->detach_result;
}

void __fastcall destroy_surface(void* surface, void*) noexcept {
  event("destroy:" + hex(load_surface_word(surface, 0), 8) + ":" +
        hex(load_surface_word(surface, 1), 8));
}

void run_case(const Vector& vector) {
  using namespace caocao::native;
  runtime = {};
  runtime.vector = &vector;
  caocao::native::set_dialog_instance(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x6000)));
  caocao::native::set_dialog_parent(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x7000)));
  caocao::native::set_program_instance_handle_4b6a60(vector.module);
  reset_status_window_dependencies();
  auto& hooks = status_window_dependencies();
  hooks.create_dialog_4862b0 = &create_dialog;
  hooks.peek_message_4862ac = &peek_message;
  hooks.move_window_4862bc = &move_window;
  hooks.show_window_4862e0 = &show_window;
  hooks.redraw_window_4862b4 = &redraw_window;
  hooks.set_deadline_403340 = &set_deadline;
  hooks.wait_42c4e0 = &wait_for_deadline;
  hooks.rebuild_action_table_4768c0 = &rebuild_action_table;
  hooks.end_dialog_4862d4 = &end_dialog;
  hooks.initialize_surface_40b830 = &initialize_surface;
  hooks.load_surface_40971d = &load_surface;
  hooks.refresh_surface_40a51c = &refresh_surface;
  hooks.detach_surface_4096f2 = &detach_surface;
  hooks.destroy_surface_40b890 = &destroy_surface;

  std::array<std::uint8_t, 0x40> object{};
  object.fill(0xcc);
  for (std::size_t index = 0; index < vector.handles.size(); ++index) {
    const auto handle = vector.handles[index];
    std::memcpy(object.data() + index * 4U, &handle, sizeof(handle));
  }
  object[0x10] = vector.byte10;

  std::uint32_t result = 0;
  if (vector.function == 0x00419eedU) {
    drain_status_window_messages_419eed(vector.first, vector.last);
  } else if (vector.function == 0x00419ec4U) {
    drain_status_window_message_classes_419ec4();
  } else if (vector.function == 0x00419f22U) {
    move_status_window_419f22(
        object.data(), 0U, 0U, vector.x, vector.y, vector.selector);
  } else if (vector.function == 0x00419d22U) {
    initialize_status_windows_419d22(
        object.data(), nullptr, vector.wait_after_each);
  } else if (vector.function == 0x00419fe2U) {
    close_status_dialogs_419fe2(object.data(), nullptr);
  } else if (vector.function == 0x004196ccU) {
    result = load_status_window_bitmap_4196cc(vector.resource_id);
  } else {
    throw std::runtime_error("unknown status-window function");
  }

  std::cout << "case=" << vector.name << " object=";
  for (const auto byte : object) {
    std::cout << hex(byte, 2);
  }
  std::cout << " trace=" << runtime.trace << " result=" << hex(result, 8)
            << '\n';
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
