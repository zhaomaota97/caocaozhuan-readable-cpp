#pragma once

#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/window_initialization.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace window_runtime_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t object_seed;
  std::uint32_t first;
  std::uint32_t second;
  std::uint32_t window_valid;
  std::uint32_t window_handle;
  std::uint32_t initial_active;
  std::uint32_t game_window;
  std::uint32_t constructor_result;
  std::uint32_t show_result;
  std::uint32_t destroy_result;
  std::uint32_t send_result;
  std::uint32_t session_window;
  std::uint32_t title_window;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::uintptr_t local_object = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string object_label(void* object) {
  const auto value = reinterpret_cast<std::uintptr_t>(object);
  if (value >= context().local_object &&
      value < context().local_object + 0x110U) {
    return "local+" + hex32(static_cast<std::uint32_t>(
        value - context().local_object));
  }
  if (value == reinterpret_cast<std::uintptr_t>(
                   caocao::native::transition_window_object())) {
    return "004B6A98";
  }
  if (value == reinterpret_cast<std::uintptr_t>(
                   caocao::native::fixed_medium_surface_storage())) {
    return "004B6BC0";
  }
  if (object == caocao::native::fixed_action_color_storage_initialize_fixed_window_images_slot_1()) {
    return "004B6CD8";
  }
  if (object == caocao::native::fixed_action_color_storage_initialize_fixed_window_images_slot_2()) {
    return "004B6A78";
  }
  if (object == caocao::native::fixed_action_color_storage_initialize_fixed_window_images_slot_3()) {
    return "004B74F0";
  }
  return hex32(static_cast<std::uint32_t>(value));
}

inline void fill_object(void* object, std::size_t size, std::uint32_t seed) {
  auto* bytes = static_cast<std::uint8_t*>(object);
  for (std::size_t index = 0; index < size; ++index) {
    bytes[index] = static_cast<std::uint8_t>(seed + index * 11U + 5U);
  }
}

inline void store_window(void* object, std::uint32_t window) {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + 0x08U) = window;
}

inline std::int32_t __stdcall is_window(void* window) noexcept {
  context().trace += "iswindow=" + hex32(pointer_value(window)) + ";";
  return context().vector->window_valid != 0U ? 1 : 0;
}

inline std::int32_t __stdcall lock_window(void* window) noexcept {
  context().trace += "lock=" + hex32(pointer_value(window)) + ";";
  return 1;
}

inline void __fastcall render_image(
    void* object, void*, std::int32_t mode) noexcept {
  context().trace += "render=" + object_label(object) + ":" +
      hex32(static_cast<std::uint32_t>(mode)) + ";";
}

inline void __fastcall activate_content(
    void* object, void*, std::int32_t selector) noexcept {
  context().trace += "activate=" + object_label(object) + ":" +
      hex32(static_cast<std::uint32_t>(selector)) + ";";
}

inline void* __fastcall construct_title(
    void* object, void*, void* parent) noexcept {
  context().trace += "construct-title=" + object_label(object) + ":" +
      hex32(pointer_value(parent)) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->constructor_result));
}

inline void* __fastcall construct_session(
    void* object, void*, void* parent) noexcept {
  context().trace += "construct-session=" + object_label(object) + ":" +
      hex32(pointer_value(parent)) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->constructor_result));
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().trace += "show=" + hex32(pointer_value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(command)) + ";";
  return static_cast<std::int32_t>(context().vector->show_result);
}

inline std::int32_t __stdcall destroy_window(void* window) noexcept {
  context().trace += "destroy=" + hex32(pointer_value(window)) + ";";
  return static_cast<std::int32_t>(context().vector->destroy_result);
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  context().trace += "send=" + hex32(pointer_value(window)) + ":" +
      hex32(message) + ":" + hex32(static_cast<std::uint32_t>(w_param)) + ":" +
      hex32(static_cast<std::uint32_t>(l_param)) + ";";
  return static_cast<std::intptr_t>(context().vector->send_result);
}

inline void __fastcall destroy_action(void* object, void*) noexcept {
  context().trace += "destroy-action=" + object_label(object) + ";";
}

inline void __cdecl enable_menu(std::uint32_t value) noexcept {
  context().trace += "menu=" + hex32(value) + ";";
}

inline void __stdcall init_common_controls() noexcept {
  context().trace += "common-controls;";
}

