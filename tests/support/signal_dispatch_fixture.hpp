#pragma once

#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/signal_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace signal_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t signal = 0;
  std::string handler_mode;
  std::string handler_initial;
  std::uint32_t active_signal = 0;
  std::uint32_t signal_context = 0;
  std::uint32_t record_first = 0;
  std::uint32_t record_count = 0;
  std::uint32_t record_index = 0;
  std::uint32_t registered_count = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::size_t exit_calls = 0;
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
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& value, char delimiter) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= value.size()) {
    const auto end = value.find(delimiter, start);
    fields.push_back(value.substr(start, end == std::string::npos
                                             ? std::string::npos
                                             : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto columns = split(line, '\t');
    if (columns.size() != 11U) return {};
    vectors.push_back({
        columns[0], parse_hex(columns[1]), columns[2], columns[3],
        parse_hex(columns[4]), parse_hex(columns[5]), parse_hex(columns[6]),
        parse_hex(columns[7]), parse_hex(columns[8]), parse_hex(columns[9]),
        columns[10]});
  }
  return vectors;
}

inline std::uint32_t __cdecl one_argument_handler(
    std::uint32_t signal) noexcept {
  context().events += "handler:A:" + hex32(signal) + ';';
  return 0U;
}

inline std::uint32_t __cdecl context_handler(
    std::uint32_t signal, std::uint32_t signal_context) noexcept {
  context().events += "handler:B:" + hex32(signal) + ':' +
                      hex32(signal_context) + ';';
  return 0U;
}

inline std::uint32_t __cdecl exit_handler(std::uint32_t code) noexcept {
  ++context().exit_calls;
  context().events += "exit:" + hex32(code) + ';';
  return 0U;
}

inline std::string handler_state(std::uintptr_t handler) {
  if (handler == 0U) return "zero";
  if (handler == 1U) return "one";
  if (handler == reinterpret_cast<std::uintptr_t>(&one_argument_handler)) {
    return "callback-a";
  }
  if (handler == reinterpret_cast<std::uintptr_t>(&context_handler)) {
    return "callback-b";
  }
  return hex32(static_cast<std::uint32_t>(handler));
}

inline std::uintptr_t handler_from_name(const std::string& name) {
  if (name == "1") return 1U;
  if (name == "A") {
    return reinterpret_cast<std::uintptr_t>(&one_argument_handler);
  }
  if (name == "B") {
    return reinterpret_cast<std::uintptr_t>(&context_handler);
  }
  return 0U;
}

inline std::uintptr_t* fixed_slot(std::uint32_t signal) {
  auto& slots = caocao::native::signal_dispatch_state().fixed_handlers;
  switch (signal) {
    case 2: return &slots[0];
    case 21: return &slots[1];
    case 22: return &slots[2];
    case 15: return &slots[3];
    default: return nullptr;
  }
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.exit_calls = 0U;

  reset_signal_dispatch_state();
  reset_signal_dispatch_dependencies();
  signal_dispatch_state().active_signal = vector.active_signal;
  signal_dispatch_state().signal_context = vector.signal_context;
  signal_dispatch_state().handler_record_first = vector.record_first;
  signal_dispatch_state().handler_record_count = vector.record_count;
  signal_dispatch_dependencies() = {&exit_handler};

  for (std::uint32_t index = 0; index < 10U; ++index) {
    set_differential_registered_lookup_value(
        0x0048f348U + index * 12U, 0x1000U + index);
    set_differential_registered_lookup_value(
        0x0048f348U + index * 12U + 4U, 0x2000U + index);
    set_differential_registered_lookup_value(
        0x0048f348U + index * 12U + 8U, 0x3000U + index);
  }
  set_differential_registered_lookup_value(
      0x0048f3c8U, vector.registered_count);

  const auto handler = handler_from_name(vector.handler_initial);
  if (vector.handler_mode == "direct") {
    auto* const slot = fixed_slot(vector.signal);
    if (slot != nullptr) *slot = handler;
  } else if (vector.handler_mode == "registered") {
    const auto base = 0x0048f348U + vector.record_index * 12U;
    set_differential_registered_lookup_value(base + 4U, vector.signal);
    set_differential_registered_lookup_value(
        base + 8U, static_cast<std::uint32_t>(handler));
  }

  const auto result = dispatch_signal_handler(vector.signal);
  const auto snapshot = registered_lookup_snapshot();
  const auto& state = signal_dispatch_state();

  std::string output = "name=" + vector.name +
      " result=" + hex32(result) + " events=" + current.events +
      " active=" + hex32(state.active_signal) +
      " context=" + hex32(state.signal_context) +
      " first=" + hex32(state.handler_record_first) +
      " count=" + hex32(state.handler_record_count) +
      " registered-count=" + hex32(snapshot.count) + " slots=";
  for (std::size_t index = 0; index < state.fixed_handlers.size(); ++index) {
    if (index != 0U) output += ',';
    output += handler_state(state.fixed_handlers[index]);
  }
  output += " records=";
  for (std::size_t index = 0; index < snapshot.records.size(); ++index) {
    if (index != 0U) output += ',';
    const auto& record = snapshot.records[index];
    output += hex32(record.primary) + ':' + hex32(record.secondary) + ':' +
        handler_state(record.payload);
  }

  reset_signal_dispatch_dependencies();
  reset_signal_dispatch_state();
  return output;
}

}  // namespace signal_dispatch_test_support
