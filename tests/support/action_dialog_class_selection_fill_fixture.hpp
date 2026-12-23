#pragma once

#include <caocao/native/action_dialog_setup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_class_selection_fill_test_support {

constexpr std::uintptr_t kSourceTable = 0x004A1B68U;
constexpr std::uint32_t kSourceStride = 0x48U;
constexpr std::uint32_t kSourceCount = 0xAEU;
constexpr std::uint32_t kRecordStride = 12U;

struct Vector {
  std::string name;
  std::uint32_t availability_mode = 0;
  std::uint32_t action_mode = 0;
  std::uint32_t filter = 0;
  std::uint32_t predicate_present = 0;
  std::uint32_t predicate_mode = 0;
  std::uint32_t notify_start = 0;
  std::uint32_t notify_delta = 0;
  std::uint32_t insert_result = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* records = nullptr;
  const void* predicate = nullptr;
  std::uint32_t availability_calls = 0;
  std::uint32_t available_count = 0;
  std::uint32_t reads = 0;
  std::uint32_t evaluations = 0;
  std::uint32_t notifications = 0;
  std::uint32_t inserts = 0;
  std::uint32_t contract_failures = 0;
  std::string events;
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
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string availability;
    std::string action;
    std::string filter;
    std::string predicate;
    std::string predicate_mode;
    std::string notify_start;
    std::string notify_delta;
    std::string insert_result;
    fields >> vector.name >> availability >> action >> filter >> predicate >>
        predicate_mode >> notify_start >> notify_delta >> insert_result;
    vector.availability_mode = parse_hex(availability);
    vector.action_mode = parse_hex(action);
    vector.filter = parse_hex(filter);
    vector.predicate_present = parse_hex(predicate);
    vector.predicate_mode = parse_hex(predicate_mode);
    vector.notify_start = parse_hex(notify_start);
    vector.notify_delta = parse_hex(notify_delta);
    vector.insert_result = parse_hex(insert_result);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline bool indexes_include(std::uint32_t mode, std::uint32_t index) noexcept {
  switch (mode) {
    case 0U:
      return false;
    case 1U:
      return true;
    case 2U:
      return index == 0U || index == 173U;
    case 3U:
      return index == 1U || index == 2U || index == 5U || index == 80U ||
             index == 172U || index == 173U;
    case 4U:
      return index == 0U || index == 4U || index == 9U;
    case 5U:
      return index == 86U;
    default:
      return false;
  }
}

inline bool __cdecl is_available(std::uint32_t index) noexcept {
  auto& current = context();
  ++current.availability_calls;
  trace("a:" + hex32(index));
  if (index >= kSourceCount) ++current.contract_failures;
  const auto available = indexes_include(
      current.vector->availability_mode, index);
  if (available) ++current.available_count;
  return available;
}

inline std::uint32_t source_from_record(const void* record) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  if (address < kSourceTable) {
    ++context().contract_failures;
    return kSourceCount;
  }
  const auto offset = address - kSourceTable;
  if (offset % kSourceStride != 0U) ++context().contract_failures;
  const auto source = static_cast<std::uint32_t>(offset / kSourceStride);
  if (source >= kSourceCount) ++context().contract_failures;
  return source;
}

inline std::uint8_t action_for_source(std::uint32_t source) noexcept {
  switch (context().vector->action_mode) {
    case 0U:
      return source % 7U == 3U
                 ? 0xFFU
                 : static_cast<std::uint8_t>((source + 1U) & 0x7FU);
    case 1U:
      return 0xFFU;
    case 2U:
      if (source == 0U) return 0x11U;
      if (source == 173U) return 0xEEU;
      return 0xFFU;
    case 3U:
      return source == 7U
                 ? 0xFFU
                 : static_cast<std::uint8_t>((source * 5U + 13U) & 0xFFU);
    case 4U:
      return static_cast<std::uint8_t>((source * 3U + 1U) & 0xFEU);
    default:
      return 0xFFU;
  }
}

inline std::uint8_t __fastcall read_name(
    void* record, void*, std::uint32_t filter) noexcept {
  auto& current = context();
  ++current.reads;
  const auto source = source_from_record(record);
  if (filter != (current.vector->filter & 0xFFU)) {
    ++current.contract_failures;
  }
  const auto value = action_for_source(source);
  trace("n:" + hex32(source) + ':' + hex32(filter) + ':' + hex32(value));
  return value;
}

