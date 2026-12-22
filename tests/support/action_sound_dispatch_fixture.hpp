#pragma once

#include <caocao/native/action_sound_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_sound_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint8_t dispatch = 0;
  std::uint8_t sound = 0;
  std::uint8_t unit = 0;
  std::int32_t mode = 0;
  std::int32_t restart = 0;
  std::uint32_t result = 0;
  std::uint32_t first_class = 0;
  std::uint32_t second_class = 0;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::size_t start = 0U;
    for (std::size_t field = 0U; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(parse32(fields[1])),
        static_cast<std::uint8_t>(parse32(fields[2])),
        static_cast<std::uint8_t>(parse32(fields[3])),
        static_cast<std::int32_t>(parse32(fields[4])),
        static_cast<std::int32_t>(parse32(fields[5])),
        parse32(fields[6]), parse32(fields[7]), parse32(fields[8]),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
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

inline void __fastcall notify(
    void*, void*, std::uint8_t sound, std::uint8_t unit) noexcept {
  event("notify:" + hex8(sound) + ':' + hex8(unit));
}

inline void __fastcall attack(void*, void*, std::int32_t mode) noexcept {
  event("attack:" + hex32(static_cast<std::uint32_t>(mode)));
}

inline void __fastcall movement(void*, void*) noexcept { event("movement"); }
inline void __fastcall property(void*, void*) noexcept { event("property"); }
inline void __fastcall class_change(void*, void*) noexcept {
  event("class-change");
}
inline void __fastcall slot(void*, void*) noexcept { event("slot"); }
inline void __fastcall item(void*, void*) noexcept { event("item"); }

inline void __fastcall decrement(
    std::uint8_t*, void*, std::uint32_t sound) noexcept {
  event("decrement:" + hex8(sound));
}

inline std::uint32_t __fastcall class_id(
    const void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  if (address == 0x00500010U) {
    event("class:first");
    return context().vector->first_class;
  }
  event("class:second");
  return context().vector->second_class;
}

inline void __cdecl toggle(std::uint32_t value) noexcept {
  event("toggle:" + hex32(value));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 0x30> object{};
  object[0] = vector.sound;
  object[1] = vector.dispatch;
  store_u32(object.data(), 0x04U, 0x00500020U);
  store_u32(object.data(), 0x08U, 0x00500010U);
  store_u32(object.data(), 0x1CU, vector.result);

  caocao::native::action_sound_dispatch_dependencies() = {
      &notify, &attack, &movement, &property, &class_change, &slot, &item,
      &decrement, &class_id, &toggle,
  };
  const auto result = caocao::native::dispatch_action_sound_41dc43(
      object.data(), nullptr, vector.sound, vector.unit,
      vector.mode, vector.restart);
  caocao::native::reset_action_sound_dispatch_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace action_sound_dispatch_test_support
