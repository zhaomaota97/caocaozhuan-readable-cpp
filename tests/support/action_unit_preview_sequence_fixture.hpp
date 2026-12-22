#pragma once

#include <caocao/native/action_unit_preview_sequence.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_preview_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t flag604 = 0;
  std::string ids;
  std::uint32_t camera_x = 0;
  std::uint32_t camera_y = 0;
  std::array<std::uint16_t, 3> coordinates{};
  std::array<std::uint32_t, 3> modes{};
  std::array<std::uint32_t, 3> slot84{};
  std::array<std::uint32_t, 3> slot254{};
  std::array<std::uint32_t, 3> scores{};
  std::array<std::uint32_t, 3> classes{};
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  for (std::size_t index = 0; index <= line.size(); ++index) {
    if (index == line.size() || line[index] == '\t') {
      fields.push_back(line.substr(start, index - start));
      start = index + 1;
    }
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    Vector vector;
    vector.name = fields[0];
    vector.operation =
        static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16));
    vector.flag604 =
        static_cast<std::uint32_t>(std::stoul(fields[2], nullptr, 16));
    vector.ids = fields[3];
    vector.camera_x =
        static_cast<std::uint32_t>(std::stoul(fields[4], nullptr, 16));
    vector.camera_y =
        static_cast<std::uint32_t>(std::stoul(fields[5], nullptr, 16));
    vector.coordinates[1] = static_cast<std::uint16_t>(
        std::stoul(fields[6], nullptr, 16));
    vector.modes[1] =
        static_cast<std::uint32_t>(std::stoul(fields[7], nullptr, 16));
    vector.slot84[1] =
        static_cast<std::uint32_t>(std::stoul(fields[8], nullptr, 16));
    vector.slot254[1] =
        static_cast<std::uint32_t>(std::stoul(fields[9], nullptr, 16));
    vector.scores[1] =
        static_cast<std::uint32_t>(std::stoul(fields[10], nullptr, 16));
    vector.classes[1] =
        static_cast<std::uint32_t>(std::stoul(fields[11], nullptr, 16));
    vector.coordinates[2] = static_cast<std::uint16_t>(
        std::stoul(fields[12], nullptr, 16));
    vector.modes[2] =
        static_cast<std::uint32_t>(std::stoul(fields[13], nullptr, 16));
    vector.slot84[2] =
        static_cast<std::uint32_t>(std::stoul(fields[14], nullptr, 16));
    vector.slot254[2] =
        static_cast<std::uint32_t>(std::stoul(fields[15], nullptr, 16));
    vector.scores[2] =
        static_cast<std::uint32_t>(std::stoul(fields[16], nullptr, 16));
    vector.classes[2] =
        static_cast<std::uint32_t>(std::stoul(fields[17], nullptr, 16));
    result.push_back(vector);
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x700> receiver{};
  std::array<std::uint8_t, 2> coordinates{};
  std::array<std::uint32_t, 256> flags{};
  std::array<std::uint32_t, 256> score_for_class{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t selector_from_record(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::uint32_t>((address - 0x004B2C50U) / 0x24U) & 0xFFU;
}

inline void __fastcall preview(
    void* receiver, void*, std::uint32_t index) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(receiver);
  event("preview:" + hex32(index) + ':' + hex32(bytes[1]));
}

inline std::uintptr_t __fastcall coordinates(
    const void* record, void*) noexcept {
  auto& current = context();
  const auto selector = selector_from_record(record);
  const auto value = current.vector->coordinates[selector];
  current.coordinates[0] = static_cast<std::uint8_t>(value);
  current.coordinates[1] = static_cast<std::uint8_t>(value >> 8U);
  event("coordinates:" + hex32(selector) + ':' + hex32(value));
  return reinterpret_cast<std::uintptr_t>(current.coordinates.data());
}

