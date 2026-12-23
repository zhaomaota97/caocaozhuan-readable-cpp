#pragma once

#include <caocao/native/action_range_cost_map.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_range_cost_map_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t target_x = 0U;
  std::uint32_t target_y = 0U;
  std::uint16_t range_x = 0U;
  std::uint16_t range_y = 0U;
  std::uint16_t start_x = 0U;
  std::uint16_t start_y = 0U;
  std::uint32_t direct_target = 0U;
  std::uint32_t occupancy_context = 0U;
  std::uint16_t width = 0U;
  std::string neighbor_steps;
  std::string occupancy_results;
};

struct NeighborSpec {
  std::uint32_t result = 0U;
  std::uint16_t delta_x = 0U;
  std::uint16_t delta_y = 0U;
};

inline const Vector* active_vector = nullptr;
inline std::string trace;
inline std::array<std::uint16_t, 30000> grid{};
inline volatile std::uint16_t start_x_word = 0U;
inline volatile std::uint16_t start_y_word = 0U;
inline std::vector<NeighborSpec> neighbors;
inline std::vector<std::uint32_t> occupancies;
inline std::size_t neighbor_call = 0U;
inline std::size_t occupancy_call = 0U;

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex4(std::uint16_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(4) << std::hex
         << value;
  return output.str();
}

inline void append(const std::string& value) {
  if (!trace.empty()) trace.push_back(',');
  trace += value;
}

inline std::vector<std::string> split(const std::string& value,
                                      char delimiter) {
  std::vector<std::string> parts;
  if (value == "-") return parts;
  std::istringstream input(value);
  std::string part;
  while (std::getline(input, part, delimiter)) parts.push_back(part);
  return parts;
}

inline std::vector<NeighborSpec> parse_neighbors(const std::string& value) {
  std::vector<NeighborSpec> result;
  for (const auto& item : split(value, ';')) {
    const auto fields = split(item, ':');
    if (fields.size() != 3U) return {};
    result.push_back({
        parse_hex(fields[0]),
        static_cast<std::uint16_t>(parse_hex(fields[1])),
        static_cast<std::uint16_t>(parse_hex(fields[2])),
    });
  }
  return result;
}

inline std::vector<std::uint32_t> parse_occupancies(const std::string& value) {
  std::vector<std::uint32_t> result;
  for (const auto& item : split(value, ',')) result.push_back(parse_hex(item));
  return result;
}

inline std::uint16_t* __cdecl allocate_grid(std::uint32_t first,
                                             std::uint32_t second,
                                             std::uint32_t third) noexcept {
  grid.fill(0xa5a5U);
  append("a=" + hex8(first) + '/' + hex8(second) + '/' + hex8(third) +
         "/004AAB68/PTR");
  return grid.data();
}

inline void __cdecl fill_grid(std::uint16_t* target, std::uint32_t count,
                              std::uint16_t value) noexcept {
  (void)target;
  append("f=PTR/" + hex8(count) + '/' + hex4(value));
  for (std::uint32_t index = 0; index < count; ++index) {
    target[index] = value;
  }
}

inline std::uint32_t __cdecl grid_dimension(std::uint32_t selector) noexcept {
  append("w=" + hex8(selector) + '/' + hex4(active_vector->width));
  return active_vector->width;
}

inline std::uint32_t __cdecl neighbor_step(
    std::uint16_t* x, std::uint16_t* y, std::uint16_t range_x,
    std::uint16_t range_y, std::uint32_t direction) noexcept {
  const auto index = neighbor_call++;
  std::uint32_t result = 0U;
  if (index < neighbors.size()) {
    const auto& spec = neighbors[index];
    result = spec.result;
    if ((result & 0xffffU) == 1U) {
      *x = static_cast<std::uint16_t>(*x + spec.delta_x);
      *y = static_cast<std::uint16_t>(*y + spec.delta_y);
    }
  }
  append("n=" + hex4(*x) + '/' + hex4(*y) + '/' + hex4(range_x) + '/' +
         hex4(range_y) + '/' + hex8(direction) + '/' + hex8(result));
  return result;
}

inline std::uint32_t __cdecl probe_occupancy(
    std::uint16_t x, std::uint16_t y, std::uint16_t range_x,
    std::uint16_t range_y, std::uint32_t context) noexcept {
  const auto index = occupancy_call++;
  const auto result = index < occupancies.size() ? occupancies[index] : 1U;
  append("o=" + hex4(x) + '/' + hex4(y) + '/' + hex4(range_x) + '/' +
         hex4(range_y) + '/' + hex8(context) + '/' + hex8(result));
  return result;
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
        fields[0],
        parse_hex(fields[1]),
        parse_hex(fields[2]),
        static_cast<std::uint16_t>(parse_hex(fields[3])),
        static_cast<std::uint16_t>(parse_hex(fields[4])),
        static_cast<std::uint16_t>(parse_hex(fields[5])),
        static_cast<std::uint16_t>(parse_hex(fields[6])),
        parse_hex(fields[7]),
        parse_hex(fields[8]),
        static_cast<std::uint16_t>(parse_hex(fields[9])),
        fields[10],
        fields[11],
    });
  }
  return vectors;
}

inline std::uint32_t memory_digest() {
  std::uint32_t digest = 2166136261U;
  for (const auto word : grid) {
    digest = (digest ^ (word & 0xffU)) * 16777619U;
    digest = (digest ^ (word >> 8U)) * 16777619U;
  }
  return digest;
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  trace.clear();
  neighbors = parse_neighbors(vector.neighbor_steps);
  occupancies = parse_occupancies(vector.occupancy_results);
  neighbor_call = 0U;
  occupancy_call = 0U;
  start_x_word = 0xaaaaU;
  start_y_word = 0xbbbbU;

  reset_action_range_cost_map_dependencies();
  auto& hooks = action_range_cost_map_dependencies();
  hooks.allocate_grid = &allocate_grid;
  hooks.fill_grid = &fill_grid;
  hooks.grid_dimension = &grid_dimension;
  hooks.neighbor_step = &neighbor_step;
  hooks.probe_occupancy = &probe_occupancy;
  hooks.start_x = &start_x_word;
  hooks.start_y = &start_y_word;

  const auto result = build_action_range_cost_map(
      vector.target_x, vector.target_y, vector.range_x, vector.range_y,
      vector.start_x, vector.start_y, vector.direct_target,
      vector.occupancy_context);
  reset_action_range_cost_map_dependencies();
  const auto observed_trace = trace;
  active_vector = nullptr;

  std::ostringstream output;
  output << vector.name << " result=" << hex8(result)
         << " start=" << hex4(start_x_word) + '/' + hex4(start_y_word)
         << " digest=" << hex8(memory_digest())
         << " trace=" << observed_trace;
  return output.str();
}

}  // namespace action_range_cost_map_test_support
