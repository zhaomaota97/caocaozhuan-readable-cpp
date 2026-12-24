#pragma once

#include <caocao/native/autodll_initializer_tables.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllInitializerTableVector {
  std::string name;
  std::uint32_t argument;
  std::array<std::uint32_t, 6> callback_ids;
  std::array<std::uint32_t, 6> results;
  std::string expected;
};

namespace autodll_initializer_tables_test_support {

inline std::vector<AutoDllInitializerTableVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open initializer vectors");
  std::vector<AutoDllInitializerTableVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    AutoDllInitializerTableVector vector;
    vector.name = fields[0];
    vector.argument = static_cast<std::uint32_t>(
        std::stoul(fields[1], nullptr, 16));
    for (std::size_t index = 0; index < 6; ++index) {
      vector.callback_ids[index] = static_cast<std::uint32_t>(
          std::stoul(fields[index + 2], nullptr, 16));
      vector.results[index] = static_cast<std::uint32_t>(
          std::stoul(fields[index + 8], nullptr, 16));
    }
    vector.expected = fields[14];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

namespace detail {

inline std::array<std::uint32_t, 6> callback_results{};
inline std::string events;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t __cdecl argument_callback(std::uint32_t argument) {
  events += "pre-1-arg-" + hex32(argument) + ';';
  return callback_results[0];
}

template <std::size_t Slot>
std::uint32_t __cdecl first_callback() {
  events += "first-" + std::to_string(Slot + 1) + '-' +
            hex32(callback_results[Slot]);
  events += ';';
  return callback_results[Slot];
}

template <std::size_t Slot>
std::uint32_t __cdecl second_callback() {
  events += "second-" + std::to_string(Slot + 4) + '-' +
            hex32(callback_results[Slot + 3]);
  events += ';';
  return callback_results[Slot + 3];
}

inline std::array<caocao::native::AutoDllInitializer, 3> first_entries{
    &first_callback<0>, &first_callback<1>, &first_callback<2>};
inline std::array<caocao::native::AutoDllInitializer, 2> second_entries{
    &second_callback<0>, &second_callback<1>};

inline std::uint32_t __cdecl convert_exception_status(
    std::uint32_t token) noexcept {
  events += "status-" + hex32(token) + ';';
  return 0;
}

}  // namespace detail

inline std::string run(const AutoDllInitializerTableVector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  detail::callback_results = vector.results;
  reset_autodll_initializer_table_dependencies();
  auto& dependencies = autodll_initializer_table_dependencies();
  auto& state = *dependencies.state;
  state.argument_initializer = vector.callback_ids[0] == 0
      ? nullptr : &detail::argument_callback;
  for (std::size_t index = 0; index < 3; ++index) {
    state.first_initializers[index] = vector.callback_ids[index + 1] == 0
        ? nullptr : detail::first_entries[index];
  }
  for (std::size_t index = 0; index < 2; ++index) {
    state.second_initializers[index] = vector.callback_ids[index + 4] == 0
        ? nullptr : detail::second_entries[index];
  }
  dependencies.convert_exception_status = &detail::convert_exception_status;

  const auto result = run_autodll_initializer_tables(vector.argument);
  return vector.name + ' ' + detail::hex32(result) + " events=" +
      detail::events;
}

}  // namespace autodll_initializer_tables_test_support