inline std::uint8_t* __fastcall copy(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  const auto first = source[0];
  const auto second = source[1];
  destination[0] = first;
  destination[1] = second;
  event("copy:" + hex32(first) + ':' + hex32(second));
  return destination;
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  const auto value = context().vector->camera_x;
  event("camera-x:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  const auto value = context().vector->camera_y;
  event("camera-y:" + hex32(value));
  return value;
}

inline void __fastcall deadline(void*, void*, std::uint32_t value) noexcept {
  event("deadline:" + hex32(value));
}

inline void __cdecl wait() noexcept { event("wait"); }
inline void __cdecl retain() noexcept { event("retain"); }
inline void __cdecl release() noexcept { event("release"); }

inline void __cdecl tile(std::int32_t x, std::int32_t y) noexcept {
  event("tile:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)));
}

inline std::uint32_t __fastcall action_value(
    const void* record, void*) noexcept {
  const auto selector = selector_from_record(record);
  const auto value = context().vector->modes[selector];
  event("value:" + hex32(selector) + ':' + hex32(value));
  return value;
}

inline void __cdecl map_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit) noexcept {
  event("unit:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(unit));
}

inline std::uint32_t __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event("lookup:" + hex32(offset) + ':' + hex32(first) + ':' + hex32(count));
  return 0x30000000U + offset;
}

inline void __cdecl image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit,
    const std::uint8_t* pixels) noexcept {
  event("image:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(unit) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(pixels))));
}

inline void __cdecl label(
    std::uint32_t unit, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow) noexcept {
  event("label:" + hex32(unit) + ':' + hex32(value) + ':' + hex32(color) +
        ':' + hex32(shadow));
}

inline void __fastcall sound(
    void*, void*, std::int32_t code, std::int32_t restart) noexcept {
  event("sound:" + hex32(static_cast<std::uint32_t>(code)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline std::uint32_t __fastcall unit_class(
    const void* record, void*) noexcept {
  const auto selector = selector_from_record(record);
  const auto value = context().vector->classes[selector];
  event("class:" + hex32(selector) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __cdecl subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto result = first < second ? 0U : first - second;
  event("subtract:" + hex32(first) + ':' + hex32(second) + ':' +
        hex32(result));
  return result;
}

inline std::uint32_t __fastcall score(
    const void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto class_id =
      static_cast<std::uint32_t>((address - 0x004A1B68U) / 0x48U) & 0xFFU;
  const auto value = context().score_for_class[class_id];
  event("score:" + hex32(class_id) + ':' + hex32(value));
  return value;
}

inline void __fastcall bits(void* record, void*, std::uint32_t value) noexcept {
  const auto selector = selector_from_record(record);
  context().flags[selector] |= value;
  event("bits:" + hex32(selector) + ':' + hex32(value));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.receiver.fill(0);
  current.flags.fill(0);
  current.score_for_class.fill(0);
  for (std::size_t index = 1; index < current.vector->classes.size(); ++index) {
    current.score_for_class[current.vector->classes[index]] =
        current.vector->scores[index];
  }

  std::size_t list_index = 0;
  for (; list_index * 2 + 1 < vector.ids.size() && list_index < 0x100;
       ++list_index) {
    current.receiver[0x10 + list_index] = static_cast<std::uint8_t>(
        std::stoul(vector.ids.substr(list_index * 2, 2), nullptr, 16));
  }
  if (list_index < 0x100) current.receiver[0x10 + list_index] = 0xFFU;
  current.receiver[1] = 0xA5U;
  for (std::size_t selector = 1; selector < vector.slot84.size(); ++selector) {
    std::memcpy(current.receiver.data() + 0x84 + selector * 4,
                &vector.slot84[selector], sizeof(std::uint32_t));
    std::memcpy(current.receiver.data() + 0x254 + selector * 4,
                &vector.slot254[selector], sizeof(std::uint32_t));
  }
  std::memcpy(current.receiver.data() + 0x604, &vector.flag604,
              sizeof(std::uint32_t));

  caocao::native::action_unit_preview_sequence_dependencies() = {
      &preview,
      &coordinates,
      &copy,
      &camera_x,
      &camera_y,
      &deadline,
      &wait,
      &retain,
      &tile,
      &action_value,
      &map_unit,
      &lookup,
      &image,
      &release,
      &label,
      &sound,
      &unit_class,
      &subtract,
      &score,
      &bits,
  };
  caocao::native::update_action_unit_preview_404186(
      current.receiver.data(), nullptr, vector.operation);
  caocao::native::reset_action_unit_preview_sequence_dependencies();

  return "name=" + vector.name + " first=" +
      hex32(current.receiver[1]) + " flags=" + hex32(current.flags[1]) + ':' +
      hex32(current.flags[2]) + " events=" + current.events;
}

}  // namespace action_unit_preview_sequence_test_support
