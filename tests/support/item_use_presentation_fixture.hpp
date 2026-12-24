#pragma once

#include <caocao/native/item_use_presentation.hpp>
#include <caocao/native/object_table_lifecycles.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace item_use_presentation_test_support {

struct Vector {
  std::string name;
  std::uint32_t item = 0;
  std::uint32_t variant = 0;
  std::uint32_t config = 0;
  std::uint32_t availability = 0;
  std::uint32_t class_index = 0;
  std::uint32_t map_width = 0;
  std::uint32_t map_height = 0;
  std::uint32_t condition = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint8_t* item_record = nullptr;
  std::uint8_t* class_record = nullptr;
  std::array<std::uint8_t, 0x48> item_snapshot{};
  std::array<std::uint8_t, 0x19> class_snapshot{};
  void* action_record = nullptr;
  std::uint32_t image_pointer = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex(std::uint32_t value, int width = 8) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

inline void event(const std::string& text) {
  context().events += text + ';';
  if (std::getenv("CAOCAO_TRACE") != nullptr) {
    std::cerr << text << ';' << std::flush;
  }
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> result;
  std::string line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream stream(line);
    std::vector<std::string> values;
    std::string value;
    while (stream >> value) values.push_back(value);
    if (values.size() != 9U) {
      throw std::runtime_error("malformed item-use vector: " + line);
    }
    Vector vector;
    vector.name = values[0];
    vector.item = parse_hex(values[1]);
    vector.variant = parse_hex(values[2]);
    vector.config = parse_hex(values[3]);
    vector.availability = parse_hex(values[4]);
    vector.class_index = parse_hex(values[5]);
    vector.map_width = parse_hex(values[6]);
    vector.map_height = parse_hex(values[7]);
    vector.condition = parse_hex(values[8]);
    result.push_back(vector);
  }
  return result;
}

inline void copy_ascii(std::uint8_t* destination, const char* source) {
  while ((*destination++ = static_cast<std::uint8_t>(*source++)) != 0U) {
  }
}

inline const char* source_name(const void* source) {
  constexpr std::uintptr_t map_mode = 0x00486B00U;
  constexpr std::uintptr_t physical_mode = 0x00486AE0U;
  constexpr std::uintptr_t magic_mode = 0x00486AF0U;
  const auto address = reinterpret_cast<std::uintptr_t>(source);
  if (address == map_mode) return "MAP";
  if (address == physical_mode) return "PHYSICAL";
  if (address == magic_mode) return "MAGIC";
  return "UNKNOWN";
}

inline std::string format_name(const char* format) {
  const auto address = reinterpret_cast<std::uintptr_t>(format);
  if (address == 0x0048B194U) return "AVAILABILITY";
  if (address == 0x0048B19CU) return "ITEM_SUFFIX";
  if (address == 0x0048B1A4U) return "GRADE";
  if (address == 0x0048B1ACU) return "LEVEL";
  return format == nullptr ? "NULL" : std::string(format);
}

inline void __cdecl draw_text(
    const void*, const char* format, std::uint32_t argument) {
  event("text:" + format_name(format) +
        ":" + hex(argument));
}

inline void* __fastcall construct(void* record) {
  context().action_record = record;
  event("construct");
  return record;
}

inline std::uint32_t __fastcall destroy(void* record) {
  event(std::string("destroy:") +
        (record == context().action_record ? "1" : "0"));
  return 0xABCD1234U;
}

inline std::uint32_t __fastcall decode(
    void* resource, void*, std::uint32_t index, std::uint8_t* output) {
  event(std::string("decode:resource=") +
        (resource == context().action_record ? "1" : "0") +
        ":index=" + hex(index) + ":output=" +
        hex(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(output))));
  return 0x900U;
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) {
  event("move:" + hex(x) + ":" + hex(y));
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail) {
  event("surface:" + hex(state) + ":" + hex(color) + ":" + hex(tail));
}

inline std::uint32_t __fastcall resource_data(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) {
  event("data:" + hex(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(container))) +
        ":" + hex(offset) + ":" + hex(first) + ":" + hex(count));
  return context().image_pointer;
}

inline void __fastcall text_state(void*, void*, std::uint32_t value) {
  event("text-state:" + hex(value));
}

inline std::uint32_t __cdecl text_length(const char* text) {
  return static_cast<std::uint32_t>(std::strlen(text));
}

inline std::uint8_t __fastcall availability(const void*, void*, std::uint32_t) {
  return static_cast<std::uint8_t>(context().vector->availability);
}

inline void __cdecl wait_timing() { event("wait-timing"); }
inline void __cdecl release_frame() { event("release-frame"); }
inline void __cdecl retain_frame() { event("retain-frame"); }

inline void* __cdecl copy_string(void* destination, const void* source) {
  event("copy:" + std::string(source_name(source)));
  copy_ascii(static_cast<std::uint8_t*>(destination), source_name(source));
  return destination;
}

inline std::uint32_t __cdecl condition_class(std::uint32_t index) {
  event("condition-class:" + hex(index));
  return context().vector->condition;
}

inline void __fastcall play_sound(
    void* state, std::int32_t sound, std::int32_t restart) {
  event("sound:" + hex(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(state))) +
        ":" + hex(static_cast<std::uint32_t>(sound)) +
        ":" + hex(static_cast<std::uint32_t>(restart)));
}

