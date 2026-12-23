#pragma once
#include <caocao/native/action_effect_sequence.hpp>
#include <array>
#include <cstdint>
#include <sstream>
#include <string>
#include <vector>
namespace action_effect_sequence_test_support {
struct Fixture {
  std::array<std::uint8_t, 0x1000> receiver{};
  std::string loads;
  std::string adds;
  std::string presents;
  std::uint32_t containers{};
  std::uint32_t destroys{};
  std::uint32_t fail_id{};
};
inline Fixture fixture;
inline std::uint32_t __cdecl container(void*) noexcept {
  ++fixture.containers;
  return 0x12340000U + fixture.containers;
}
inline std::uint32_t __cdecl load(void*, const char* path, std::uint8_t index,
                                  std::uint32_t output, std::uint32_t limit) noexcept {
  (void)output;
  (void)limit;
  if (!fixture.loads.empty()) fixture.loads += ',';
  fixture.loads += std::string(path) + ':' + std::to_string(index);
  return index;
}
inline std::uint8_t __cdecl add(void*, std::uint32_t unit_index) noexcept {
  if (!fixture.adds.empty()) fixture.adds += ',';
  fixture.adds += std::to_string(unit_index);
  return unit_index == fixture.fail_id ? 0U : 1U;
}
inline void __cdecl present(void*, void* receiver, std::uint32_t finalize) noexcept {
  (void)finalize;
  if (!fixture.presents.empty()) fixture.presents += ',';
  fixture.presents += std::to_string(static_cast<std::uint8_t*>(receiver)[0x254]);
}
inline void __cdecl destroy(void*) noexcept { ++fixture.destroys; }
inline std::string run() {
  fixture = {};
  fixture.receiver[0x0D] = 1;
  fixture.receiver[0x0E] = 2;
  fixture.receiver[0x0F] = 3;
  fixture.receiver[0x10] = 4;
  fixture.receiver[0x11] = 5;
  fixture.receiver[0x12] = 6;
  fixture.receiver[0x13] = 7;
  fixture.receiver[0x14] = 8;
  fixture.receiver[0x15] = 0xFF;
  const std::array<std::uint8_t, 8> effects{
      0x40, 0x71, 0x72, 0x74, 0x70, 0x6F, 0xAF, 0x80};
  for (std::uint32_t index = 0; index < 8; ++index) {
    fixture.receiver[0x255 + index] = effects[index];
  }
  caocao::native::action_effect_sequence_dependencies() = {
      &container, &load, &add, &present, &destroy};
  caocao::native::play_action_effect_sequence(fixture.receiver.data(), nullptr);
  caocao::native::reset_action_effect_sequence_dependencies();
  return "containers=" + std::to_string(fixture.containers) +
         " loads=" + fixture.loads + " adds=" + fixture.adds +
         " presents=" + fixture.presents +
         " destroys=" + std::to_string(fixture.destroys) +
         " final=" + std::to_string(fixture.receiver[0x254]);
}
inline std::string snapshot(const std::string& name,
                            const std::vector<std::uint8_t>& ids,
                            const std::vector<std::uint8_t>& effects,
                            std::uint8_t fail_id) {
  fixture = {};
  fixture.fail_id = fail_id & 0xff;
  for (std::size_t index = 0; index < ids.size() && index < 0x74; ++index) {
    fixture.receiver[0x0D + index] = ids[index];
  }
  fixture.receiver[0x0D + (ids.size() < 0x74 ? ids.size() : 0)] = 0xFF;
  for (std::size_t index = 0; index < effects.size() && index < 0x74; ++index) {
    fixture.receiver[0x255 + index] = effects[index];
  }
  caocao::native::action_effect_sequence_dependencies() = {
      &container, &load, &add, &present, &destroy};
  caocao::native::play_action_effect_sequence(fixture.receiver.data(), nullptr);
  caocao::native::reset_action_effect_sequence_dependencies();
  return "name=" + name +
         " containers=" + std::to_string(fixture.containers) +
         " loads=" + fixture.loads + " adds=" + fixture.adds +
         " presents=" + fixture.presents +
         " destroys=" + std::to_string(fixture.destroys) +
         " final=" + std::to_string(fixture.receiver[0x254]);
}
}  // namespace action_effect_sequence_test_support
