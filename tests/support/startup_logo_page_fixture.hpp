#pragma once

#include <caocao/native/action_record_order.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/startup_logo.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_logo_page_test_support {

using namespace caocao::native;

constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kAvatarPixels = 0x004AD0A8U;
constexpr std::uintptr_t kAvatarBackup = 0x004AAB98U;
constexpr std::uint32_t kRecordStride = 0x48U;

struct Vector {
  std::string name;
  std::uint32_t page = 0U;
  std::uint32_t order = 0U;
  std::uint32_t clear = 0U;
  std::uint32_t width = 0U;
  std::uint32_t title_length = 0U;
  std::uint32_t rank = 0U;
  std::uint32_t rate = 0U;
  std::uint32_t level = 0U;
  std::uint32_t class_index = 0U;
  std::vector<std::uint8_t> title;
  std::vector<std::uint8_t> class_name;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* selected_record = nullptr;
  std::uint8_t* portrait = nullptr;
  std::uint8_t* backup = nullptr;
  std::uint32_t container_count = 0U;
  std::string trace;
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

inline std::string hex_bytes(
    const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::hex;
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::string hex_cstring(const std::uint8_t* bytes) {
  std::size_t count = 0U;
  while (count < 64U && bytes[count] != 0U) ++count;
  ++count;
  return hex_bytes(bytes, count);
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  if (value.size() % 2U != 0U) return {};
  for (std::size_t index = 0U; index < value.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2U), nullptr, 16)));
  }
  return result;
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
    if (fields.size() != 12U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), parse_bytes(fields[10]), parse_bytes(fields[11]),
    });
  }
  return vectors;
}

inline std::string pointer_label(const void* pointer) {
  auto& current = context();
  if (pointer == current.portrait) return "avatar";
  if (pointer == current.backup) return "backup";
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (value >= 0x02000000U && value < 0x03000000U) {
    return "container:" + hex32(value);
  }
  return "pointer:" + hex32(value);
}

inline std::string record_description(const void* pointer) {
  auto& current = context();
  const auto* const bytes = static_cast<const std::uint8_t*>(pointer);
  const auto selected = bytes == current.selected_record ? "selected" : "other";
  std::ostringstream output;
  output << selected << ":" << hex32(bytes[0x27]) << ":"
         << hex32(bytes[0x29]) << ":" << hex32(bytes[0x2A]) << ":"
         << hex32(bytes[0x2B]) << ":" << hex32(bytes[0x2C]) << ":"
         << hex_bytes(bytes + 8U, 16U);
  return output.str();
}

inline std::int32_t __fastcall record_width(
    const void* record, void*) noexcept {
  auto& current = context();
  current.trace += "width:" + record_description(record) + ":" +
      hex32(current.vector->width) + ";";
  return static_cast<std::int32_t>(current.vector->width);
}

inline bool __cdecl configuration_is_clear(std::uint32_t order) noexcept {
  auto& current = context();
  current.trace += "clear:" + hex32(order) + ":" +
      hex32(current.vector->clear) + ";";
  return current.vector->clear != 0U;
}

inline std::uint8_t* __cdecl copy_nondigits(void* record) noexcept {
  auto& current = context();
  static std::vector<std::uint8_t> title;
  title = current.vector->title;
  title.push_back(0U);
  current.trace += "nondigits:" + record_description(record) + ":" +
      hex_bytes(title.data(), title.size()) + ";";
  return title.data();
}

inline std::uint32_t __fastcall container(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  auto& current = context();
  const auto value = 0x02000000U + current.container_count++;
  current.trace += "container:" + hex32(offset) + ":" + hex32(first) +
      ":" + hex32(count) + ":" + hex32(value) + ";";
  return value;
}

inline std::uint32_t __fastcall decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  auto& current = context();
  current.trace += "decode:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(resource))) + ":" +
      hex32(static_cast<std::uint32_t>(index)) + ":" +
      pointer_label(output) + ";";
  return 0U;
}

inline void __cdecl capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "capture:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
      hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      pointer_label(bitmap) + ";";
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
      hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      pointer_label(bitmap) + ";";
}

inline void __cdecl fill_pixels(
    std::uint8_t* pixels, std::uint32_t count, std::uint32_t value) noexcept {
  context().trace += "fill:" + pointer_label(pixels) + ":" + hex32(count) +
      ":" + hex32(value) + ";";
}

inline void __cdecl gray_pixels(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height) noexcept {
  context().trace += "gray:" + pointer_label(pixels) + ":" +
      hex32(static_cast<std::uint32_t>(width)) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ";";
}

inline void* __cdecl copy_pixels(
    const void* source, void* destination, std::uint32_t count) noexcept {
  context().trace += "copy:" + pointer_label(source) + ":" +
      pointer_label(destination) + ":" + hex32(count) + ";";
  return destination;
}

inline void __cdecl blend_pixels(
    std::int32_t width, std::int32_t height, const std::uint8_t* first,
    const std::uint8_t* second, std::uint8_t* destination,
    std::uint8_t frame, std::int32_t argument, const std::uint8_t* buffer,
    std::uint8_t flag) noexcept {
  context().trace += "blend:" +
      hex32(static_cast<std::uint32_t>(width)) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      pointer_label(first) + ":" + pointer_label(second) + ":" +
      pointer_label(destination) + ":" + hex32(frame) + ":" +
      hex32(static_cast<std::uint32_t>(argument)) + ":" +
      pointer_label(buffer) + ":" + hex32(flag) + ";";
}

