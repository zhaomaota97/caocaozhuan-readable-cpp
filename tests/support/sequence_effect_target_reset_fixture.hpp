#pragma once

#include <caocao/native/sequence_effect_command.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sequence_effect_target_reset_test_support {

struct Vector {
  std::string name;
  std::uint8_t icon{0U};
  std::uint8_t selector{0U};
  std::uint8_t orient{0U};
  bool open_succeeds{false};
};

struct Context {
  const Vector* vector{nullptr};
  void* state{nullptr};
  void* record{nullptr};
  const void* container{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string icon;
    std::string selector;
    std::string orient;
    std::string open;
    row >> vector.name >> icon >> selector >> orient >> open;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.icon = static_cast<std::uint8_t>(parse_u32(icon));
    vector.selector = static_cast<std::uint8_t>(parse_u32(selector));
    vector.orient = static_cast<std::uint8_t>(parse_u32(orient));
    vector.open_succeeds = parse_u32(open) != 0U;
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("empty vector file");
  return vectors;
}

inline std::string block_id(std::uintptr_t pointer) {
  constexpr std::uintptr_t kAllocated = 0x20000000U;
  constexpr std::uintptr_t kSource = 0x21000000U;
  constexpr std::uintptr_t kReversed = 0x22000000U;
  constexpr std::uintptr_t kDecoded = 0x23000000U;
  if (pointer == reinterpret_cast<std::uintptr_t>(context().state)) return "state";
  if (pointer == reinterpret_cast<std::uintptr_t>(context().container)) return "container";
  if (pointer >= kDecoded && pointer < kDecoded + 0x100U)
    return "decoded";
  if (pointer >= kAllocated && pointer < kAllocated + 0x10000U)
    return "allocated+" + hex32(static_cast<std::uint32_t>(pointer - kAllocated));
  if (pointer >= kSource && pointer < kSource + 0x4000U)
    return "source+" + hex32(static_cast<std::uint32_t>(pointer - kSource));
  if (pointer >= kReversed && pointer < kReversed + 0x1000U)
    return "reversed+" + hex32(static_cast<std::uint32_t>(pointer - kReversed));
  return "other";
}

inline void* __fastcall initialize_state(void* state, void*) noexcept {
  context().state = state;
  context().trace += "init=" + block_id(reinterpret_cast<std::uintptr_t>(state)) + ';';
  return state;
}

inline std::uint8_t __fastcall action_icon(
    const std::uint32_t* record, void*, std::uint32_t selector) noexcept {
  context().trace += "icon=";
  context().trace += record == context().record ? "record" : "other";
  context().trace += ':' + hex32(selector) + ';';
  return context().vector->icon;
}

inline bool __fastcall open_resource(
    void* resource, void*, const char* path) noexcept {
  context().trace += "open=" + block_id(reinterpret_cast<std::uintptr_t>(resource)) + ':' + path + ';';
  return context().vector->open_succeeds;
}

inline std::uint32_t __fastcall container(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  context().trace += "container=";
  context().trace += object == context().container ? "container" : "other";
  context().trace += ':' + hex32(offset) + ':' + hex32(first_index) + ':' + hex32(count) + ';';
  switch (offset) {
    case 0x37800U: return 0x23000000U;
    case 0U: return 0x20000000U;
    case 0x3F800U: return 0x21000000U;
    case 0x43800U: return 0x22000000U;
    default: return 0x24000000U;
  }
}

inline std::uint32_t __cdecl decode_resource(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  context().trace += "decode=" + block_id(reinterpret_cast<std::uintptr_t>(resource)) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      block_id(reinterpret_cast<std::uintptr_t>(output)) + ';';
  return 1U;
}

inline std::uint32_t __fastcall close_resource(std::uint32_t* resource) noexcept {
  context().trace += "close=" + block_id(reinterpret_cast<std::uintptr_t>(resource)) + ';';
  return 1U;
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept {
  context().trace += "reverse=" + hex32(width) + ':' + hex32(static_cast<std::uint32_t>(rows)) +
      ':' + block_id(source) + ':' + block_id(destination) + ';';
}

inline void __cdecl magnify(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  context().trace += "magnify=" + block_id(reinterpret_cast<std::uintptr_t>(pixels)) + ':' +
      block_id(reinterpret_cast<std::uintptr_t>(output)) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
}

inline std::uint32_t __fastcall release_state(std::uint32_t* state) noexcept {
  context().trace += "release=" + block_id(reinterpret_cast<std::uintptr_t>(state)) + ';';
  return 1U;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 0x400> state{};
  std::array<std::uint8_t, 0x20> record{};
  std::array<std::uint8_t, 0x20> target{};
  std::array<std::uint8_t, 1> container_object{};
  context().state = state.data();
  context().record = record.data();
  context().container = container_object.data();
  const auto record_address = reinterpret_cast<std::uintptr_t>(record.data());
  for (std::uint32_t index = 0U; index < 4U; ++index) {
    target[4U + index] = static_cast<std::uint8_t>(record_address >> (index * 8U));
  }
  target[0x0DU] = vector.selector;
  target[0x0EU] = vector.orient;
  caocao::native::sequence_effect_target_reset_dependencies() = {
      &initialize_state,
      &action_icon,
      &open_resource,
      &container,
      &decode_resource,
      &close_resource,
      &reverse_rows,
      &magnify,
      &release_state,
      container_object.data(),
      "UNIT_ATK.E5",
  };
  caocao::native::reset_sequence_effect_target(nullptr, nullptr, target.data());
  const auto trace = context().trace;
  caocao::native::reset_sequence_effect_target_reset_dependencies();
  return "name=" + vector.name + " trace=" + trace;
}

}  // namespace sequence_effect_target_reset_test_support
