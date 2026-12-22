#pragma once

#include <caocao/native/window_state.hpp>

#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_state_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t target = 0;
  std::uint32_t repaint_vector_slot_1 = 0;
  std::uint32_t repaint_vector_slot_2 = 0;
  std::uint32_t game_vector = 0;
  std::uint32_t auxiliary_run = 0;
  std::uint32_t popup_vector = 0;
  std::uint32_t secondary_vector = 0;
  std::int32_t auxiliary_visible = 0;
  std::int32_t popup_visible = 0;
  std::int32_t secondary_visible = 0;
  std::int32_t invalidate_result = 0;
  std::int32_t update_result = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::uint32_t auxiliary_visible = 0;
    std::uint32_t popup_visible = 0;
    std::uint32_t secondary_visible = 0;
    std::uint32_t invalidate_result = 0;
    std::uint32_t update_result = 0;
    row >> vector.name >> std::hex >> vector.function >> vector.target >>
        vector.repaint_vector_slot_1 >> vector.repaint_vector_slot_2 >> vector.game_vector >>
        vector.auxiliary_run >> vector.popup_vector >>
        vector.secondary_vector >> auxiliary_visible >> popup_visible >>
        secondary_visible >> invalidate_result >> update_result;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vector.auxiliary_visible = std::bit_cast<std::int32_t>(auxiliary_visible);
    vector.popup_visible = std::bit_cast<std::int32_t>(popup_visible);
    vector.secondary_visible = std::bit_cast<std::int32_t>(secondary_visible);
    vector.invalidate_result = std::bit_cast<std::int32_t>(invalidate_result);
    vector.update_result = std::bit_cast<std::int32_t>(update_result);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;

inline std::uint32_t pointer_word(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t __stdcall is_visible(void* window) noexcept {
  const auto value = pointer_word(window);
  std::int32_t result = 0;
  if (value == active_vector->auxiliary_run) {
    result = active_vector->auxiliary_visible;
  } else if (value == active_vector->popup_vector) {
    result = active_vector->popup_visible;
  } else if (value == active_vector->secondary_vector) {
    result = active_vector->secondary_visible;
  }
  events += "visible:" + hex8(value) + ':' +
            hex8(static_cast<std::uint32_t>(result)) + '/';
  return result;
}

inline std::int32_t __stdcall show(void* window,
                                   std::int32_t command) noexcept {
  events += "show:" + hex8(pointer_word(window)) + ':' +
            hex8(static_cast<std::uint32_t>(command)) + '/';
  return 1;
}

inline std::intptr_t __stdcall send(void* window, std::uint32_t message,
                                    std::uintptr_t w_param,
                                    std::intptr_t l_param) noexcept {
  events += "send:" + hex8(pointer_word(window)) + ':' + hex8(message) + ':' +
            hex8(static_cast<std::uint32_t>(w_param)) + ':' +
            hex8(static_cast<std::uint32_t>(l_param)) + '/';
  return 0;
}

inline std::int32_t __stdcall invalidate(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  events += "inv:" + hex8(pointer_word(window)) + ':' +
            hex8(pointer_word(rectangle) == 0U ? 0U
                                               : pointer_word(rectangle)) +
            ':' + hex8(static_cast<std::uint32_t>(erase)) + ':' +
            hex8(static_cast<std::uint32_t>(active_vector->invalidate_result)) +
            '/';
  return active_vector->invalidate_result;
}

inline std::int32_t __stdcall update(void* window) noexcept {
  events += "upd:" + hex8(pointer_word(window)) + ':' +
            hex8(static_cast<std::uint32_t>(active_vector->update_result)) +
            '/';
  return active_vector->update_result;
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  events += "parent:" + hex8(pointer_word(child)) + ':' +
            hex8(pointer_word(parent)) + '/';
  return nullptr;
}

inline void __cdecl select_surface(std::int32_t value) noexcept {
  events += "surface:" + hex8(static_cast<std::uint32_t>(value)) + '/';
}

inline void __cdecl set_surface_mode(std::uint32_t value) noexcept {
  events += "mode:" + hex8(value) + '/';
}

inline void __cdecl plot_pixel(std::int32_t x, std::int32_t y) noexcept {
  events += "pixel:" + hex8(static_cast<std::uint32_t>(x)) + ':' +
            hex8(static_cast<std::uint32_t>(y)) + '/';
}

inline void install_callbacks() noexcept {
  set_is_window_visible_entry(&is_visible);
  set_show_window_entry(&show);
  set_send_message_entry(&send);
  set_window_state_invalidate_rect_entry(&invalidate);
  set_repaint_window_entry(&update);
  auto& reparent = window_reparent_dependencies();
  reparent.set_parent = &set_parent;
  reparent.select_surface = &select_surface;
  reparent.set_surface_mode = &set_surface_mode;
  reparent.plot_pixel = &plot_pixel;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::install_callbacks();
  set_auxiliary_window_handle(vector.auxiliary_run);
  set_popup_window_handle(vector.popup_vector);
  set_secondary_window_handle(vector.secondary_vector);
  set_repaint_window_handle_run_slot_1(vector.repaint_vector_slot_1);
  set_repaint_window_handle_run_slot_2(vector.repaint_vector_slot_2);
  set_game_window_handle(vector.game_vector);
  set_child_window_handle(vector.auxiliary_run);
  if (vector.function == 0x47c0e9U) {
    hide_auxiliary_windows();
  } else if (vector.function == 0x47257eU) {
    repaint_window_default_refresh_window(reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(vector.target)));
  } else if (vector.function == 0x47252bU) {
    reparent_child_window(reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(vector.target)));
  } else {
    throw std::runtime_error("unknown window-state function");
  }
  const auto state = auxiliary_window_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " function=" << hex8(vector.function)
         << " target=" << hex8(vector.target) << " aux1="
         << hex8(static_cast<std::uint32_t>(state.auxiliary_window))
         << " popup="
         << hex8(static_cast<std::uint32_t>(state.popup_window_auxiliary_window_snapshot))
         << " secondary="
         << hex8(static_cast<std::uint32_t>(state.secondary_window))
         << " repaint1=" << hex8(static_cast<std::uint32_t>(
                repaint_window_handle_construct_session_window_slot_1()))
         << " repaint2=" << hex8(static_cast<std::uint32_t>(
                repaint_window_handle_construct_session_window_slot_2()))
         << " game=" << hex8(static_cast<std::uint32_t>(
                game_window_handle()))
         << " events=" << detail::events;
  return output.str();
}

}  // namespace window_state_test_support
