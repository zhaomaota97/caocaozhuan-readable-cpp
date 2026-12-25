#pragma once

#include <caocao/native/positioned_sequence_text.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace positioned_sequence_text_draw_test_support {

struct Context {
  std::uint32_t lookup_base{0x10000000U};
  std::uint16_t unit_word{0};
  std::uint8_t action_mode{0};
  std::size_t copies{0};
  std::size_t correct_copy_directions{0};
  std::size_t reversed_copy_directions{0};
  std::size_t tints{0};
  std::size_t captures{0};
  std::size_t holds{0};
  std::size_t hovers{0};
  std::int32_t held_iterations{0};
};

inline Context& context() { static Context value; return value; }

inline void configure(std::uint32_t state, std::uint32_t color,
                      std::uint32_t tail) noexcept {
  (void)state;
  (void)color;
  (void)tail;
}
inline std::uint32_t __fastcall lookup(void*, void*, std::uint32_t offset,
                                       std::uint32_t first,
                                       std::uint32_t count) noexcept {
  (void)first;
  (void)count;
  return context().lookup_base + offset;
}
inline void draw(std::int32_t x, std::int32_t y, std::uint32_t width,
                 std::int32_t height, const std::uint8_t* bitmap) noexcept {
  (void)x; (void)y; (void)width; (void)height; (void)bitmap;
}
inline void capture(std::int32_t x, std::int32_t y, std::uint32_t width,
                    std::int32_t height, std::uint8_t* bitmap) noexcept {
  ++context().captures;
  (void)x; (void)y; (void)width; (void)height; (void)bitmap;
}
inline void copy(const void* source, void* destination,
                 std::uint32_t size) noexcept {
  ++context().copies;
  (void)size;
  const auto source_offset = reinterpret_cast<std::uintptr_t>(source) -
                             context().lookup_base;
  const auto destination_offset =
      reinterpret_cast<std::uintptr_t>(destination) - context().lookup_base;
  if (source_offset == 0U && destination_offset == 0x20800U) {
    ++context().correct_copy_directions;
  } else if (source_offset == 0x20800U && destination_offset == 0U) {
    ++context().reversed_copy_directions;
  }
}
inline void tint(std::uint8_t* pixels, int width, int height,
                 std::uint8_t shade) noexcept {
  ++context().tints;
  (void)pixels; (void)width; (void)height; (void)shade;
}
inline void __fastcall deadline(void*, void*, std::uint32_t value) noexcept {
  (void)value;
}
inline void wait() noexcept {}
inline void __fastcall cursor(void* value, void*) noexcept {
  (void)value;
}
inline void __fastcall text_byte(void*, void*, std::uint32_t value) noexcept {
  (void)value;
}
inline std::uint16_t __fastcall word(const void*, void*) noexcept {
  return context().unit_word;
}
inline std::uint8_t __fastcall mode(const void*, void*) noexcept {
  return context().action_mode;
}
inline std::int32_t render(std::uint32_t x, std::int32_t y,
                           const std::uint8_t* text,
                           std::int32_t interactive) noexcept {
  (void)x; (void)y; (void)text; (void)interactive;
  return 1;
}
inline void hold(std::int32_t value) noexcept {
  ++context().holds;
  context().held_iterations = value;
}
inline void hover() noexcept { ++context().hovers; }

inline void reset(std::uint16_t unit_word = 0,
                  std::uint8_t action_mode = 0) noexcept {
  context() = {};
  context().unit_word = unit_word;
  context().action_mode = action_mode;
  caocao::native::positioned_sequence_text_draw_dependencies() = {
      &configure, &lookup, &draw, &capture, &copy, &tint, &deadline, &wait,
      &cursor, &text_byte, &text_byte, &text_byte, &text_byte, &word, &mode,
      &render, &hold, &hover};
}

inline void set_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, sizeof(value));
}
inline std::uint32_t get_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, sizeof(value));
  return value;
}

}  // namespace positioned_sequence_text_draw_test_support
