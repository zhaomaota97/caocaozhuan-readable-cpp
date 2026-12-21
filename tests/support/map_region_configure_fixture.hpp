#pragma once

#include <caocao/native/map_region_configure.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_region_configure_test_support {

struct Vector {
  std::string name;
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::uint32_t camera_x = 0;
  std::uint32_t camera_y = 0;
  std::string expected_events;
};

struct Context {
  std::string events;
  std::uint32_t lookup_count = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& text) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto end = text.find('\t', start);
    fields.push_back(text.substr(start, end - start));
    if (end == std::string::npos) return fields;
    start = end + 1;
  }
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    const auto fields = split(line);
    if (fields.size() != 8U) continue;
    vectors.push_back({fields[0], number(fields[1]), number(fields[2]),
                       number(fields[3]), number(fields[4]), number(fields[5]),
                       number(fields[6]), fields[7]});
  }
  return vectors;
}

inline std::array<std::uint8_t, 4> buffers[3]{};

inline std::string buffer_name(const std::uint8_t* pointer) {
  for (std::size_t index = 0; index < 3U; ++index) {
    if (pointer == buffers[index].data()) {
      return "b" + std::to_string(index);
    }
  }
  return "external";
}

inline void __cdecl retain() noexcept {
  context().events += "retain/";
}

inline void __cdecl release() noexcept {
  context().events += "release/";
}

inline void __cdecl configure(std::uint32_t state, std::uint32_t color,
                              std::uint32_t tail) noexcept {
  context().events += "configure=" + hex8(state) + ':' + hex8(color) + ':' +
      hex8(tail) + '/';
}

inline std::uint32_t __cdecl lookup(void* object, std::uint32_t offset,
                                    std::uint32_t first,
                                    std::uint32_t count) noexcept {
  const auto index = context().lookup_count++;
  const auto object_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  context().events += "lookup=" + hex8(object_address) + ':' +
      hex8(offset) + ':' + hex8(first) + ':' + hex8(count) + ":b" +
      std::to_string(index) + '/';
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      buffers[index].data()));
}

inline void __cdecl capture(std::int32_t x, std::int32_t y,
                            std::uint32_t width, std::int32_t height,
                            std::uint8_t* bitmap) noexcept {
  context().events += "capture=" + hex8(static_cast<std::uint32_t>(x)) + ':' +
      hex8(static_cast<std::uint32_t>(y)) + ':' + hex8(width) + ':' +
      hex8(static_cast<std::uint32_t>(height)) + ':' +
      buffer_name(bitmap) + '/';
}

inline void __cdecl tint(std::uint8_t* pixels, std::int32_t width,
                         std::int32_t height, std::uint8_t shade) noexcept {
  context().events += "tint=" + hex8(static_cast<std::uint32_t>(width)) + ':' +
      hex8(static_cast<std::uint32_t>(height)) + ':' + hex8(shade) + ':' +
      buffer_name(pixels) + '/';
}

inline void __cdecl draw(std::int32_t x, std::int32_t y,
                         std::uint32_t width, std::int32_t height,
                         const std::uint8_t* bitmap) noexcept {
  context().events += "draw=" + hex8(static_cast<std::uint32_t>(x)) + ':' +
      hex8(static_cast<std::uint32_t>(y)) + ':' + hex8(width) + ':' +
      hex8(static_cast<std::uint32_t>(height)) + ':' +
      buffer_name(bitmap) + '/';
}

inline void __cdecl line(std::int32_t x1, std::int32_t y1,
                         std::int32_t x2, std::int32_t y2,
                         std::uint32_t pattern) noexcept {
  context().events += "line=" + hex8(static_cast<std::uint32_t>(x1)) + ':' +
      hex8(static_cast<std::uint32_t>(y1)) + ':' +
      hex8(static_cast<std::uint32_t>(x2)) + ':' +
      hex8(static_cast<std::uint32_t>(y2)) + ':' + hex8(pattern) + '/';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.events.clear();
  current.lookup_count = 0;

  std::array<std::uint8_t, 0x50> camera{};
  std::memcpy(camera.data() + 0x3c, &vector.camera_x, sizeof(std::uint32_t));
  std::memcpy(camera.data() + 0x40, &vector.camera_y, sizeof(std::uint32_t));

  caocao::native::map_region_configure_dependencies() = {
      &retain,
      &configure,
      &lookup,
      &capture,
      &tint,
      &draw,
      &line,
      &release,
  };
  caocao::native::configure_map_region_453c17(
      camera.data(), nullptr, vector.x, vector.y, vector.width,
      vector.height);
  caocao::native::reset_map_region_configure_dependencies();

  std::ostringstream fields;
  fields << "fields=" << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0x44U; index <= 0x47U; ++index) {
    fields << std::setw(2) << static_cast<unsigned>(camera[index]);
  }
  fields << '/';
  return "name=" + vector.name + " events=" + current.events + fields.str();
}

}  // namespace map_region_configure_test_support
