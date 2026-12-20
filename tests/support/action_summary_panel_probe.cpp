#include <caocao/native/action_summary_panel.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t found = 0;
  std::uint32_t unit = 0;
  std::uint32_t team = 0;
  std::uint32_t score = 0;
  std::uint32_t mode = 0;
  std::uint32_t identifier = 0;
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open summary vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 7U) throw std::runtime_error("bad summary row");
    Vector vector;
    vector.name = fields[0];
    vector.found = number(fields[1]);
    vector.unit = number(fields[2]);
    vector.team = number(fields[3]);
    vector.score = number(fields[4]);
    vector.mode = number(fields[5]);
    vector.identifier = number(fields[6]);
    vectors.push_back(vector);
  }
  return vectors;
}

const Vector* current = nullptr;
std::string events;

void event(const std::string& text) { events += text + '/'; }

std::string hex_text(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto* cursor = reinterpret_cast<const unsigned char*>(text);
       *cursor != 0; ++cursor) {
    stream << std::setw(2) << static_cast<unsigned int>(*cursor);
  }
  return stream.str();
}

std::uintptr_t control_pointer(std::int32_t id) {
  return 0x700000U + static_cast<std::uint32_t>(id) * 4U;
}

std::int32_t control_id(void* window) {
  const auto pointer = reinterpret_cast<std::uintptr_t>(window);
  return static_cast<std::int32_t>((pointer - 0x700000U) / 4U);
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x566 && current->found == 0U) return nullptr;
  return reinterpret_cast<void*>(control_pointer(id));
}

std::uint32_t __stdcall set_item_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint32_t __stdcall set_item_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + hex_text(text));
  return 1;
}

std::int32_t __stdcall redraw(
    void* window, const void*, void*, std::uint32_t flags) noexcept {
  event("r=" + std::to_string(control_id(window)) + ':' +
        std::to_string(flags));
  return 1;
}

std::uint8_t __fastcall find_unit(
    const std::uint16_t* identifier, void*) noexcept {
  event("f=" + std::to_string(current->unit) + ':' +
        std::to_string(*identifier));
  return static_cast<std::uint8_t>(current->unit);
}

std::uint8_t __fastcall score(const void* record, void*) noexcept {
  const auto identifier = static_cast<const std::uint16_t*>(record);
  event("s=" + std::to_string(current->score) + ':' +
        std::to_string(*identifier));
  return static_cast<std::uint8_t>(current->score);
}

const void* __cdecl unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(0x620000U + index * 0x24U);
}

std::uint8_t __fastcall team(const void*, void*) noexcept {
  event("t=" + std::to_string(current->unit) + ':' +
        std::to_string(current->team));
  return static_cast<std::uint8_t>(current->team);
}

std::uint32_t __cdecl mode() noexcept {
  return differential_action_summary_mode_48e9a8();
}

void install_hooks() {
  auto& hooks = action_summary_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.set_dlg_item_int = &set_item_int;
  hooks.set_dlg_item_text = &set_item_text;
  hooks.redraw_window = &redraw;
  hooks.find_unit = &find_unit;
  hooks.action_score = &score;
  hooks.unit_record = &unit_record;
  hooks.unit_team = &team;
  hooks.summary_mode = &mode;
}

std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  set_differential_action_summary_mode_48e9a8(vector.mode);
  std::uint16_t record[8] = {
      static_cast<std::uint16_t>(vector.identifier), 0, 0, 0,
      0, 0, 0, 0};
  refresh_action_summary_panel_476987(
      record, nullptr, reinterpret_cast<void*>(0x600000U));
  return "name=" + vector.name + " mode=" +
      std::to_string(differential_action_summary_mode_48e9a8()) +
      " events=" + events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install_hooks();
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    reset_action_summary_panel_dependencies();
    set_differential_action_summary_mode_48e9a8(0U);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
