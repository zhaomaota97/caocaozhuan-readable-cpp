#pragma once

#include <caocao/native/exception_filter.hpp>
#include <caocao/native/game_lookup_tables.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_filter_test_support {

struct Vector {
  std::string name;
  bool record_present = false;
  std::uint32_t exception_code = 0U;
  std::uint32_t record_primary = 0U;
  std::uint32_t record_secondary = 0U;
  std::string payload_mode;
  std::uint32_t active_initial = 0U;
  std::uint32_t floating_initial = 0U;
  std::uint32_t range_first = 0U;
  std::uint32_t range_count = 0U;
  std::int32_t unhandled_result = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_word(const std::string& text) {
  return text.empty()
      ? 0U
      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() < 11U) continue;
    const auto expected = fields.size() > 11U ? fields[11] : std::string{};
    vectors.push_back({
        fields[0], parse_word(fields[1]) != 0U, parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), fields[5],
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), static_cast<std::int32_t>(parse_word(fields[10])),
        expected});
  }
  return vectors;
}

inline void trace_handler_state(std::uint32_t signal) {
  auto& hooks = caocao::native::exception_filter_dependencies();
  context().trace += "handler:" + hex32(signal) + ":active=" +
      hex32(*hooks.active_exception_context) + ":fp=" +
      hex32(*hooks.floating_point_exception_code) + ';';
}

inline std::uint32_t __cdecl capture_one_handler(
    std::uint32_t signal) noexcept {
  trace_handler_state(signal);
  return 0U;
}

inline std::uint32_t __cdecl capture_context_handler(
    std::uint32_t signal, std::uint32_t passed_context) noexcept {
  context().trace += "handler:" + hex32(signal) + ':' +
      hex32(passed_context) + ":active=" +
      hex32(*caocao::native::exception_filter_dependencies().
                active_exception_context) + ":fp=" +
      hex32(*caocao::native::exception_filter_dependencies().
                floating_point_exception_code) + ';';
  return 0U;
}

inline std::int32_t __stdcall unhandled_filter(void* pointers) noexcept {
  context().trace += "unhandled:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(pointers))) + ';';
  return context().vector->unhandled_result;
}

inline std::uint32_t payload_from_mode(const std::string& mode,
                                      std::uint32_t record_secondary) {
  if (mode == "callback") {
    const auto handler = record_secondary == 8U
        ? reinterpret_cast<std::uintptr_t>(&capture_context_handler)
        : reinterpret_cast<std::uintptr_t>(&capture_one_handler);
    return static_cast<std::uint32_t>(handler);
  }
  if (mode == "sentinel-five") return 5U;
  if (mode == "sentinel-one") return 1U;
  return 0U;
}

inline std::string payload_state(std::uint32_t payload) {
  if (payload == 0U) return "zero";
  if (payload == static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&capture_one_handler))) {
    return "callback";
  }
  if (payload == static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&capture_context_handler))) {
    return "callback";
  }
  return hex32(payload);
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  for (std::uint32_t index = 0; index < 10U; ++index) {
    const auto base = 0x0048f348U + index * 12U;
    set_differential_registered_lookup_value(base, 0U);
    set_differential_registered_lookup_value(base + 4U, 0U);
    set_differential_registered_lookup_value(base + 8U, 0U);
  }
  if (vector.record_present) {
    set_differential_registered_lookup_value(
        0x0048f348U, vector.record_primary);
    set_differential_registered_lookup_value(
        0x0048f34cU, vector.record_secondary);
    set_differential_registered_lookup_value(
        0x0048f350U, 0x11111111U);
    set_differential_registered_lookup_value(
        0x0048f35cU, 0x22222222U);
    set_differential_registered_lookup_value(
        0x0048f368U, 0x33333333U);
    set_differential_registered_lookup_value(
        0x0048f350U,
        payload_from_mode(vector.payload_mode, vector.record_secondary));
  }
  set_differential_registered_lookup_value(0x0048f3c8U, 10U);

  reset_exception_filter_dependencies();
  auto& hooks = exception_filter_dependencies();
  std::uint32_t active = vector.active_initial;
  std::uint32_t floating = vector.floating_initial;
  std::uint32_t range_first = vector.range_first;
  std::uint32_t range_count = vector.range_count;
  hooks.unhandled_exception_filter = &unhandled_filter;
  hooks.active_exception_context = &active;
  hooks.floating_point_exception_code = &floating;
  hooks.handler_record_first = &range_first;
  hooks.handler_record_count = &range_count;

  void* const pointers = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x00400000U));
  const auto result = filter_structured_exception(
      vector.exception_code, pointers);
  const auto lookup = registered_lookup_snapshot();

  std::string output = "name=" + vector.name + " result=" + hex32(result) +
      " trace=" + current.trace + " active=" + hex32(active) +
      " fp=" + hex32(floating) +
      " range=" + hex32(range_first) + ':' + hex32(range_count) +
      " payloads=";
  for (std::size_t index = 0; index < 3U; ++index) {
    if (index != 0U) output += ',';
    output += payload_state(lookup.records[index].payload);
  }

  reset_exception_filter_dependencies();
  return output;
}

}  // namespace exception_filter_test_support
