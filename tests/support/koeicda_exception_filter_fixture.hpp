#pragma once

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_exception_filter.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_exception_filter_test_support {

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
  caocao::native::KoeicdaThreadData thread{};
  std::array<caocao::native::KoeicdaExceptionRecord, 10> records{};
  std::uint32_t record_count = 10U;
  std::uint32_t range_first = 0U;
  std::uint32_t range_count = 0U;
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
    vectors.push_back({
        fields[0], parse_word(fields[1]) != 0U, parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), fields[5],
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), static_cast<std::int32_t>(parse_word(fields[10])),
        fields.size() > 11U ? fields[11] : std::string{}});
  }
  return vectors;
}

inline caocao::native::KoeicdaThreadData* __cdecl get_thread() noexcept {
  return &context().thread;
}

inline caocao::native::KoeicdaExceptionRecord* __cdecl resolve_records(
    std::uint32_t) noexcept {
  return context().records.data();
}

inline void trace_handler_state() {
  const auto& thread = context().thread;
  context().trace += "active=" + hex32(thread.exception_context) +
      ":fp=" + hex32(thread.floating_point_selector) + ';';
}

inline std::uint32_t __cdecl capture_one_handler(
    std::uint32_t signal) noexcept {
  context().trace += "handler:" + hex32(signal) + ':';
  trace_handler_state();
  return 0U;
}

inline std::uint32_t __cdecl capture_context_handler(
    std::uint32_t signal, std::uint32_t passed_context) noexcept {
  context().trace += "handler:" + hex32(signal) + ':' +
      hex32(passed_context) + ':';
  trace_handler_state();
  return 0U;
}

inline std::int32_t __stdcall unhandled_filter(void* pointers) noexcept {
  context().trace += "unhandled:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(pointers))) + ';';
  return context().vector->unhandled_result;
}

inline std::uint32_t payload_from_mode(
    const std::string& mode, std::uint32_t record_secondary) {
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
          reinterpret_cast<std::uintptr_t>(&capture_one_handler)) ||
      payload == static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&capture_context_handler))) {
    return "callback";
  }
  return hex32(payload);
}

inline std::string run_impl(const Vector& vector, bool through_runtime) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.thread = {};
  current.records = {};
  current.thread.initializer_address = 0x10008070U;
  current.thread.exception_context = vector.active_initial;
  current.thread.floating_point_selector = vector.floating_initial;
  current.record_count = 10U;
  current.range_first = vector.range_first;
  current.range_count = vector.range_count;

  if (vector.record_present) {
    current.records[0] = {vector.record_primary, vector.record_secondary,
                          payload_from_mode(
                              vector.payload_mode, vector.record_secondary)};
    current.records[1].payload = 0x22222222U;
    current.records[2].payload = 0x33333333U;
  }

  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  koeicda_crt_dependencies().get_thread_data = &get_thread;
  reset_koeicda_exception_filter_dependencies();
  auto& hooks = koeicda_exception_filter_dependencies();
  hooks.resolve_records = &resolve_records;
  hooks.unhandled_exception_filter = &unhandled_filter;
  hooks.registered_record_count = &current.record_count;
  hooks.floating_clear_first = &current.range_first;
  hooks.floating_clear_count = &current.range_count;

  void* const pointers = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x00400000U));
  const auto result = through_runtime
      ? koeicda_runtime_dependencies().xcpt_filter(
            vector.exception_code, pointers)
      : filter_koeicda_structured_exception(
            vector.exception_code, pointers);

  std::string output = "name=" + vector.name + " result=" + hex32(result) +
      " trace=" + current.trace + " active=" +
      hex32(current.thread.exception_context) + " fp=" +
      hex32(current.thread.floating_point_selector) + " range=" +
      hex32(current.range_first) + ':' + hex32(current.range_count) +
      " payloads=";
  for (std::size_t index = 0; index < 3U; ++index) {
    if (index != 0U) output += ',';
    output += payload_state(current.records[index].payload);
  }

  reset_koeicda_exception_filter_dependencies();
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  return output;
}

inline std::string run(const Vector& vector) {
  return run_impl(vector, false);
}

inline std::string run_through_runtime_default(const Vector& vector) {
  return run_impl(vector, true);
}

}  // namespace koeicda_exception_filter_test_support
