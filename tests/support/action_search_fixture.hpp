#pragma once

#include <caocao/native/action_search.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_search_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t global = 0;
  std::uint32_t first_action = 0;
  std::uint32_t second_action = 0;
  std::uint32_t direct = 0;
  std::uint32_t first_unit = 0;
  std::uint32_t second_unit = 0;
  std::uint32_t first_configuration = 0;
  std::uint32_t second_configuration = 0;
  std::uint32_t first_value = 0;
  std::uint32_t second_value = 0;
  std::uint32_t origin[2] = {};
  std::uint32_t neighbor[8][2] = {};
  std::uint32_t occupant[8] = {};
  std::uint32_t reachable[4] = {};
  std::uint32_t target[8] = {};
};

struct State {
  const Vector* vector = nullptr;
  std::uint32_t find_calls = 0;
  std::uint32_t occupant_calls = 0;
  std::uint32_t reachable_calls = 0;
  std::uint32_t target_calls = 0;
  std::array<std::uint8_t, 2> origin{};
  std::array<std::array<std::uint8_t, 2>, 8> neighbors{};
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    result.push_back(text.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-search vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto f = split(line, '\t');
    if (f.size() != 50U) {
      throw std::runtime_error("malformed action-search row: " + line);
    }
    Vector v;
    v.name = f[0];
    v.expected = parse_number(f[1]);
    v.global = parse_number(f[2]);
    v.first_action = parse_number(f[3]);
    v.second_action = parse_number(f[4]);
    v.direct = parse_number(f[5]);
    v.first_unit = parse_number(f[6]);
    v.second_unit = parse_number(f[7]);
    v.first_configuration = parse_number(f[8]);
    v.second_configuration = parse_number(f[9]);
    v.first_value = parse_number(f[10]);
    v.second_value = parse_number(f[11]);
    v.origin[0] = parse_number(f[12]);
    v.origin[1] = parse_number(f[13]);
    for (std::size_t i = 0; i < 8U; ++i) {
      v.neighbor[i][0] = parse_number(f[14U + i * 2U]);
      v.neighbor[i][1] = parse_number(f[15U + i * 2U]);
      v.occupant[i] = parse_number(f[30U + i]);
      v.target[i] = parse_number(f[42U + i]);
    }
    for (std::size_t i = 0; i < 4U; ++i) {
      v.reachable[i] = parse_number(f[38U + i]);
    }
    vectors.push_back(std::move(v));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline const void* unit_record(std::uint32_t unit) {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + (unit & 0xFFU) * kUnitRecordStride));
}

inline std::string side(const void* record) {
  if (record == unit_record(active->vector->first_unit)) return "first";
  if (record == unit_record(active->vector->second_unit)) return "second";
  return "other";
}

inline std::uint8_t __cdecl hook_global() noexcept {
  event("global:" + hex8(active->vector->global));
  return static_cast<std::uint8_t>(active->vector->global);
}

inline std::uint8_t __cdecl hook_find(std::uint32_t action) noexcept {
  const auto result = active->find_calls++ == 0U
      ? active->vector->first_unit : active->vector->second_unit;
  event("find:" + hex8(action) + ':' + hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::uint8_t __fastcall hook_configuration(
    const void* record, void*) noexcept {
  const auto which = side(record);
  const auto result = which == "first"
      ? active->vector->first_configuration
      : active->vector->second_configuration;
  event("config:" + which + ':' + hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::uint32_t __fastcall hook_value(
    const void* record, void*) noexcept {
  const auto which = side(record);
  const auto result = which == "first"
      ? active->vector->first_value : active->vector->second_value;
  event("value:" + which + ':' + hex8(result));
  return result;
}

inline const std::uint8_t* __fastcall hook_position(
    const void* record, void*) noexcept {
  event("position:" + side(record) + ':' + hex8(active->origin[0]) + ':' +
        hex8(active->origin[1]));
  return active->origin.data();
}

inline const std::uint8_t* __cdecl hook_neighbor(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  event("neighbor:" + hex8(direction) + ':' + hex8(position[0]) + ':' +
        hex8(position[1]) + ':' + hex8(active->neighbors[direction][0]) +
        ':' + hex8(active->neighbors[direction][1]));
  return active->neighbors[direction].data();
}

inline std::uint8_t __cdecl hook_occupant(
    const std::uint8_t* position) noexcept {
  const auto result = active->occupant_calls < 8U
      ? active->vector->occupant[active->occupant_calls] : 0xFFU;
  ++active->occupant_calls;
  event("occupant:" + hex8(position[0]) + ':' + hex8(position[1]) + ':' +
        hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::uint8_t __cdecl hook_reachable(
    std::uint8_t source, std::uint8_t target) noexcept {
  const auto result = active->reachable_calls < 4U
      ? active->vector->reachable[active->reachable_calls] : 0U;
  ++active->reachable_calls;
  event("reachable:" + hex8(source) + ':' + hex8(target) + ':' + hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::uint8_t __cdecl hook_target(
    std::uint32_t selector, std::uint8_t x, std::uint8_t y) noexcept {
  const auto result = active->target_calls < 8U
      ? active->vector->target[active->target_calls] : 0U;
  ++active->target_calls;
  event("target:" + hex8(selector) + ':' + hex8(x) + ':' + hex8(y) + ':' +
        hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::uint32_t __fastcall unused_expand(
    const void*, void*, const std::uint8_t*, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

inline const std::uint8_t* __cdecl unused_list() noexcept {
  static constexpr std::uint8_t list[] = {0xFFU};
  return list;
}

inline void install_dependencies() {
  caocao::native::reset_action_search_dependencies();
  auto& hooks = caocao::native::action_search_dependencies();
  hooks.global_enabled = &hook_global;
  hooks.find_unit_by_action = &hook_find;
  hooks.unit_configuration = &hook_configuration;
  hooks.unit_value = &hook_value;
  hooks.unit_position = &hook_position;
  hooks.neighbor = &hook_neighbor;
  hooks.occupant = &hook_occupant;
  hooks.expand_reachable_ranges = &unused_expand;
  hooks.candidate_list = &unused_list;
  hooks.reachable = &hook_reachable;
  hooks.target_match = &hook_target;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.origin[0] = static_cast<std::uint8_t>(vector.origin[0]);
  state.origin[1] = static_cast<std::uint8_t>(vector.origin[1]);
  for (std::size_t direction = 0; direction < 8U; ++direction) {
    state.neighbors[direction][0] =
        static_cast<std::uint8_t>(vector.neighbor[direction][0]);
    state.neighbors[direction][1] =
        static_cast<std::uint8_t>(vector.neighbor[direction][1]);
  }
  detail::active = &state;
  detail::install_dependencies();
  const auto result = find_action_target_relation(
      vector.first_action, vector.second_action,
      static_cast<std::int32_t>(vector.direct));
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_search_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_search_test_support
