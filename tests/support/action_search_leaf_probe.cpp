#include <caocao/native/action_search.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t expected = 0;
  std::uint32_t global = 0;
  std::uint32_t selector = 0;
  std::uint32_t source_unit = 0;
  std::uint32_t candidate_unit = 0;
  std::uint32_t dimensions[2] = {};
  std::uint32_t occupant = 0;
  std::uint32_t configuration = 0;
  std::uint32_t value = 0;
  std::uint32_t identity = 0;
  std::uint32_t class_below = 0;
  std::uint32_t variant = 0;
  std::uint32_t action_class = 0;
  std::vector<std::uint8_t> candidates;
};

struct State {
  const Vector* vector = nullptr;
  std::vector<std::uint8_t> candidates;
  std::array<std::uint8_t, 2> position{};
  std::ostringstream events;
};

State* active = nullptr;

std::vector<std::string> split(const std::string& text, char separator) {
  std::vector<std::string> output;
  std::size_t start = 0;
  while (true) {
    const auto end = text.find(separator, start);
    output.push_back(text.substr(start, end - start));
    if (end == std::string::npos) return output;
    start = end + 1;
  }
}

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

std::vector<std::uint8_t> byte_sequence(const std::string& text) {
  std::vector<std::uint8_t> output;
  if (text.empty()) return output;
  for (const auto& value : split(text, ',')) {
    output.push_back(static_cast<std::uint8_t>(number(value)));
  }
  return output;
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto f = split(line, '\t');
    if (f.size() != 17U) continue;
    Vector v;
    v.name = f[0];
    v.function = f[1];
    v.expected = number(f[2]);
    v.global = number(f[3]);
    v.selector = number(f[4]);
    v.source_unit = number(f[5]);
    v.candidate_unit = number(f[6]);
    v.dimensions[0] = number(f[7]);
    v.dimensions[1] = number(f[8]);
    v.occupant = number(f[9]);
    v.configuration = number(f[10]);
    v.value = number(f[11]);
    v.identity = number(f[12]);
    v.class_below = number(f[13]);
    v.variant = number(f[14]);
    v.action_class = number(f[15]);
    v.candidates = byte_sequence(f[16]);
    vectors.push_back(std::move(v));
  }
  return vectors;
}

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

void event(const std::string& text) { active->events << text << '/'; }

std::uint32_t unit_index(const void* record) {
  return (static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record)) - kUnitRecordBase) /
      kUnitRecordStride;
}

std::uint8_t __cdecl hook_global() noexcept {
  event("global:" + hex8(active->vector->global));
  return static_cast<std::uint8_t>(active->vector->global);
}

void __cdecl hook_dimensions(std::uint8_t* output) noexcept {
  output[0] = static_cast<std::uint8_t>(active->vector->dimensions[0]);
  output[1] = static_cast<std::uint8_t>(active->vector->dimensions[1]);
}

const std::uint8_t* __fastcall hook_position(
    const void* record, void*) noexcept {
  const auto unit = unit_index(record);
  active->position[0] = static_cast<std::uint8_t>(unit + 5U);
  active->position[1] = static_cast<std::uint8_t>(unit + 6U);
  event("position:" + hex8(unit) + ':' + hex8(active->position[0]) + ':' +
        hex8(active->position[1]));
  return active->position.data();
}

std::uint8_t __fastcall hook_variant(
    const std::uint32_t* record, void*) noexcept {
  const auto unit = unit_index(record);
  event("variant:" + hex8(unit) + ':' + hex8(active->vector->variant));
  return static_cast<std::uint8_t>(active->vector->variant);
}

std::uint32_t __fastcall hook_action_class(
    const void* record, void*) noexcept {
  const auto unit = unit_index(record);
  event("action-class:" + hex8(unit) + ':' +
        hex8(active->vector->action_class));
  return active->vector->action_class;
}

std::uint32_t __fastcall hook_expand(
    const void* record, void*, const std::uint8_t* position,
    std::uint32_t marker, std::uint32_t first, std::uint32_t second) noexcept {
  event("expand:" + hex8(unit_index(record)) + ':' + hex8(position[0]) + ':' +
        hex8(position[1]) + ':' + hex8(marker) + ':' + hex8(first) + ':' +
        hex8(second));
  return 0;
}

const std::uint8_t* __cdecl hook_candidates() noexcept {
  return active->candidates.data();
}

std::uint8_t __cdecl hook_occupant(
    const std::uint8_t* position) noexcept {
  event("occupant:" + hex8(position[0]) + ':' + hex8(position[1]) + ':' +
        hex8(active->vector->occupant));
  return static_cast<std::uint8_t>(active->vector->occupant);
}

std::uint8_t __fastcall hook_configuration(
    const void* record, void*) noexcept {
  event("config:" + hex8(unit_index(record)) + ':' +
        hex8(active->vector->configuration));
  return static_cast<std::uint8_t>(active->vector->configuration);
}

std::uint32_t __fastcall hook_value(
    const void* record, void*) noexcept {
  event("value:" + hex8(unit_index(record)) + ':' +
        hex8(active->vector->value));
  return active->vector->value;
}

std::uint32_t __fastcall hook_identity(
    const void* record, void*) noexcept {
  event("identity:" + hex8(unit_index(record)) + ':' +
        hex8(active->vector->identity));
  return active->vector->identity;
}

std::uint8_t __fastcall hook_class(
    const void* record, void*) noexcept {
  event("class:" + hex8(unit_index(record)) + ':' +
        hex8(active->vector->class_below));
  return static_cast<std::uint8_t>(active->vector->class_below);
}

std::string run(const Vector& vector, bool& valid) {
  using namespace caocao::native;
  State state;
  state.vector = &vector;
  state.candidates = vector.candidates;
  state.candidates.push_back(0xFFU);
  active = &state;
  reset_action_search_dependencies();
  auto& hooks = action_search_dependencies();
  hooks.global_enabled = &hook_global;
  hooks.map_dimensions = &hook_dimensions;
  hooks.unit_position = &hook_position;
  hooks.unit_record_variant = &hook_variant;
  hooks.unit_action_class = &hook_action_class;
  hooks.expand_reachable_ranges = &hook_expand;
  hooks.candidate_list = &hook_candidates;
  hooks.occupant = &hook_occupant;
  hooks.unit_configuration = &hook_configuration;
  hooks.unit_value = &hook_value;
  hooks.unit_identity_45f670 = &hook_identity;
  hooks.unit_class_below_23 = &hook_class;

  const auto result = vector.function == "reach"
      ? candidate_list_contains_reachable_unit(
            static_cast<std::uint8_t>(vector.source_unit),
            static_cast<std::uint8_t>(vector.candidate_unit))
      : map_tile_matches_action_target(
            vector.selector, static_cast<std::uint8_t>(vector.source_unit),
            static_cast<std::uint8_t>(vector.candidate_unit));

  valid = result == vector.expected;
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex8(result)
         << " events=" << state.events.str();
  active = nullptr;
  reset_action_search_dependencies();
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = load(argv[1]);
  if (vectors.empty()) return 3;
  bool valid = true;
  for (const auto& vector : vectors) {
    bool vector_valid = false;
    std::cout << run(vector, vector_valid) << '\n';
    valid = valid && vector_valid;
  }
  return valid ? 0 : 1;
}


