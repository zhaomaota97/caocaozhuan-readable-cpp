#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_transition.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_transition_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t argument0 = 0;
  std::uint32_t argument1 = 0;
  std::uint32_t state0 = 0;
  std::uint32_t state1 = 0;
  std::uint32_t transition = 0;
  std::uint32_t cache0 = 0;
  std::uint32_t cache1 = 0;
  std::uint32_t cache2 = 0;
  std::uint32_t wait_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x40> holder1{};
  std::array<std::uint8_t, 0x40> holder2{};
  std::uint32_t query_count = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 11U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), parse_word(fields[10]),
    });
  }

  return vectors;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline const char* holder_label(std::uint32_t value) {
  if (value == pointer_value(context().holder1.data())) return "holder1";
  if (value == pointer_value(context().holder2.data())) return "holder2";
  return "holder0";
}

inline void append(const std::string& event) {
  context().events += event;
  context().events += ';';
}

inline std::uint8_t __fastcall read_second(const void*, void*) noexcept {
  const auto value = read_global_byte_default_read_selector();
  append("read-second=" + hex32(value));
  return value;
}

inline std::uint8_t __fastcall read_first(const void*, void*) noexcept {
  const auto value = read_global_byte_render_status_in_mode_two();
  append("read-first=" + hex32(value));
  return value;
}

inline void __cdecl initialize_menu(std::uint32_t value) noexcept {
  append("menu=" + hex32(value));
}

inline std::uint32_t __fastcall query_holder(
    void* receiver, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  auto& current = context();
  auto* const result = current.query_count++ == 0U
                           ? current.holder1.data()
                           : current.holder2.data();
  append("query=" + hex32(pointer_value(receiver)) + ':' +
         hex32(offset) + ':' + hex32(first) + ':' + hex32(count) +
         ":result=" + holder_label(pointer_value(result)));
  return pointer_value(result);
}

inline void __fastcall decode_resource(
    void* receiver, void*, std::uint32_t index,
    std::uint32_t data) noexcept {
  const auto cache = menu_reset_values();
  append("decode=" + hex32(pointer_value(receiver)) + ':' + hex32(index) +
         ':' + holder_label(data) + ":cache=" + hex32(cache[0]) + ':' +
         hex32(cache[1]) + ':' + hex32(cache[2]));
}

inline void __cdecl select_surface(std::uint32_t value) noexcept {
  append("surface-select=" + hex32(value));
}

inline void __cdecl reset_layout() noexcept { append("reset-layout"); }
inline void __cdecl retain_frame() noexcept { append("retain-frame"); }
inline void __cdecl refresh_surface() noexcept { append("refresh-surface"); }

inline void __cdecl load_palette(
    std::uint32_t first, std::uint32_t second) noexcept {
  append("palette=" + hex32(first) + ':' + hex32(second));
}

inline void __cdecl set_surface(std::uint32_t value) noexcept {
  append("surface-mode=" + hex32(value));
}

inline void __cdecl wait_tick() noexcept { append("wait-tick"); }

inline void __cdecl draw_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t bitmap) noexcept {
  append("draw=" + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
         hex32(height) + ':' + holder_label(bitmap));
}

inline void __cdecl wait_transition() noexcept {
  append("wait-transition");
  attract_transition_state() = context().vector->wait_result;
}

inline void install_dependencies() {
  startup_transition_dependencies() = {
      &read_second,
      &read_first,
      &initialize_menu,
      &query_holder,
      &decode_resource,
      &select_surface,
      &reset_layout,
      &retain_frame,
      &refresh_surface,
      &load_palette,
      &set_surface,
      &wait_tick,
      &draw_bitmap,
      &wait_transition,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.query_count = 0;
  current.holder1.fill(0xA1);
  current.holder2.fill(0xA2);
  write_global_byte_set_startup_mode_slot_1(static_cast<std::uint8_t>(vector.state0));
  write_global_byte_set_startup_mode_slot_2(static_cast<std::uint8_t>(vector.state1));
  attract_transition_state() = vector.transition;
  set_menu_reset_values(
      vector.cache0, vector.cache1, vector.cache2);
  install_dependencies();

  std::uint32_t result = 0;
  if (vector.function == 0x0040BBD0U) {
    set_startup_mode(vector.argument0, vector.argument1);
  } else if (vector.function == 0x0040BC37U) {
    refresh_startup_display();
  } else if (vector.function == 0x0040BDD7U) {
    result = reset_and_wait_startup_display();
  }

  const auto cache = menu_reset_values();
  std::string output = "name=" + vector.name;
  output.append(" result=").append(hex32(result));
  output.append(" state=").append(hex32(read_global_byte_render_status_in_mode_two()));
  output.push_back(':');
  output.append(hex32(read_global_byte_default_read_selector()));
  output.append(" transition=")
      .append(hex32(attract_transition_state()));
  output.append(" cache=").append(hex32(cache[0])).push_back(':');
  output.append(hex32(cache[1])).push_back(':');
  output.append(hex32(cache[2])).append(" trace=").append(current.events);
  reset_startup_transition_dependencies();
  return output;
}

}  // namespace startup_transition_test_support





