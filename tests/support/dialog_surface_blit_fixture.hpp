#pragma once

#include <caocao/native/dialog_surface_blits.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_surface_blit_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t receiver_min;
  std::uint32_t receiver_max;
  std::uint32_t receiver_y;
  std::uint32_t include_backdrop;
  bool bitmap_present;
  std::uint8_t bitmap_ff;
  std::uint32_t bitmap_x;
  std::uint8_t bitmap_kind;
  std::uint32_t bitmap_extent;
  std::int32_t x;
  std::int32_t y;
  std::uint32_t width;
  std::int32_t height;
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
    std::array<std::string, 15> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    Vector vector{};
    vector.name = values[0];
    vector.function = values[1];
    vector.receiver_min = parse_hex_u32(values[2]);
    vector.receiver_max = parse_hex_u32(values[3]);
    vector.receiver_y = parse_hex_u32(values[4]);
    vector.include_backdrop = parse_hex_u32(values[5]);
    vector.bitmap_present = parse_hex_u32(values[6]) != 0U;
    vector.bitmap_ff = static_cast<std::uint8_t>(parse_hex_u32(values[7]));
    vector.bitmap_x = parse_hex_u32(values[8]);
    vector.bitmap_kind = static_cast<std::uint8_t>(parse_hex_u32(values[9]));
    vector.bitmap_extent = parse_hex_u32(values[10]);
    vector.x = static_cast<std::int32_t>(parse_hex_u32(values[11]));
    vector.y = static_cast<std::int32_t>(parse_hex_u32(values[12]));
    vector.width = parse_hex_u32(values[13]);
    vector.height = static_cast<std::int32_t>(parse_hex_u32(values[14]));
    result.push_back(vector);
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline const void* image_address = nullptr;
inline std::ostringstream trace;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline const std::uint8_t* resource_pointer(std::uint32_t offset) {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(0x10000000U + offset));
}

inline void __cdecl configure(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t mode) noexcept {
  trace << "configure:" << hex32(surface) << ':' << hex32(color) << ':'
        << hex32(mode) << ';';
}

inline std::uintptr_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  trace << "lookup:container="
        << (reinterpret_cast<std::uintptr_t>(container) == 0x004AE4C8U
                ? "image" : "bad")
        << ":offset=" << hex32(offset) << ":first=" << hex32(first)
        << ":count=" << hex32(count) << ';';
  return reinterpret_cast<std::uintptr_t>(resource_pointer(offset));
}

inline void __cdecl draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels) noexcept {
  trace << "draw:x=" << hex32(static_cast<std::uint32_t>(x))
        << ":y=" << hex32(static_cast<std::uint32_t>(y))
        << ":width=" << hex32(width)
        << ":height=" << hex32(static_cast<std::uint32_t>(height))
        << ":pixels=";
  if (pixels == image_address) {
    trace << "image";
  } else {
    trace << hex32(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(pixels)));
  }
  trace << ';';
}

inline void __cdecl copy(
    const void* source, void* destination,
    std::uint32_t bytes) noexcept {
  trace << "copy:source=" << (source == image_address ? "image" : "bad")
        << ":destination=" << hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(destination)))
        << ":bytes=" << hex32(bytes) << ';';
}

inline caocao::native::DialogSurfaceBlitDependencies dependencies() {
  return {&configure, &lookup, &draw, &copy};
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
  alignas(4) std::array<std::uint8_t, 0x4000> image{};
  receiver.fill(0xA5U);
  header.fill(0xA5U);
  image.fill(0xA5U);
  detail::store_u32(receiver.data(), 0x78U, vector.receiver_min);
  detail::store_u32(receiver.data(), 0x7CU, vector.receiver_max);
  detail::store_u32(receiver.data(), 0x80U, vector.receiver_y);
  header[0x0CU] = vector.bitmap_ff != 0U ? 0xFFU : vector.bitmap_kind;
  detail::store_u32(header.data(), 0x20U, vector.bitmap_x);
  detail::store_u32(header.data(), 0x24U, vector.bitmap_extent);

  detail::current = &vector;
  detail::image_address = image.data();
  detail::trace.str({});
  detail::trace.clear();
  auto hooks = detail::dependencies();
  auto& installed = caocao::native::dialog_surface_blit_dependencies();
  installed = hooks;
  if (vector.function == "43AED") {
    caocao::native::draw_dialog_bitmap(
        receiver.data(), nullptr,
        vector.bitmap_present ? header.data() : nullptr,
        vector.include_backdrop);
  } else {
    caocao::native::blit_clamped_dialog_bitmap(
        receiver.data(), nullptr, vector.x, vector.y, vector.width,
        vector.height, image.data(), header.data());
  }
  caocao::native::reset_dialog_surface_blit_dependencies();
  detail::current = nullptr;
  detail::image_address = nullptr;
  return "case=" + vector.name + "|result=00000000|events=" +
      detail::trace.str() + "|bitmap-width=" +
      detail::hex32(vector.function == "43AED" && !vector.bitmap_present
                        ? 0U : detail::load_u32(header.data(), 0x24U));
}

}  // namespace dialog_surface_blit_test_support