inline void* __stdcall get_dlg_item(
    void* parent, std::uint32_t id) noexcept {
  context().trace += "getdlg=" + hex32(pointer_value(parent)) + ":" +
      hex32(id) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x22220000U + (id & 0xFFFFU)));
}

inline void* __fastcall initialize_window_image(
    void* object, void*) noexcept {
  context().trace += "init-image=" + object_label(object) + ";";
  return object;
}

inline void __fastcall destroy_window_image(void* object, void*) noexcept {
  context().trace += "destroy-image=" + object_label(object) + ";";
}

inline bool __cdecl initialize_session_construct(void* parent) noexcept {
  return caocao::native::construct_session_window_default_construct_session(parent);
}

inline void install_dependencies() {
  caocao::native::window_runtime_dependencies() = {
      &is_window,
      &lock_window,
      &render_image,
      &activate_content,
      &construct_title,
      &construct_session,
      &show_window,
      &destroy_window,
      &send_message,
      &destroy_action,
      &enable_menu,
  };
  caocao::native::window_initialization_dependencies() = {
      &init_common_controls,
      &get_dlg_item,
      &send_message,
      &initialize_session_construct,
      &enable_menu,
      &initialize_window_image,
      &destroy_window_image,
  };
}

inline std::uint32_t object_crc32(const void* object, std::size_t size) {
  const auto* bytes = static_cast<const std::uint8_t*>(object);
  std::uint32_t crc = 0xFFFFFFFFU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= bytes[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xEDB88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  install_dependencies();

  using namespace caocao::native;
  set_active_window_handle(vector.initial_active);
  set_game_window_handle(vector.game_window);

  alignas(8) std::uint8_t object[0x110]{};
  current.local_object = reinterpret_cast<std::uintptr_t>(object);
  fill_object(object, sizeof(object), vector.object_seed);
  store_window(object, vector.window_handle);

  void* const session = transition_window_object();
  void* const title = fixed_medium_surface_storage();
  fill_object(session, 0x110U, vector.object_seed + 0x20U);
  fill_object(title, 0xB4U, vector.object_seed + 0x40U);
  store_window(session, vector.session_window);
  store_window(title, vector.title_window);

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x00476029U:
      render_action_window(
          object, nullptr, static_cast<std::int32_t>(vector.first),
          static_cast<std::int32_t>(vector.second));
      break;
    case 0x00476176U:
      update_title_window_content(
          object, nullptr, static_cast<std::int32_t>(vector.first));
      break;
    case 0x004761D9U:
      result = construct_title_window_reset_title_window(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.first))) ?
          1U : 0U;
      break;
    case 0x00476203U:
      result = construct_session_window_default_construct_session(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.first))) ?
          1U : 0U;
      break;
    case 0x0047645EU:
      reset_title_window();
      break;
    case 0x004764B8U:
      reset_session_window();
      break;
    case 0x00476894U:
      result = static_cast<std::uint32_t>(initialize_session_window(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.first))));
      break;
    case 0x00476930U:
      configure_window_control(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              vector.window_handle)),
          vector.first, vector.second, static_cast<std::int32_t>(
              vector.object_seed));
      break;
    case 0x00476E53U:
      initialize_fixed_window_images();
      break;
    case 0x00476E88U:
      destroy_fixed_window_images();
      break;
    default:
      return "unknown-operation";
  }

  std::ostringstream output;
  output << "name=";
  output << vector.name;
  output.put(' ');
  output << "trace=" << current.trace
         << " result=" << hex32(result)
         << " active=" << hex32(static_cast<std::uint32_t>(
                active_window_handle()))
         << " session=" << hex32(static_cast<std::uint32_t>(
                *reinterpret_cast<const std::uint32_t*>(
                    static_cast<const std::uint8_t*>(session) + 0x08U)))
         << " title=" << hex32(static_cast<std::uint32_t>(
                *reinterpret_cast<const std::uint32_t*>(
                    static_cast<const std::uint8_t*>(title) + 0x08U)))
         << " object=" << hex32(object_crc32(object, sizeof(object)));
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 15U) continue;
    auto value = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    vectors.push_back({
        fields[0], value(1), value(2), value(3), value(4), value(5),
        value(6), value(7), value(8), value(9), value(10), value(11),
        value(12), value(13), value(14),
    });
  }
  return vectors;
}

}  // namespace window_runtime_test_support