inline std::uint8_t __fastcall scaled(
    const void*, void*, std::int32_t count) {
  event("scaled:" + hex(static_cast<std::uint32_t>(count)));
  return static_cast<std::uint8_t>(context().vector->availability + count);
}

inline void __fastcall top_layer(void*, void*) { event("top-layer"); }

inline bool __cdecl config_is_three() {
  return context().vector->config != 0U;
}

inline bool __fastcall open_resource(void*, void*, const char* path) {
  event("open:" + std::string(path));
  return true;
}

inline void* __fastcall nondigit_name(void*, void*) {
  event("nondigits");
  return context().item_record + 0x37U;
}

inline std::uint8_t __fastcall class_selector(
    const void*, void*, std::uint32_t) {
  return static_cast<std::uint8_t>(context().vector->class_index);
}

inline void __fastcall dialog(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style) {
  event("dialog:" + hex(x) + ":" + hex(y) + ":" + hex(width) +
        ":" + hex(height) + ":" + hex(style));
}

inline void __cdecl bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t*) {
  event("bitmap:" + hex(static_cast<std::uint32_t>(x)) +
        ":" + hex(static_cast<std::uint32_t>(y)) +
        ":" + hex(width) + ":" +
        hex(static_cast<std::uint32_t>(height)));
}

inline void __cdecl action_event(
    std::uint32_t action, std::uint32_t code,
    std::uint32_t start, std::uint32_t end) {
  event("action:" + hex(action) + ":" + hex(code) + ":" +
        hex(start) + ":" + hex(end));
}

inline std::uint32_t __cdecl map_width() {
  return context().vector->map_width;
}

inline std::uint32_t __cdecl map_height() {
  return context().vector->map_height;
}

inline void* __fastcall identity(void* object, void*) {
  return object;
}

inline std::uint32_t __cdecl title_action(
    std::uint32_t mode, const std::uint32_t* arguments) {
  event("title:" + hex(mode) + ":" + hex(
            static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(arguments))));
  return 1;
}

inline std::uint32_t __fastcall close_resource(void*, void*) {
  event("close-resource");
  return 1;
}

inline void __cdecl cursor_hold(std::int32_t amount) {
  event("cursor-hold:" + hex(static_cast<std::uint32_t>(amount)));
}

inline void __fastcall deadline(void*, void*, std::uint32_t amount) {
  event("deadline:" + hex(amount));
}

inline caocao::native::ItemUsePresentationDependencies dependencies() {
  return {
      &draw_text, &destroy, &decode, &move_text, &configure_surface,
      &resource_data, &construct, &text_state, &text_length, &availability,
      &wait_timing, &copy_string, &condition_class, &play_sound, &scaled,
      &release_frame, &top_layer, &config_is_three, &open_resource,
      &retain_frame, &nondigit_name, &class_selector, &dialog, &bitmap,
      &action_event, &map_height, &map_width, &identity, &title_action,
      &close_resource, &cursor_hold, &deadline, &text_state, &text_state,
      "ITEM.E5",
  };
}

inline std::uint32_t fnv1a(const void* data, std::size_t size) {
  auto hash = 0x811C9DC5U;
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& item_use_vector) {
  auto& current = context();
  current = {};
  current.vector = &item_use_vector;
  current.image_pointer = 0x20004000U;

  caocao::native::seed_differential_object_table_storage(0);
  auto& storage = caocao::native::object_table_storage();
  if (item_use_vector.item < 0x200U) {
    current.item_record = storage.data() + 0xA28U +
        static_cast<std::size_t>(item_use_vector.item) * 0x48U;
  }
  current.class_record = storage.data() +
      static_cast<std::size_t>(item_use_vector.class_index) * 0x19U;
  if (current.item_record != nullptr) {
    std::memset(current.item_record, 0, 0x48U);
    copy_ascii(current.item_record + 8U, "111ITEM NAME");
    copy_ascii(current.item_record + 0x37U, "ITEM NAME");
    current.item_record[0x2E] =
        static_cast<std::uint8_t>(item_use_vector.class_index);
    current.item_record[0x2F] =
        static_cast<std::uint8_t>(item_use_vector.availability);
    current.item_record[0x31] =
        static_cast<std::uint8_t>(item_use_vector.class_index);
    current.item_record[0x32] =
        static_cast<std::uint8_t>(item_use_vector.availability);
  }
  std::memset(current.class_record, 0, 0x19U);
  copy_ascii(current.class_record, "CLASS NAME");

  caocao::native::item_use_presentation_dependencies() = dependencies();
  caocao::native::render_item_use_presentation(
      nullptr, nullptr, item_use_vector.item,
      static_cast<std::uint8_t>(item_use_vector.variant));
  caocao::native::reset_item_use_presentation_dependencies();

  if (current.item_record != nullptr) {
    std::memcpy(current.item_snapshot.data(), current.item_record, 0x48U);
  }
  std::memcpy(current.class_snapshot.data(), current.class_record, 0x19U);
  return "events=" + hex(fnv1a(current.events.data(), current.events.size())) +
         " state=" + hex(fnv1a(current.item_snapshot.data(),
                                 current.item_snapshot.size())) + ":" +
         hex(fnv1a(current.class_snapshot.data(),
                   current.class_snapshot.size()));
}

inline const std::string& last_events() { return context().events; }

}  // namespace item_use_presentation_test_support
