#pragma once

#include <caocao/native/settings_mode_button_draw.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_mode_button_draw_test_support {

struct Vector {
  std::string name;
  std::uint32_t control_id{0};
  std::uint32_t device_context{0};
  std::uint32_t control{0};
  std::uint32_t image_list{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::int32_t __stdcall get_control_id(void*) noexcept {
  const auto identifier = context().vector->control_id;
  context().events += "control-id=" + hex32(identifier) + ';';
  return static_cast<std::int32_t>(identifier);
}

inline std::uint32_t __fastcall read_image_list(
    const void*, void*) noexcept {
  return context().vector->image_list;
}

inline void* __fastcall initialize_holder(
    void* holder, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto* const values = static_cast<std::uint32_t*>(holder);
  values[0] = first;
  values[1] = second;
  return holder;
}

inline void __cdecl draw(
    void* device_context, void* control, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  auto& events = context().events;
  events += "draw=dc=" + hex32(pointer_value(device_context)) +
      ":control=" + hex32(pointer_value(control)) +
      ":mode=" + hex32(static_cast<std::uint32_t>(mode)) + ":parameters=";
  if (parameters == nullptr) {
    events += "null";
  } else {
    const auto* const values = static_cast<const std::uint32_t*>(parameters);
    events += hex32(values[0]) + ':' + hex32(values[1]);
  }
  events += ":rectangle=" + hex32(pointer_value(rectangle)) + ';';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  settings_mode_button_dependencies() = {
      &get_control_id,
      &read_image_list,
      &initialize_holder,
      &draw,
  };
  draw_settings_mode_button(
      pointer(0x12345678U), nullptr, pointer(vector.device_context),
      pointer(vector.control));
  reset_settings_mode_button_dependencies();
  return current.events;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string control_id;
    std::string device_context;
    std::string control;
    std::string image_list;
    fields >> vector.name >> control_id >> device_context >> control >>
        image_list;
    vector.control_id = parse_hex(control_id);
    vector.device_context = parse_hex(device_context);
    vector.control = parse_hex(control);
    vector.image_list = parse_hex(image_list);
    result.push_back(vector);
  }
  return result;
}

}  // namespace settings_mode_button_draw_test_support