inline void __cdecl set_text_value(
    const char* name, std::uint32_t value) noexcept {
  context().trace += std::string(name) + ":" + hex32(value) + ";";
}

inline void __cdecl set_text_state(std::uint32_t value) noexcept {
  set_text_value("state", value);
}
inline void __cdecl set_text_shadow(std::uint32_t value) noexcept {
  set_text_value("shadow", value);
}
inline void __cdecl set_text_color(std::uint32_t value) noexcept {
  set_text_value("color", value);
}
inline void __cdecl set_text_shadow_color(std::uint32_t value) noexcept {
  set_text_value("shadow-color", value);
}
inline void __cdecl set_text_tail_color(std::uint32_t value) noexcept {
  set_text_value("tail", value);
}
inline void __cdecl move_text(std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "move:" + hex32(x) + ":" + hex32(y) + ";";
}

inline void __cdecl draw_formatted(
    const char* format, const std::uint32_t* arguments,
    std::uint32_t count) noexcept {
  auto& current = context();
  const auto format_bytes =
      hex_cstring(reinterpret_cast<const std::uint8_t*>(format));
  current.trace += "format:" + format_bytes + ":";
  if (count == 1U && format_bytes == "257300") {
    current.trace += hex_cstring(reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(arguments[0])));
  } else {
    for (std::uint32_t index = 0U; index < count; ++index) {
      current.trace += (index == 0U ? "" : ",") + hex32(arguments[index]);
    }
  }
  current.trace += ";";
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  auto& current = context();
  current.trace += "length:" +
      hex_cstring(reinterpret_cast<const std::uint8_t*>(text)) + ":" +
      hex32(current.vector->title_length) + ";";
  return current.vector->title_length;
}

inline const char* __cdecl class_name(std::uint8_t index) noexcept {
  auto& current = context();
  static std::string name;
  name.assign(current.vector->class_name.begin(),
              current.vector->class_name.end());
  name.push_back('\0');
  (void)index;
  return name.c_str();
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}
inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}
inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline:" + hex32(amount) + ";";
}
inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline void populate_record(
    std::uint8_t* record, const Vector& vector) noexcept {
  std::fill(record, record + kRecordStride, 0U);
  for (std::size_t index = 0U;
       index < vector.title.size() && index < 0x2FU; ++index) {
    record[8U + index] = vector.title[index];
  }
  record[0x27] = static_cast<std::uint8_t>(vector.rank);
  record[0x29] = static_cast<std::uint8_t>(vector.rate);
  record[0x2A] = static_cast<std::uint8_t>(vector.clear);
  record[0x2B] = static_cast<std::uint8_t>(vector.class_index);
  record[0x2C] = static_cast<std::uint8_t>(vector.level);
}

inline std::string run(const Vector& vector) {
  reset_startup_logo_dependencies();
  reset_action_record_order_dependencies();
  object_table_storage().fill(0U);

  auto& current = context();
  current.vector = &vector;
  current.container_count = 0U;
  current.selected_record = vector.order < 0x200U
      ? differential_action_record(vector.order) : nullptr;
  current.portrait = object_table_storage().data() +
      (kAvatarPixels - kObjectTableStorageBase);
  current.backup = object_table_storage().data() +
      (kAvatarBackup - kObjectTableStorageBase);
  current.trace.clear();

  if (current.selected_record != nullptr) {
    populate_record(current.selected_record, vector);
  }
  static std::uint32_t order[0x1AU]{};
  for (auto& value : order) value = 0U;
  if (vector.page < 0x1AU) order[vector.page] = vector.order;
  action_record_order_dependencies().order = order;

  auto& dependencies = startup_logo_dependencies();
  dependencies.record_width = &record_width;
  dependencies.action_record_configuration_is_clear = &configuration_is_clear;
  dependencies.copy_nondigits = &copy_nondigits;
  dependencies.container = &container;
  dependencies.decode_resource = &decode_resource;
  dependencies.capture_bitmap = &capture_bitmap;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.fill_pixels = &fill_pixels;
  dependencies.gray_pixels = &gray_pixels;
  dependencies.copy_pixels = &copy_pixels;
  dependencies.blend_pixels = &blend_pixels;
  dependencies.set_text_state = &set_text_state;
  dependencies.set_text_shadow = &set_text_shadow;
  dependencies.set_text_color = &set_text_color;
  dependencies.set_text_shadow_color = &set_text_shadow_color;
  dependencies.set_text_tail_color = &set_text_tail_color;
  dependencies.move_text = &move_text;
  dependencies.draw_formatted = &draw_formatted;
  dependencies.string_length = &string_length;
  dependencies.class_name = &class_name;
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait_for_deadline = &wait_for_deadline;

  render_startup_logo_page(vector.page);
  const auto result = "name=" + vector.name + " trace=" + current.trace;
  reset_startup_logo_dependencies();
  reset_action_record_order_dependencies();
  current.vector = nullptr;
  current.selected_record = nullptr;
  current.portrait = nullptr;
  current.backup = nullptr;
  return result;
}

}  // namespace startup_logo_page_test_support
