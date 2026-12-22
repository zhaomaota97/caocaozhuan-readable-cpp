#pragma once

#include <caocao/native/action_special_image_preview.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_special_image_preview_test_support {

struct Vector {
  std::string name;
  std::uint8_t selector = 0;
  std::uint8_t mode = 0;
  std::uint8_t icon = 0;
  std::uint8_t index = 0;
  std::uint32_t slot84 = 0;
  std::uint32_t slot254 = 0;
  std::uint32_t flag604 = 0;
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields{};
    std::size_t field = 0;
    std::size_t start = 0;
    for (std::size_t index = 0; index <= line.size() && field < 8; ++index) {
      if (index == line.size() || line[index] == '\t') {
        fields[field++] = line.substr(start, index - start);
        start = index + 1;
      }
    }
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(std::stoul(fields[1], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[2], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[3], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[4], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[5], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[6], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[7], nullptr, 16)),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint8_t __fastcall icon(
    const void* record, void*, std::uint32_t selector) noexcept {
  event("icon:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex32(selector) + ':' +
      hex32(context().vector->icon));
  return context().vector->icon;
}

inline std::uint8_t __fastcall state(const void* record, void*) noexcept {
  event("state:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(context().vector->mode));
  return context().vector->mode;
}

inline std::uint32_t __fastcall lookup(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  event("lookup:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(container))) + ':' + hex32(offset) + ':' +
      hex32(first_index) + ':' + hex32(count));
  return 0x20000000U + offset;
}

inline void* __fastcall construct(void* resource, void*) noexcept {
  auto* const words = static_cast<std::uint32_t*>(resource);
  words[0] = 0xA1B2C3D4U;
  event("construct:a1b2c3d4");
  return resource;
}

inline bool __fastcall open(
    void* resource, void*, const char* path) noexcept {
  event("open:" + hex32(*static_cast<const std::uint32_t*>(resource)) + ':' +
        std::string(path));
  return true;
}

inline std::uint32_t __fastcall decode(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  event("decode:" + hex32(*static_cast<const std::uint32_t*>(resource)) + ':' +
        hex32(static_cast<std::uint32_t>(index)) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(output))));
  return 1U;
}

inline std::uint32_t __fastcall close_resource(void* resource, void*) noexcept {
  event("close:" + hex32(*static_cast<const std::uint32_t*>(resource)));
  return 1U;
}

inline void __cdecl reverse(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  event("reverse:" + hex32(width) + ':' + hex32(static_cast<std::uint32_t>(rows)) +
        ':' + hex32(static_cast<std::uint32_t>(source)) + ':' +
        hex32(static_cast<std::uint32_t>(destination)));
}

inline void __cdecl copy(
    void* destination, const void* source, std::uint32_t size) noexcept {
  event("copy:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(destination))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(source))) + ':' + hex32(size));
}

inline std::uint32_t __fastcall destroy(void* resource, void*) noexcept {
  event("destroy:" + hex32(*static_cast<const std::uint32_t*>(resource)));
  return 1U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  std::array<std::uint8_t, 0x700> receiver{};
  receiver[1] = vector.selector;
  const std::uint32_t selected = vector.index & 0xFFU;
  std::memcpy(receiver.data() + 0x84U + selected * 4U, &vector.slot84,
              sizeof(vector.slot84));
  std::memcpy(receiver.data() + 0x254U + selected * 4U, &vector.slot254,
              sizeof(vector.slot254));
  std::memcpy(receiver.data() + 0x604U, &vector.flag604,
              sizeof(vector.flag604));
  caocao::native::action_special_image_preview_dependencies() = {
      &icon,
      &state,
      &lookup,
      &construct,
      &open,
      &decode,
      &close_resource,
      &reverse,
      &copy,
      &destroy,
      "UNIT_SPC.E5",
  };
  caocao::native::preview_action_special_image_403d85(
      receiver.data(), nullptr, vector.index);
  caocao::native::reset_action_special_image_preview_dependencies();
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::memcpy(&x, receiver.data() + 0x60C, sizeof(x));
  std::memcpy(&y, receiver.data() + 0x610, sizeof(y));
  return "name=" + vector.name + " offsets=" + hex32(x) + ':' + hex32(y) +
      " events=" + current.events;
}

}  // namespace action_special_image_preview_test_support
