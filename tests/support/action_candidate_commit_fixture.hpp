#pragma once

#include <caocao/native/action_candidate_commit.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_candidate_commit_test_support {

struct Vector {
  std::string name;
  std::uint32_t identity = 0U;
  std::uint32_t x = 0U;
  std::uint32_t y = 0U;
  std::uint32_t kind = 0U;
  std::uint32_t resolved = 1U;
  std::uint32_t configuration_type = 3U;
  std::uint32_t match_index = 0U;
  std::uint32_t nested_flags = 0U;
  std::uint32_t extended = 0U;
  std::uint32_t origin_low = 0U;
  std::uint32_t origin_high = 0U;
  std::uint32_t relative = 0U;
  std::uint32_t unit_class = 0U;
  std::uint32_t action_value = 0U;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x24> record{};
  std::array<std::uint8_t, 0x10> nested{};
  std::array<std::uint8_t, 0x900> image{};
  std::array<std::uint8_t, 0x900> sprite{};
  std::uint32_t toggled = 0xFFFFFFFFU;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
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
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string values[14];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.identity = parse_hex(values[0]);
    vector.x = parse_hex(values[1]);
    vector.y = parse_hex(values[2]);
    vector.kind = parse_hex(values[3]);
    vector.resolved = parse_hex(values[4]);
    vector.configuration_type = parse_hex(values[5]);
    vector.match_index = parse_hex(values[6]);
    vector.nested_flags = parse_hex(values[7]);
    vector.extended = parse_hex(values[8]);
    vector.origin_low = parse_hex(values[9]);
    vector.origin_high = parse_hex(values[10]);
    vector.relative = parse_hex(values[11]);
    vector.unit_class = parse_hex(values[12]);
    vector.action_value = parse_hex(values[13]);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t fnv1a(
    const std::uint8_t* bytes, std::size_t count) noexcept {
  std::uint32_t hash = 0x811C9DC5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::string label(const void* pointer) noexcept {
  auto& state = context();
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  if (value == reinterpret_cast<std::uintptr_t>(state.record.data()))
    return "record";
  if (value == reinterpret_cast<std::uintptr_t>(state.nested.data()))
    return "nested";
  if (value == reinterpret_cast<std::uintptr_t>(state.image.data()))
    return "image";
  if (value == reinterpret_cast<std::uintptr_t>(state.sprite.data()))
    return "sprite";
  return hex32(static_cast<std::uint32_t>(value));
}

inline std::string range_label(
    const void* pointer, const void* base, std::size_t bytes) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto start = reinterpret_cast<std::uintptr_t>(base);
  if (address < start || address - start >= bytes) return "outside";
  return hex32(static_cast<std::uint32_t>(address - start));
}

inline void prepare(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  state.toggled = 0xFFFFFFFFU;
  for (std::size_t index = 0; index < state.record.size(); ++index) {
    state.record[index] = static_cast<std::uint8_t>(0x40U + index);
  }
  state.record[4] = static_cast<std::uint8_t>(vector.unit_class);
  state.record[6] = static_cast<std::uint8_t>(vector.x);
  state.record[7] = static_cast<std::uint8_t>(vector.y);
  for (std::size_t index = 0; index < state.nested.size(); ++index) {
    state.nested[index] = static_cast<std::uint8_t>(0x80U + index);
  }
  const auto flags = vector.nested_flags;
  std::memcpy(state.nested.data() + 8U, &flags, sizeof(flags));
  for (std::size_t index = 0; index < state.image.size(); ++index) {
    state.image[index] = static_cast<std::uint8_t>((index * 13U + 7U) & 0xFFU);
    state.sprite[index] = static_cast<std::uint8_t>((index * 29U + 11U) & 0xFFU);
  }
}

inline const void* __cdecl resolve_identity(std::uint32_t identity) noexcept {
  const auto resolved = context().vector->resolved != 0U;
  trace("resolve:" + hex32(identity) + ':' +
        (resolved ? "record" : "missing"));
  return resolved ? static_cast<const void*>(context().record.data())
                  : reinterpret_cast<const void*>(
                        static_cast<std::uintptr_t>(0xFFFFFFFFU));
}

inline std::uint8_t __fastcall configuration_type(
    const void* record, void*) noexcept {
  trace("type:" + label(record) + ':' +
        hex32(context().vector->configuration_type));
  return static_cast<std::uint8_t>(context().vector->configuration_type);
}

inline void* __fastcall lookup_nested(
    void* base, void*, std::uint32_t index) noexcept {
  auto& state = context();
  const auto identity = index == state.vector->match_index
      ? state.vector->identity
      : state.vector->identity ^ 0x80000000U;
  std::memcpy(state.nested.data(), &identity, sizeof(identity));
  trace("nested:" + hex32(reinterpret_cast<std::uintptr_t>(base)) + ':' +
        hex32(index) + ':' + label(state.nested.data()));
  return state.nested.data();
}

inline std::uint32_t __cdecl kind_flag(std::uint32_t kind) noexcept {
  trace("kind:" + hex32(kind));
  return caocao::native::kind_flag(kind);
}

inline std::uint32_t __cdecl extended(
    const void* record) noexcept {
  const auto value = context().vector->extended;
  trace("extended:" + label(record) + ':' + hex32(value));
  return value;
}

inline void __fastcall initialize_action(
    void* record, void*, std::uint32_t identity, std::uint32_t flags,
    std::uint32_t x, std::uint32_t y) noexcept {
  trace("initialize:" + label(record) + ':' + hex32(identity) + ':' +
        hex32(flags) + ':' + hex32(x) + ':' + hex32(y));
}

inline void __fastcall play_sound(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  trace("sound:" + hex32(reinterpret_cast<std::uintptr_t>(state)) + ':' +
        hex32(static_cast<std::uint32_t>(sound)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline void __fastcall set_origin(
    void* state, void*, std::uint8_t x, std::uint8_t y) noexcept {
  trace("origin:" + hex32(reinterpret_cast<std::uintptr_t>(state)) + ':' +
        hex32(x) + ':' + hex32(y));
}

inline void __fastcall refresh(
    void* record, void*) noexcept {
  trace("refresh:" + label(record));
}

inline std::uint64_t __cdecl tile_origin(
    std::uint16_t coordinates) noexcept {
  const auto& vector = *context().vector;
  trace("tile-origin:" + hex32(coordinates) + ':' +
        hex32(vector.origin_low) + ':' + hex32(vector.origin_high));
  return static_cast<std::uint64_t>(vector.origin_low) |
      (static_cast<std::uint64_t>(vector.origin_high) << 32U);
}

inline std::uint16_t* __cdecl relative_tile(
    std::uint16_t* output, std::uint32_t coordinates) noexcept {
  *output = static_cast<std::uint16_t>(context().vector->relative);
  trace("relative:" + hex32(coordinates) + ':' + hex32(*output));
  return output;
}

inline std::uint8_t __fastcall record_class(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->unit_class);
  trace("class:" + label(record) + ':' + hex32(value));
  return value;
}

inline std::uintptr_t __cdecl select_sprite(
    std::uint32_t unit_index) noexcept {
  trace("sprite:" + hex32(unit_index));
  return reinterpret_cast<std::uintptr_t>(context().sprite.data());
}

inline std::uintptr_t __fastcall image_container(
    void* container, void*) noexcept {
  trace("initial:" + hex32(reinterpret_cast<std::uintptr_t>(container)));
  return reinterpret_cast<std::uintptr_t>(context().image.data());
}

inline void __cdecl fill_image(
    std::uint8_t* destination, std::uint32_t count,
    std::uint32_t value) noexcept {
  trace("fill:" + range_label(destination, context().image.data(),
                              context().image.size()) +
        ':' + hex32(count) + ':' + hex32(value));
  std::memset(destination, static_cast<int>(value & 0xFFU), count);
}

inline std::uintptr_t __fastcall image_slice(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  auto& state = context();
  trace("slice:" + hex32(reinterpret_cast<std::uintptr_t>(container)) + ':' +
        hex32(offset) + ':' + hex32(first) + ':' + hex32(count));
  return reinterpret_cast<std::uintptr_t>(state.image.data() + offset);
}

inline void __cdecl copy_image(
    const void* source, void* destination, std::uint32_t count) noexcept {
  auto& state = context();
  trace("copy:" + range_label(source, state.sprite.data(), state.sprite.size()) +
        ':' + range_label(destination, state.image.data(), state.image.size()) +
        ':' + hex32(count));
  std::memcpy(destination, source, count);
}

inline void __cdecl retain_frame() noexcept { trace("retain"); }
inline void __cdecl release_frame() noexcept { trace("release"); }

inline void __cdecl draw_tile(std::int32_t x, std::int32_t y) noexcept {
  trace("draw:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)));
}

inline void __cdecl render_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  auto& state = context();
  trace("render:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(unit_index) + ':' +
        range_label(pixels, state.image.data(), state.image.size()));
}

inline void __fastcall set_deadline(
    void* state, void*, std::uint32_t amount) noexcept {
  trace("deadline:" + hex32(reinterpret_cast<std::uintptr_t>(state)) + ':' +
        hex32(amount));
}

inline void __cdecl wait() noexcept { trace("wait"); }

inline void __fastcall initialize_map(void* state, void*) noexcept {
  trace("map:" + hex32(reinterpret_cast<std::uintptr_t>(state)));
}

inline std::uint32_t __fastcall action_value(
    const void* record, void*) noexcept {
  const auto value = context().vector->action_value;
  trace("value:" + label(record) + ':' + hex32(value));
  return value;
}

inline void __cdecl toggle_action(std::uint32_t action) noexcept {
  context().toggled = action;
  trace("toggle:" + hex32(action));
}

inline caocao::native::ActionCandidateCommitDependencies dependencies() {
  return {
      &resolve_identity,
      &configuration_type,
      &lookup_nested,
      &kind_flag,
      &extended,
      &initialize_action,
      &play_sound,
      &set_origin,
      &refresh,
      &tile_origin,
      &relative_tile,
      &record_class,
      &select_sprite,
      &image_container,
      &fill_image,
      &image_slice,
      &copy_image,
      &retain_frame,
      &draw_tile,
      &render_image,
      &release_frame,
      &set_deadline,
      &wait,
      &initialize_map,
      &action_value,
      &toggle_action,
  };
}

inline std::string run(const Vector& vector) {
  prepare(vector);
  auto& state = context();
  caocao::native::action_candidate_commit_dependencies() = dependencies();
  const auto result = caocao::native::commit_action_candidate(
      vector.identity, static_cast<std::uint8_t>(vector.x),
      static_cast<std::uint8_t>(vector.y),
      static_cast<std::uint8_t>(vector.kind));
  caocao::native::reset_action_candidate_commit_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + hex32(fnv1a(
          reinterpret_cast<const std::uint8_t*>(state.events.data()),
          state.events.size())) +
      " record=" + hex32(fnv1a(state.record.data(), state.record.size())) +
      " nested=" + hex32(fnv1a(state.nested.data(), state.nested.size())) +
      " image=" + hex32(fnv1a(state.image.data(), state.image.size())) +
      " toggled=" + hex32(state.toggled);
}

}  // namespace action_candidate_commit_test_support
