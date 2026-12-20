#include <caocao/native/action_detail_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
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
  std::array<std::uint32_t, 3> units{};
  std::array<std::uint32_t, 3> values{};
  std::array<std::uint32_t, 3> colors{};
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open detail vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11U) throw std::runtime_error("bad detail row");
    Vector vector;
    vector.name = fields[0];
    vector.found = number(fields[1]);
    for (std::size_t index = 0; index < 3; ++index) {
      vector.units[index] = number(fields[2 + index * 3]);
      vector.values[index] = number(fields[3 + index * 3]);
      vector.colors[index] = number(fields[4 + index * 3]);
    }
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

std::int32_t unit_from_entry(const void* entry) {
  const auto address = reinterpret_cast<std::uintptr_t>(entry);
  return static_cast<std::int32_t>((address - 0x004A1140U) / 0x19U);
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x56F && current->found == 0U) return nullptr;
  return reinterpret_cast<void*>(control_pointer(id));
}

std::int32_t __stdcall show_window(
    void* control, std::int32_t command) noexcept {
  const auto id = (reinterpret_cast<std::uintptr_t>(control) - 0x700000U) / 4U;
  event("s=" + std::to_string(id) + ':' + std::to_string(command));
  return 1;
}

std::uint32_t __stdcall set_item_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + hex_text(text));
  return 1;
}

std::int32_t __stdcall set_window_text(
    void* control, const char* text) noexcept {
  const auto id = (reinterpret_cast<std::uintptr_t>(control) - 0x700000U) / 4U;
  event("n=" + std::to_string(id) + ':' + hex_text(text));
  return 1;
}

std::uint32_t __stdcall set_item_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::int32_t __stdcall redraw(
    void* window, const void*, void*, std::uint32_t flags) noexcept {
  const auto id = (reinterpret_cast<std::uintptr_t>(window) - 0x700000U) / 4U;
  event("r=" + std::to_string(id) + ':' + std::to_string(flags));
  return 1;
}

std::uint8_t __fastcall record_unit(
    const void*, void*, std::uint32_t index) noexcept {
  event("u=" + std::to_string(index) + ':' +
        std::to_string(current->units[index]));
  return static_cast<std::uint8_t>(current->units[index]);
}

std::uint8_t __fastcall record_value(
    const void*, void*, std::uint32_t index) noexcept {
  event("v=" + std::to_string(index) + ':' +
        std::to_string(current->values[index]));
  return static_cast<std::uint8_t>(current->values[index]);
}

void* __fastcall resolve_entry(const void* entry, void*) noexcept {
  const auto unit = unit_from_entry(entry);
  event("e=" + std::to_string(unit));
  return reinterpret_cast<void*>(0x610000U + unit * 0x20U);
}

void __cdecl format_entry_text(
    char* output, const char* format, const void* entry) noexcept {
  const auto pointer = reinterpret_cast<std::uintptr_t>(entry);
  if (pointer >= 0x610000U && pointer < 0x610000U + 0x68U * 0x20U) {
    const auto unit = static_cast<int>((pointer - 0x610000U) / 0x20U);
    const char token[3] = {'E', static_cast<char>('0' + unit % 10), '\0'};
    std::snprintf(output, 256, format, token);
    return;
  }
  std::snprintf(output, 256, format, static_cast<const char*>(entry));
}

void __fastcall format_unit_text(
    void*, void*, char* output, std::uint32_t unit,
    std::uint32_t value) noexcept {
  event("d=" + std::to_string(unit) + ':' + std::to_string(value));
  output[0] = 'D';
  output[1] = static_cast<char>('0' + unit % 10);
  output[2] = '\0';
}

std::uint8_t __fastcall color_field(
    const void* entry, void*) noexcept {
  const auto unit = unit_from_entry(entry);
  std::size_t row = 0;
  while (row < current->units.size() &&
         current->units[row] != static_cast<std::uint32_t>(unit)) {
    ++row;
  }
  const auto color = row < current->colors.size() ? current->colors[row] : 0U;
  event("c=" + std::to_string(unit) + ':' + std::to_string(color));
  return static_cast<std::uint8_t>(color);
}

void __fastcall set_color(
    void* object, void*, std::uint32_t value) noexcept {
  std::ostringstream address;
  address << std::hex << std::setw(8) << std::setfill('0')
          << reinterpret_cast<std::uintptr_t>(object);
  event("k=" + address.str() + ':' + std::to_string(value));
}

void install_hooks() {
  auto& hooks = action_detail_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.show_window = &show_window;
  hooks.set_window_text = &set_window_text;
  hooks.set_dlg_item_text = &set_item_text;
  hooks.set_dlg_item_int = &set_item_int;
  hooks.redraw_window = &redraw;
  hooks.record_unit = &record_unit;
  hooks.record_value = &record_value;
  hooks.resolve_entry = &resolve_entry;
  hooks.format_entry_text = &format_entry_text;
  hooks.format_unit_text = &format_unit_text;
  hooks.color_field = &color_field;
  hooks.set_color = &set_color;
}

std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::array<std::uint8_t, 0x48> record{};
  for (std::size_t index = 0; index < 3; ++index) {
    record[0x2E + index * 3] = static_cast<std::uint8_t>(vector.units[index]);
    record[0x2F + index * 3] = static_cast<std::uint8_t>(vector.values[index]);
  }
  refresh_action_detail_panel_476eab(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install_hooks();
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    reset_action_detail_panel_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
