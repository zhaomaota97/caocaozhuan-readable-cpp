#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/item_use_commit.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace item_use_commit_test_support {

struct Vector {
  std::string name;
  std::uint32_t item_index = 0;
  std::uint32_t amount = 0;
  std::uint32_t show_item = 0;
  std::uint32_t target = 0;
  std::uint32_t scan_identity = 0;
  std::uint32_t scan_configuration = 0;
  std::uint32_t scan_available = 0;
  std::uint32_t scan_index = 0;
  std::uint32_t high_resolved = 0;
  std::uint32_t action_unit_index = 0;
  std::uint32_t packed_coordinates = 0;
  std::uint32_t origin_low = 0;
  std::uint32_t origin_high = 0;
  std::uint32_t item_class = 0;
  std::uint32_t early_flag = 0;
  std::uint32_t secondary = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x20> receiver{};
  std::array<std::array<std::uint8_t, 0x24>, 0x73> units{};
  std::array<std::uint8_t, 0x900> captured{};
  std::array<std::uint8_t, 0x900> item_pixels{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex(std::uint32_t value, int width = 8) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (!std::getline(stream, line)) return {};
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string values[16];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.item_index = parse_hex(values[0]);
    vector.amount = parse_hex(values[1]);
    vector.show_item = parse_hex(values[2]);
    vector.target = parse_hex(values[3]);
    vector.scan_identity = parse_hex(values[4]);
    vector.scan_configuration = parse_hex(values[5]);
    vector.scan_available = parse_hex(values[6]);
    vector.scan_index = parse_hex(values[7]);
    vector.high_resolved = parse_hex(values[8]);
    vector.action_unit_index = parse_hex(values[9]);
    vector.packed_coordinates = parse_hex(values[10]);
    vector.origin_low = parse_hex(values[11]);
    vector.origin_high = parse_hex(values[12]);
    vector.item_class = parse_hex(values[13]);
    vector.early_flag = parse_hex(values[14]);
    vector.secondary = parse_hex(values[15]);
    std::getline(fields, vector.expected);
    while (!vector.expected.empty() &&
           (vector.expected.front() == ' ' || vector.expected.front() == '\t')) {
      vector.expected.erase(vector.expected.begin());
    }
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint32_t fnv1a(
    const std::uint8_t* bytes, std::size_t count) noexcept {
  std::uint32_t hash = 0x811C9DC5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void event(const std::string& value) {
  context().events += value;
  context().events.push_back(';');
}

inline int unit_index(const void* pointer) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  for (std::size_t index = 0; index < 0x73U; ++index) {
    const auto start = reinterpret_cast<std::uintptr_t>(
        caocao::native::differential_unit_record(
            static_cast<std::uint32_t>(index)));
    if (address == start) return static_cast<int>(index);
  }
  return -1;
}

inline void prepare(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  for (std::size_t index = 0; index < state.receiver.size(); ++index) {
    state.receiver[index] = static_cast<std::uint8_t>(0x20U + index);
  }
  for (std::size_t unit = 0; unit < state.units.size(); ++unit) {
    for (std::size_t byte = 0; byte < state.units[unit].size(); ++byte) {
      state.units[unit][byte] = static_cast<std::uint8_t>(
          unit * 7U + byte * 13U + 1U);
    }
  }
  state.captured.fill(0);
  state.item_pixels.fill(0);
}

inline std::uint32_t __fastcall unit_identity(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto& vector = *context().vector;
  const auto value = index == static_cast<int>(vector.scan_index)
      ? vector.scan_identity
      : static_cast<std::uint32_t>(0x1000U + index);
  event("identity:" + hex(static_cast<std::uint32_t>(index)) + ':' +
        hex(value));
  return value;
}

inline std::uint8_t __fastcall unit_configuration(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto& vector = *context().vector;
  const auto value = index == static_cast<int>(vector.scan_index)
      ? static_cast<std::uint8_t>(vector.scan_configuration)
      : static_cast<std::uint8_t>(1);
  event("configuration:" + hex(static_cast<std::uint32_t>(index)) + ':' +
        hex(value, 2));
  return value;
}

inline std::uint32_t __fastcall unit_available(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto& vector = *context().vector;
  const auto value = index == static_cast<int>(vector.scan_index)
      ? vector.scan_available : 0U;
  event("available:" + hex(static_cast<std::uint32_t>(index)) + ':' +
        hex(value));
  return value;
}

inline std::uint32_t __fastcall second_field(void*, void*) noexcept {
  const auto value = context().vector->high_resolved;
  event("high:second:" + hex(value));
  return value;
}

inline std::uint32_t __fastcall first_field(void*, void*) noexcept {
  const auto value = context().vector->high_resolved;
  event("high:first:" + hex(value));
  return value;
}

inline void __cdecl action_event(
    std::uint32_t identity, std::uint32_t code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept {
  event("event:" + hex(identity) + ':' + hex(code) + ':' +
        hex(start_delay) + ':' + hex(finish_delay));
}

inline std::uint8_t __fastcall action_index(const std::uint16_t*, void*) noexcept {
  const auto value = context().vector->action_unit_index;
  event("index:" + hex(value, 2));
  return static_cast<std::uint8_t>(value);
}

inline std::uintptr_t __fastcall coordinates(const void* record, void*) noexcept {
  const auto index = unit_index(record);
  event("coordinates:" + hex(static_cast<std::uint32_t>(index)));
  const auto packed = static_cast<std::uint16_t>(
      context().vector->packed_coordinates);
  std::memcpy(
      static_cast<std::uint8_t*>(const_cast<void*>(record)) + 6U,
      &packed, sizeof(packed));
  return reinterpret_cast<std::uintptr_t>(record) + 6U;
}

inline std::uint64_t __cdecl origin(std::uint16_t packed) noexcept {
  const auto& vector = *context().vector;
  event("origin:" + hex(packed, 4));
  return (static_cast<std::uint64_t>(vector.origin_high) << 32U) |
      vector.origin_low;
}

inline std::uint32_t __fastcall lookup(
    void*, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  event("lookup:" + hex(offset) + ':' + hex(first) + ':' + hex(count));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().item_pixels.data()));
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  event("capture:" + hex(static_cast<std::uint32_t>(x)) + ':' +
        hex(static_cast<std::uint32_t>(y)) + ':' + hex(width) + ':' +
        hex(static_cast<std::uint32_t>(height)));
  for (std::uint32_t index = 0; index < width * height; ++index) {
    pixels[index] = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(y) +
        index * 17U + 3U);
    if (index < context().captured.size()) {
      context().captured[index] = pixels[index];
    }
  }
}