inline std::uint8_t __fastcall read_kind(
    void* record, void*, std::uint32_t filter) noexcept {
  auto& current = context();
  ++current.reads;
  const auto source = source_from_record(record);
  if (filter != (current.vector->filter & 0xFFU)) {
    ++current.contract_failures;
  }
  const auto value = static_cast<std::uint8_t>(
      source * 3U + filter + 7U);
  trace("k:" + hex32(source) + ':' + hex32(filter) + ':' + hex32(value));
  return value;
}

inline std::uint8_t __fastcall read_extra(
    void* record, void*, std::uint32_t filter) noexcept {
  auto& current = context();
  ++current.reads;
  const auto source = source_from_record(record);
  if (filter != (current.vector->filter & 0xFFU)) {
    ++current.contract_failures;
  }
  const auto value = static_cast<std::uint8_t>(
      source * 5U + filter + 11U);
  trace("x:" + hex32(source) + ':' + hex32(filter) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall evaluate_condition(
    void* owner, void*, std::uint8_t action) noexcept {
  auto& current = context();
  ++current.evaluations;
  if (owner != current.predicate) ++current.contract_failures;
  std::uint32_t value = 0;
  switch (current.vector->predicate_mode) {
    case 0U:
      value = 1U;
      break;
    case 1U:
      value = action * 3U + 0x12345678U;
      break;
    case 2U:
      value = 0U;
      break;
    case 3U:
      value = 0xFFFFFFFFU;
      break;
    default:
      value = action == 0U ? 0xFFFFFFFFU : action;
      break;
  }
  trace("e:" + hex32(action) + ':' + hex32(value));
  return value;
}

inline std::intptr_t __fastcall notify_window(void* receiver, void*) noexcept {
  auto& current = context();
  if (receiver == nullptr) ++current.contract_failures;
  const auto value = current.vector->notify_start +
                     current.notifications * current.vector->notify_delta;
  trace("t:" + hex32(value));
  ++current.notifications;
  return static_cast<std::intptr_t>(value);
}

inline bool __fastcall insert_record(
    void* receiver, void*, std::uint32_t action,
    const void* record) noexcept {
  auto& current = context();
  if (receiver == nullptr) ++current.contract_failures;
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record) -
      reinterpret_cast<std::uintptr_t>(current.records));
  if (offset != current.inserts * kRecordStride) {
    ++current.contract_failures;
  }
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  trace("i:" + hex32(offset) + ':' + hex32(action) + ':' +
        hex32(bytes[0]) + ':' + hex32(bytes[1]) + ':' +
        hex32(bytes[2]) + ':' + hex32(bytes[3]) + ':' +
        hex32(*reinterpret_cast<const std::uint32_t*>(bytes + 4U)) + ':' +
        hex32(*reinterpret_cast<const std::uint32_t*>(bytes + 8U)));
  ++current.inserts;
  return current.vector->insert_result != 0U;
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x1000> storage;
  alignas(8) std::array<std::uint8_t, 0x40> receiver;
  storage.fill(0xCCU);
  receiver.fill(0xCDU);
  std::uint32_t predicate = 0x2468ACE0U;
  auto& current = context();
  current.vector = &vector;
  current.records = storage.data();
  current.predicate = vector.predicate_present != 0U ? &predicate : nullptr;
  current.availability_calls = 0;
  current.available_count = 0;
  current.reads = 0;
  current.evaluations = 0;
  current.notifications = 0;
  current.inserts = 0;
  current.contract_failures = 0;
  current.events.clear();

  caocao::native::action_dialog_class_selection_fill_dependencies() = {
      &is_available,
      &read_name,
      &read_kind,
      &read_extra,
      &evaluate_condition,
      &notify_window,
      &insert_record,
  };
  const auto result = caocao::native::fill_action_class_selection_records(
      receiver.data(), nullptr, storage.data(), vector.filter,
      current.predicate);
  caocao::native::reset_action_dialog_class_selection_fill_dependencies();

  return "name=" + vector.name + " result=" + hex32(
             static_cast<std::uint32_t>(result)) +
         " records=" + hex32(fnv1a(storage.data(), storage.size())) +
         " availability=" + hex32(current.availability_calls) +
         " available=" + hex32(current.available_count) +
         " reads=" + hex32(current.reads) +
         " evaluations=" + hex32(current.evaluations) +
         " notifications=" + hex32(current.notifications) +
         " inserts=" + hex32(current.inserts) +
         " failures=" + hex32(current.contract_failures) +
         " events=" + hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size()));
}

}  // namespace action_dialog_class_selection_fill_test_support
