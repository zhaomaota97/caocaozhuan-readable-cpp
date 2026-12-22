#pragma once

#include <caocao/native/native_window_procedures.hpp>
#include <caocao/native/window_class_registration.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace window_class_registration_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t instance;
  std::uint32_t atom_result;
  std::uint32_t cursor_result;
  std::uint32_t icon_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct WindowClassA {
  std::uint32_t style;
  std::uintptr_t window_procedure;
  std::int32_t class_extra_bytes;
  std::int32_t window_extra_bytes;
  void* instance;
  void* icon;
  void* cursor;
  void* background;
  const char* menu_name;
  const char* class_name;
};

static_assert(sizeof(WindowClassA) == 0x28U);

inline std::uint32_t pointer32(const void* value) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(value));
}

inline std::uint32_t window_procedure_address(std::uintptr_t procedure) {
  using namespace caocao::native;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_window_procedure_address_slot_1)) return 0x0045F201;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_window_procedure_address_slot_2)) return 0x0045F427;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_3)) return 0x0046032B;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_4)) return 0x00460376;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_window_procedure_address_slot_3)) return 0x004603C1;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_5)) return 0x00460511;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_6)) return 0x0046055C;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_7)) return 0x004605A7;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_8)) return 0x004605F2;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_9)) return 0x0046063D;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_10)) return 0x00460688;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_11)) return 0x004606D3;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_12)) return 0x0046071E;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_13)) return 0x00460769;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_14)) return 0x004607B4;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_1)) return 0x00460295;
  if (procedure == reinterpret_cast<std::uintptr_t>(&window_proc_invoke_slot_2)) return 0x004602E0;
  return 0xDEADBEEF;
}

inline void* __stdcall load_cursor(
    void* instance, const void* cursor_name) noexcept {
  auto& current = context();
  current.trace += "cursor=" + hex32(pointer32(instance)) + ':' +
      hex32(pointer32(cursor_name)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current.vector->cursor_result));
}

inline void* __stdcall load_icon(
    void* instance, const void* icon_name) noexcept {
  auto& current = context();
  current.trace += "icon=" + hex32(pointer32(instance)) + ':' +
      hex32(pointer32(icon_name)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current.vector->icon_result));
}

inline std::uint32_t __stdcall register_class(const void* raw) noexcept {
  const auto& window_class = *static_cast<const WindowClassA*>(raw);
  auto& current = context();
  current.trace += "class=" + hex32(window_class.style) + ':' +
      hex32(window_procedure_address(window_class.window_procedure)) + ':' +
      hex32(static_cast<std::uint32_t>(window_class.class_extra_bytes)) + ':' +
      hex32(static_cast<std::uint32_t>(window_class.window_extra_bytes)) + ':' +
      hex32(pointer32(window_class.instance)) + ':' +
      hex32(pointer32(window_class.icon)) + ':' +
      hex32(pointer32(window_class.cursor)) + ':' +
      hex32(pointer32(window_class.background)) + ':' +
      hex32(pointer32(window_class.menu_name)) + ':' +
      (window_class.class_name == nullptr ? std::string("null") :
       std::string(window_class.class_name)) + ';';
  return current.vector->atom_result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open class vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 6U) {
      throw std::runtime_error("malformed class registration vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    vectors.push_back({
        fields[0], number(1), number(2), number(3), number(4), number(5)});
  }
  return vectors;
}

inline std::uint32_t invoke(const Vector& vector) {
  const auto instance = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      vector.instance));
  switch (vector.operation) {
    case 0x0045FBBEU: return caocao::native::register_soldier_face_class(instance);
    case 0x0045FC27U: return caocao::native::register_soldier_char_class(instance);
    case 0x0045FC90U: return caocao::native::register_small_map_class(instance);
    case 0x0045FD04U: return caocao::native::register_weather_class(instance);
    case 0x0045FD6DU: return caocao::native::register_effect_class(instance);
    case 0x0045FDD6U: return caocao::native::register_influence_class(instance);
    case 0x0045FE3FU: return caocao::native::register_unit_select_class(instance);
    case 0x0045FEA8U: return caocao::native::register_enemy_unit_select_class(instance);
    case 0x0045FF11U: return caocao::native::register_name_input_class(instance);
    case 0x0045FF71U: return caocao::native::register_practice_class(instance);
    case 0x0045FFD1U: return caocao::native::register_magic_effect_class(instance);
    case 0x0046003AU: return caocao::native::register_magic_influence_class(instance);
    case 0x004600A3U: return caocao::native::register_practice_message_class(instance);
    case 0x00460103U: return caocao::native::register_skill_effect_class(instance);
    case 0x00460163U: return caocao::native::register_skill_influence_class(instance);
    case 0x004601C3U: return caocao::native::register_hex_map_name_class(instance);
    case 0x0046022CU: return caocao::native::register_hex_turn_name_class(instance);
    default: throw std::runtime_error("unknown class registration operation");
  }
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  caocao::native::window_class_registration_dependencies() = {
      &load_cursor,
      &load_icon,
      &register_class,
  };
  const auto result = invoke(vector);
  caocao::native::reset_window_class_registration_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + current.trace;
}

}  // namespace window_class_registration_test_support