inline void* __fastcall construct(void* resource, void*) noexcept {
  event("construct");
  return resource;
}

inline bool __fastcall open_resource(void*, void*, const char* path) noexcept {
  const bool valid = path != nullptr && std::strcmp(path, "ITEM.E5") == 0;
  event(std::string("open:") + (valid ? "ITEM.E5" : "invalid"));
  return valid;
}

inline std::uint32_t __fastcall decode(
    void*, void*, std::int32_t index, void* output) noexcept {
  event("decode:" + hex(static_cast<std::uint32_t>(index)));
  auto* const pixels = static_cast<std::uint8_t*>(output);
  for (std::uint32_t byte = 0; byte < 0x900U; ++byte) {
    pixels[byte] = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(index) * 19U + byte * 29U + 7U);
  }
  return 0x900U;
}

inline std::uint32_t __fastcall close_resource(void*) noexcept {
  event("close");
  return 1U;
}

inline std::uint32_t __fastcall destroy_resource(void*, void*) noexcept {
  event("destroy");
  return 1U;
}

inline void __fastcall sound(
    void*, void*, std::int32_t value, std::int32_t restart) noexcept {
  event("sound:" + hex(static_cast<std::uint32_t>(value)) + ':' +
        hex(static_cast<std::uint32_t>(restart)));
}

