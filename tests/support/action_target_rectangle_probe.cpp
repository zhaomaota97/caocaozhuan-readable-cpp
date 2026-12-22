#include <caocao/native/action_search.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::uint32_t kUnitBase = 0x004B2C50U;
constexpr std::uint32_t kUnitStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t global = 0;
  std::uint32_t selector = 0;
  std::vector<std::uint32_t> coordinates;
  std::vector<std::uint32_t> occupants;
  std::vector<std::uint32_t> configurations;
  std::vector<std::uint32_t> values;
  std::vector<std::uint32_t> identities;
  std::vector<std::uint32_t> classes;
};

struct State {
  const Vector* vector = nullptr;
  std::size_t occupant_calls = 0;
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

std::vector<std::uint32_t> sequence(const std::string& text) {
  std::vector<std::uint32_t> output;
  if (text.empty()) return output;
  for (const auto& value : split(text, ',')) output.push_back(number(value));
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
    if (f.size() != 13U) continue;
    Vector v;
    v.name = f[0];
    v.expected = number(f[1]);
    v.global = number(f[2]);
    v.selector = number(f[3]);
    v.coordinates = {number(f[4]), number(f[5]), number(f[6]), number(f[7])};
    v.occupants = sequence(f[8]);
    v.configurations = sequence(f[9]);
    v.values = sequence(f[10]);
    v.identities = sequence(f[11]);
    v.classes = sequence(f[12]);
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
std::size_t index(const void* record) {
  return (static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record)) - kUnitBase) / kUnitStride;
}

std::uint8_t __cdecl hook_global() noexcept {
  event("global:" + hex8(active->vector->global));
  return static_cast<std::uint8_t>(active->vector->global);
}

std::uint8_t __cdecl hook_occupant(
    const std::uint8_t* position) noexcept {
  const auto call = active->occupant_calls++;
  const auto result = call < active->vector->occupants.size()
      ? active->vector->occupants[call] : 0xFFU;
  event("occupant:" + hex8(position[0]) + ':' + hex8(position[1]) + ':' +
        hex8(result));
  return static_cast<std::uint8_t>(result);
}

std::uint8_t __fastcall hook_configuration(
    const void* record, void*) noexcept {
  const auto unit = index(record);
  const auto result = unit < active->vector->configurations.size()
      ? active->vector->configurations[unit] : 0U;
  event("config:" + hex8(static_cast<std::uint32_t>(unit)) + ':' +
        hex8(result));
  return static_cast<std::uint8_t>(result);
}

std::uint32_t __fastcall hook_value(
    const void* record, void*) noexcept {
  const auto unit = index(record);
  const auto result = unit < active->vector->values.size()
      ? active->vector->values[unit] : 0U;
  event("value:" + hex8(static_cast<std::uint32_t>(unit)) + ':' +
        hex8(result));
  return result;
}

std::uint32_t __fastcall hook_identity(
    const void* record, void*) noexcept {
  const auto unit = index(record);
  const auto result = unit < active->vector->identities.size()
      ? active->vector->identities[unit] : 0U;
  event("identity:" + hex8(static_cast<std::uint32_t>(unit)) + ':' +
        hex8(result));
  return result;
}

std::uint8_t __fastcall hook_class(
    const void* record, void*) noexcept {
  const auto unit = index(record);
  const auto result = unit < active->vector->classes.size()
      ? active->vector->classes[unit] : 0U;
  event("class:" + hex8(static_cast<std::uint32_t>(unit)) + ':' +
        hex8(result));
  return static_cast<std::uint8_t>(result);
}

std::string run(const Vector& vector, bool& valid) {
  using namespace caocao::native;
  State state;
  state.vector = &vector;
  active = &state;
  reset_action_search_dependencies();
  auto& hooks = action_search_dependencies();
  hooks.global_enabled = &hook_global;
  hooks.unit_configuration = &hook_configuration;
  hooks.unit_value = &hook_value;
  hooks.unit_identity_45f670 = &hook_identity;
  hooks.unit_class_below_23 = &hook_class;
  hooks.occupant = &hook_occupant;
  const auto result = action_target_rectangle_matches_45b4a5(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B5DF0U)),
      nullptr, vector.selector,
      static_cast<std::uint8_t>(vector.coordinates[0]),
      static_cast<std::uint8_t>(vector.coordinates[1]),
      static_cast<std::uint8_t>(vector.coordinates[2]),
      static_cast<std::uint8_t>(vector.coordinates[3]));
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
