#pragma once

#include <caocao/native/startup_credits_splash.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

namespace startup_credits_splash_test_support {

struct Context {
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

inline std::string bytes_hex(const char* text) {
  if (text == nullptr) return "null";
  std::string result;
  constexpr char digits[] = "0123456789abcdef";
  for (std::size_t index = 0U; text[index] != '\0'; ++index) {
    const auto value = static_cast<unsigned char>(text[index]);
    result += digits[value >> 4U];
    result += digits[value & 0x0FU];
  }
  return result;
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline std::uintptr_t __cdecl container(
    std::uintptr_t object, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  context().trace += "container=" + hex32(static_cast<std::uint32_t>(object)) +
      ':' + hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return 0x71000000U;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().trace += "bitmap=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bitmap))) +
      ';';
}

inline void __cdecl offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t flag) noexcept {
  context().trace += "offset=" + hex32(static_cast<std::uint32_t>(left)) +
      ':' + hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' + hex32(offset) + ':' +
      hex32(surface_mode) + ':' + bytes_hex(text) + ':' + hex32(flag) + ';';
}

inline void __cdecl configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().trace += "configure=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail_color) + ';';
}

inline void __cdecl draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  context().trace += "draw=" + hex32(static_cast<std::uint32_t>(rectangle[0])) +
      ':' + hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle[3])) + ':' +
      hex32(static_cast<std::uint32_t>(half_width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + bytes_hex(text) + ':' +
      hex32(center) + ':' + hex32(top_left) + ':' + hex32(length) + ';';
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __cdecl restore_palette() noexcept {
  context().trace += "restore;";
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline void install_dependencies() {
  caocao::native::startup_credits_splash_dependencies() = {
      &retain_frame,
      &container,
      &draw_bitmap,
      &offset_text,
      &configure,
      &draw_text,
      &release_frame,
      &restore_palette,
      &set_deadline,
      &wait_for_deadline,
  };
}

inline std::string load_case_name(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open splash vectors");
  std::string header;
  std::string row;
  if (!std::getline(stream, header) || !std::getline(stream, row)) {
    throw std::runtime_error("splash vector file is empty");
  }
  return row.substr(0U, row.find('\t'));
}

inline std::string run_title(const std::string& name) {
  context().trace.clear();
  install_dependencies();
  caocao::native::render_startup_title_432385();
  caocao::native::reset_startup_credits_splash_dependencies();
  return "name=" + name + " kind=title trace=" + context().trace;
}

inline std::string run_credits(const std::string& name) {
  context().trace.clear();
  install_dependencies();
  caocao::native::render_startup_credits_432546();
  caocao::native::reset_startup_credits_splash_dependencies();
  return "name=" + name + " kind=credits trace=" + context().trace;
}

}  // namespace startup_credits_splash_test_support
