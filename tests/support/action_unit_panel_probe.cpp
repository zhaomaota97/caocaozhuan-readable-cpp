#include <caocao/native/action_unit_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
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
  std::uint16_t status = 0;
  std::array<std::uint8_t, 5> selectors{};
  std::uint32_t counts_visible = 0;
  std::array<std::uint8_t, 2> counts{};
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open unit vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11U) throw std::runtime_error("bad unit row");
    Vector vector;
    vector.name = fields[0];
    vector.found = number(fields[1]);
    vector.status = static_cast<std::uint16_t>(number(fields[2]));
    for (std::size_t index = 0; index < 5; ++index) {
      vector.selectors[index] =
          static_cast<std::uint8_t>(number(fields[3 + index]));
    }
    vector.counts_visible = number(fields[8]);
    vector.counts[0] = static_cast<std::uint8_t>(number(fields[9]));
    vector.counts[1] = static_cast<std::uint8_t>(number(fields[10]));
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

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x5A6 && current->found == 0U) return nullptr;
  return reinterpret_cast<void*>(0x700000U);
}

std::uint32_t __stdcall set_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint32_t __stdcall set_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + hex_text(text));
  return 1;
}

std::uint8_t __fastcall selected_selector(
    std::size_t index, std::uint32_t doubled) noexcept {
  event("q" + std::to_string(index) + '=' + std::to_string(doubled));
  return current->selectors[index];
}

std::uint8_t __fastcall selector_zero(
    const void*, void*, std::uint32_t doubled) noexcept {
  return selected_selector(0, doubled);
}

std::uint8_t __fastcall selector_one(
    const void*, void*, std::uint32_t doubled) noexcept {
  return selected_selector(1, doubled);
}

std::uint8_t __fastcall selector_two(
    const void*, void*, std::uint32_t doubled) noexcept {
  return selected_selector(2, doubled);
}

std::uint8_t __fastcall selector_three(
    const void*, void*, std::uint32_t doubled) noexcept {
  return selected_selector(3, doubled);
}

std::uint8_t __fastcall selector_four(
    const void*, void*, std::uint32_t doubled) noexcept {
  return selected_selector(4, doubled);
}

std::uint16_t __fastcall selected_status(
    const void*, void*) noexcept {
  event("u=" + std::to_string(current->status));
  return current->status;
}

void __cdecl format_status(
    char* output, std::uint32_t value) noexcept {
  event("f=" + std::to_string(value));
  std::snprintf(output, 8, "S%02X", static_cast<unsigned int>(value));
}

bool __cdecl configuration_is_clear(std::uint32_t value) noexcept {
  event("c=" + std::to_string(value));
  return current->counts_visible != 0U;
}

void install_hooks() {
  auto& hooks = action_unit_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.set_dlg_item_int = &set_int;
  hooks.set_dlg_item_text = &set_text;
  hooks.selector_zero = &selector_zero;
  hooks.selector_two = &selector_two;
  hooks.selector_one = &selector_one;
  hooks.selector_three = &selector_three;
  hooks.selector_four = &selector_four;
  hooks.status_id = &selected_status;
  hooks.format_status = &format_status;
  hooks.configuration_is_clear = &configuration_is_clear;
}

std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::array<std::uint8_t, 0x48> record{};
  record[0x00] = static_cast<std::uint8_t>(vector.status);
  record[0x01] = static_cast<std::uint8_t>(vector.status >> 8U);
  record[0x27] = vector.counts[0];
  record[0x29] = vector.counts[1];
  refresh_action_unit_panel_4783c1(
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
    reset_action_unit_panel_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
