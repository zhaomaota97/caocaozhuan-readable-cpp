#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_slot_action.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace caocao::native;

namespace {

struct Vector {
  std::string name;
  std::uint8_t item = 0;
  std::uint8_t selector = 0;
  std::uint8_t source = 0;
  std::uint8_t class_index = 0;
  std::uint8_t selected = 0;
  std::uint32_t action_index = 0;
  std::uint32_t availability = 0;
  std::uint8_t action_state = 0;
  std::uint8_t item_value = 0;
  std::uint32_t limit_500 = 0;
  std::uint32_t limit_250 = 0;
};

struct Runtime {
  const Vector* vector = nullptr;
  std::uint32_t object_bits = 0;
  std::uint8_t* item_marker = nullptr;
  std::string trace;
};

Runtime runtime;

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xFFFFFFFFULL) {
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
    if (field.size() != 12) throw std::runtime_error("bad vector row");
    Vector vector{};
    vector.name = field[0];
    vector.item = static_cast<std::uint8_t>(parse_hex(field[1]));
    vector.selector = static_cast<std::uint8_t>(parse_hex(field[2]));
    vector.source = static_cast<std::uint8_t>(parse_hex(field[3]));
    vector.class_index = static_cast<std::uint8_t>(parse_hex(field[4]));
    vector.selected = static_cast<std::uint8_t>(parse_hex(field[5]));
    vector.action_index = parse_hex(field[6]);
    vector.availability = parse_hex(field[7]);
    vector.action_state = static_cast<std::uint8_t>(parse_hex(field[8]));
    vector.item_value = static_cast<std::uint8_t>(parse_hex(field[9]));
    vector.limit_500 = parse_hex(field[10]);
    vector.limit_250 = parse_hex(field[11]);
    vectors.push_back(vector);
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

std::string identity(const std::uint8_t* pointer, const std::uint8_t* base,
                     std::uint32_t stride) {
  if (pointer == nullptr) return "null:0";
  const auto delta = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)) -
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(base));
  return hex(delta / stride, 8) + ":" + hex(delta % stride, 8);
}

std::uint8_t __fastcall probe_select(
    void*, void*, std::uint32_t source, std::uint32_t interaction,
    std::uint32_t mode, std::uint32_t class_index) noexcept {
  const auto base = runtime.object_bits & 0xFFFFFF00U;
  const auto same_parent = (source & 0xFFFFFF00U) == base &&
      (interaction & 0xFFFFFF00U) == base &&
      (class_index & 0xFFFFFF00U) == base;
  event(std::string("select-parent:") + (same_parent ? "1" : "0"));
  event("select:" + hex(source & 0xFFU, 2) + ":" +
        hex(interaction & 0xFFU, 2) + ":" + hex(mode, 2) + ":" +
        hex(class_index & 0xFFU, 2));
  return runtime.vector->selected;
}

std::uint32_t __fastcall probe_action_index(const void*, void*) noexcept {
  event("action-index:" + hex(runtime.vector->selected, 2));
  return runtime.vector->action_index;
}

std::uint32_t __cdecl probe_availability(
    std::uint32_t item, std::uint32_t unit, int suppress) noexcept {
  const auto same_parent =
      (item & 0xFFFFFF00U) == (runtime.object_bits & 0xFFFFFF00U);
  event(std::string("availability-parent:") + (same_parent ? "1" : "0"));
  event("availability:" + hex(item & 0xFFU, 2) + ":" +
        hex(unit & 0xFFU, 2) + ":" + std::to_string(suppress));
  return runtime.vector->availability;
}

void __fastcall probe_render(void*, void*, char effect) noexcept {
  event("render:" + hex(static_cast<std::uint8_t>(effect), 2));
}

std::uint8_t __fastcall probe_action_state(const void*, void*) noexcept {
  event("action-state:" + hex(runtime.vector->action_index, 2));
  return runtime.vector->action_state;
}

std::uint8_t __fastcall probe_item_value(const void* pointer, void*) noexcept {
  event(std::string("item-pointer:") +
        (pointer == runtime.item_marker ? "1" : "0"));
  return runtime.vector->item_value;
}

void __fastcall probe_set_digit(
    void*, void*, std::uint32_t value, std::int32_t refresh) noexcept {
  event("digit:" + hex(value, 8) + ":" + std::to_string(refresh));
}

std::uint32_t __fastcall probe_score_500(const void*, void*) noexcept {
  event("score500");
  return runtime.vector->limit_500;
}

void __fastcall probe_apply_500(
    std::uint8_t*, void* context, std::uint32_t limit) noexcept {
  const auto matches = context != nullptr &&
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context)) ==
          runtime.object_bits;
  event(std::string("apply500-parent:") + (matches ? "1" : "0"));
  event("apply500:" + hex(limit, 8));
}

std::uint32_t __fastcall probe_score_250(const void*, void*) noexcept {
  event("score250");
  return runtime.vector->limit_250;
}

void __fastcall probe_apply_250(
    std::uint8_t*, void*, std::uint32_t limit) noexcept {
  event("apply250:" + hex(limit, 8));
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    reset_unit_slot_action_dependencies();
    auto& hooks = unit_slot_action_dependencies();
    hooks.select_unit = &probe_select;
    hooks.action_record_index = &probe_action_index;
    hooks.check_availability = &probe_availability;
    hooks.render_effect = &probe_render;
    hooks.action_record_state = &probe_action_state;
    hooks.item_value = &probe_item_value;
    hooks.set_action_digit = &probe_set_digit;
    hooks.score_limit_500 = &probe_score_500;
    hooks.apply_attack_limit = &probe_apply_500;
    hooks.score_limit_250 = &probe_score_250;
    hooks.apply_movement_limit = &probe_apply_250;

    for (const auto& vector : load_vectors(argv[1])) {
      std::array<std::uint8_t, 4> item_marker{};
      std::array<std::uint8_t, 0x20> object{};
      for (std::size_t index = 0; index < object.size(); ++index) {
        object[index] = static_cast<std::uint8_t>(0x5A + index * 3);
      }
      object[0] = vector.item;
      object[1] = vector.selector;
      object[2] = vector.source;
      object[0x18] = vector.class_index;
      *reinterpret_cast<std::uint8_t**>(&object[0x14]) = item_marker.data();
      runtime = {&vector, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object.data())), item_marker.data(),
          {}};

      prepare_unit_slot_action(object.data(), nullptr);

      auto* const unit_pointer =
          *reinterpret_cast<std::uint8_t**>(&object[8]);
      auto* const action_pointer =
          *reinterpret_cast<std::uint8_t**>(&object[0x10]);
      const auto selected = object[3];
      const auto unit_identity = selected == 0xFFU
          ? std::string("none:0")
          : identity(unit_pointer, differential_unit_record_4b2c50(0), 0x24);
      const auto action_identity = selected == 0xFFU
          ? std::string("none:0")
          : identity(action_pointer, differential_action_record_4a1b68(0), 0x48);

      std::string head;
      for (std::size_t index = 0; index < 8; ++index) {
        head += hex(object[index], 2);
      }
      for (std::size_t index = 0x18; index < 0x20; ++index) {
        head += hex(object[index], 2);
      }
      std::cout << "case=" << vector.name << "|object=" << head << "|unit="
                << unit_identity << "|action=" << action_identity
                << "|trace=" << runtime.trace << std::endl;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << std::endl;
    return 1;
  }
  return 0;
}