inline void retain() noexcept { event("retain"); }
inline void wait() noexcept { event("wait"); }
inline void release() noexcept { event("release"); }

inline void __cdecl draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t state) noexcept {
  const auto bytes = static_cast<std::size_t>(width) *
      static_cast<std::size_t>(height);
  event("draw:" + hex(static_cast<std::uint32_t>(x)) + ':' +
        hex(static_cast<std::uint32_t>(y)) + ':' + hex(width) + ':' +
        hex(static_cast<std::uint32_t>(height)) + ':' + hex(state) + ':' +
        hex(fnv1a(pixels, bytes)));
}

inline void __fastcall deadline(void*, void*, std::uint32_t ticks) noexcept {
  event("deadline:" + hex(ticks));
}

inline std::uint32_t __cdecl record_entry(std::uint32_t index) noexcept {
  event("record:" + hex(index));
  return index;
}

inline std::uint32_t __cdecl title(
    std::uint32_t mode, const void* text,
    std::uint32_t record_value) noexcept {
  event("title:" + hex(mode) + ':' +
        hex(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))) +
        ':' + hex(record_value));
  return mode;
}

inline std::uint8_t __fastcall item_class(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->item_class);
  event("class:" + hex(value, 2));
  return value;
}

inline std::uint32_t __fastcall item_early(const void*, void*) noexcept {
  const auto value = context().vector->early_flag;
  event("early:" + hex(value));
  return value;
}

inline std::uint8_t __fastcall add(
    void*, void*, std::uint8_t item) noexcept {
  event("add:" + hex(item, 2));
  return item;
}

inline std::uint8_t __fastcall insert(
    void*, void*, std::uint8_t item, std::uint8_t amount,
    std::uint8_t flag) noexcept {
  event("insert:" + hex(item, 2) + ':' + hex(amount, 2) + ':' +
        hex(flag, 2));
  return 0U;
}

inline void __fastcall refresh(void* record, void*) noexcept {
  event("refresh:" + hex(static_cast<std::uint32_t>(unit_index(record))));
}

inline caocao::native::ItemUseCommitDependencies dependencies() {
  return {
      &unit_identity,
      &unit_configuration,
      &unit_available,
      &second_field,
      &first_field,
      &action_event,
      &action_index,
      &coordinates,
      &origin,
      &lookup,
      &capture,
      &construct,
      &open_resource,
      &decode,
      &close_resource,
      &destroy_resource,
      &sound,
      &retain,
      &draw,
      &deadline,
      &wait,
      &release,
      &record_entry,
      &title,
      &item_class,
      &item_early,
      &add,
      &insert,
      &refresh,
      "ITEM.E5",
  };
}

inline std::string run(const Vector& vector) {
  prepare(vector);
  auto& state = context();
  caocao::native::item_use_commit_dependencies() = dependencies();
  caocao::native::commit_item_use(
      state.receiver.data(), nullptr, vector.item_index,
      static_cast<std::uint8_t>(vector.amount),
      static_cast<std::int32_t>(vector.show_item), vector.target,
      static_cast<std::int32_t>(vector.secondary));
  caocao::native::reset_item_use_commit_dependencies();
  return "name=" + vector.name + " events=" + hex(fnv1a(
      reinterpret_cast<const std::uint8_t*>(state.events.data()),
      state.events.size())) + " captured=" + hex(fnv1a(
      state.captured.data(), state.captured.size())) + " item=" + hex(
      fnv1a(state.item_pixels.data(), state.item_pixels.size())) +
      " receiver=" + hex(fnv1a(
      state.receiver.data(), state.receiver.size()));
}

}  // namespace item_use_commit_test_support
