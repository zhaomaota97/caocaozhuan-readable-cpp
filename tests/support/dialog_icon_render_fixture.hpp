#pragma once

#include <caocao/native/dialog_icon_render.hpp>
#include <caocao/native/dialog_surface_blits.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_icon_render_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t receiver_y;
  std::uint32_t bitmap_x;
  std::uint8_t unit;
};

inline std::uint32_t parse_hex_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 5> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    Vector vector{};
    vector.name = values[0];
    vector.function = values[1];
    vector.receiver_y = parse_hex_u32(values[2]);
    vector.bitmap_x = parse_hex_u32(values[3]);
    vector.unit = static_cast<std::uint8_t>(parse_hex_u32(values[4]));
    result.push_back(vector);
  }
  return result;
}

namespace detail {

inline const void* icon_address = nullptr;
inline const void* source_address = nullptr;
inline std::ostringstream trace;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline const std::uint8_t* virtual_pointer(std::uint32_t address) {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

inline std::string container_name(void* container) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(container));
  if (address == 0x004AE4C8U) return "image";
  if (address == 0x004AAB80U) return "unit";
  return "bad";
}

inline std::uintptr_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  trace << "lookup:" << container_name(container) << ":offset="
        << hex32(offset) << ":first=" << hex32(first) << ":count="
        << hex32(count) << ';';
  if (container_name(container) == "image") {
    return reinterpret_cast<std::uintptr_t>(icon_address);
  }
  return reinterpret_cast<std::uintptr_t>(source_address);
}

inline void* __cdecl clear(
    void* destination, std::int32_t value, std::uint32_t bytes) noexcept {
  trace << "clear:destination="
        << (destination == icon_address ? "image" : "bad")
        << ":value=" << hex32(static_cast<std::uint32_t>(value))
        << ":bytes=" << hex32(bytes) << ';';
  return destination;
}

inline void __cdecl magnify(
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  trace << "magnify:source=" << (source == source_address ? "unit" : "bad")
        << ":output=" << (output == icon_address ? "image" : "bad")
        << ":width=" << hex32(width) << ":height=" << hex32(height) << ';';
}

inline void __fastcall sound(
    void* state, void*, std::int32_t value, std::int32_t restart) noexcept {
  trace << "sound:state="
        << (reinterpret_cast<std::uintptr_t>(state) == 0x004B69B0U
                ? "global" : "bad")
        << ":value=" << hex32(static_cast<std::uint32_t>(value))
        << ":restart=" << hex32(static_cast<std::uint32_t>(restart)) << ';';
}

inline void __cdecl retain_frame() noexcept { trace << "retain;"; }
inline void __cdecl release_frame() noexcept { trace << "release;"; }

inline void __cdecl configure(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t mode) noexcept {
  trace << "configure:" << hex32(surface) << ':' << hex32(color) << ':'
        << hex32(mode) << ';';
}

inline void __cdecl surface_draw(
    std::int32_t x, std::int32_t y, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept {
  trace << "surface-draw:x=" << hex32(static_cast<std::uint32_t>(x))
        << ":y=" << hex32(static_cast<std::uint32_t>(y)) << ';';
}

inline void __cdecl copy(
    const void*, void*, std::uint32_t bytes) noexcept {
  trace << "copy:bytes=" << hex32(bytes) << ';';
}

inline caocao::native::DialogSurfaceBlitDependencies surface_dependencies() {
  return {&configure, &lookup, &surface_draw, &copy};
}

inline caocao::native::DialogIconRenderDependencies dependencies() {
  return {&lookup, &clear, &magnify, &sound, &retain_frame, &release_frame,
          &caocao::native::draw_dialog_bitmap,
          &caocao::native::blit_clamped_dialog_bitmap};
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + offset) = value;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  alignas(4) std::array<std::uint8_t, 0x84> receiver{};
  alignas(4) std::array<std::uint8_t, 0x28> header{};
  alignas(4) std::array<std::uint8_t, 0x28> overlay{};
  receiver.fill(0xA5U);
  header.fill(0xA5U);
  overlay.fill(0xA5U);
  detail::store_u32(receiver.data(), 0x80U, vector.receiver_y);
  detail::store_u32(header.data(), 0x20U, vector.bitmap_x);
  header[0x0DU] = vector.unit;

  detail::icon_address = detail::virtual_pointer(0x10000000U);
  detail::source_address = detail::virtual_pointer(0x10004000U);
  detail::trace.str({});
  detail::trace.clear();
  caocao::native::dialog_surface_blit_dependencies() =
      detail::surface_dependencies();
  caocao::native::dialog_icon_render_dependencies() = detail::dependencies();
  if (vector.function == "43D8D") {
    caocao::native::draw_empty_dialog_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "43CE6") {
    caocao::native::draw_dialog_icon_variant_zero(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else {
    caocao::native::draw_dialog_icon_variant_eleven(
        receiver.data(), nullptr, header.data(), overlay.data());
  }
  caocao::native::reset_dialog_icon_render_dependencies();
  caocao::native::reset_dialog_surface_blit_dependencies();
  detail::icon_address = nullptr;
  detail::source_address = nullptr;
  return "case=" + vector.name + "|result=00000000|events=" +
      detail::trace.str();
}

}  // namespace dialog_icon_render_test_support
