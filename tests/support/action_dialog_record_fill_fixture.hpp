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

namespace action_dialog_record_fill_test_support {

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t fill_values = 0;
  std::uint32_t filter = 0;
  std::uint32_t predicate_present = 0;
  std::uint32_t class_index = 0;
  std::uint32_t notify_start = 0;
  std::uint32_t band_bias = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* records = nullptr;
  std::uint32_t reads = 0;
  std::uint32_t class_reads = 0;
  std::uint32_t evaluations = 0;
  std::uint32_t bands = 0;
  std::uint32_t notifications = 0;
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
    std::string function;
    std::string fill;
    std::string filter;
    std::string predicate;
    std::string class_index;
    std::string notify_start;
    std::string band_bias;
    fields >> vector.name >> function >> fill >> filter >> predicate >>
        class_index >> notify_start >> band_bias;
    vector.function = parse_hex(function);
    vector.fill_values = parse_hex(fill);
    vector.filter = parse_hex(filter);
    vector.predicate_present = parse_hex(predicate);
    vector.class_index = parse_hex(class_index);
    vector.notify_start = parse_hex(notify_start);
    vector.band_bias = parse_hex(band_bias);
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

inline std::uint8_t action_byte(std::uint32_t index) noexcept {
  if (context().vector->function == 0x0046677DU) {
    return index % 7U == 3U
               ? 0xFFU
               : static_cast<std::uint8_t>((index + 1U) & 0x7FU);
  }
  if (context().vector->function == 0x004668E1U) {
    return index % 9U == 4U
               ? 0xFFU
               : static_cast<std::uint8_t>((index * 7U + 3U) & 0x5FU);
  }
  return index % 5U == 2U
             ? 0xFFU
             : static_cast<std::uint8_t>((index * 2U + 1U) & 0x7FU);
}

inline std::uint8_t __fastcall read_action_name(
    void*, void*, std::uint32_t index) noexcept {
  ++context().reads;
  return action_byte(index);
}

inline std::uint8_t __fastcall read_action_kind(
    void*, void*, std::uint32_t index) noexcept {
  ++context().reads;
  return static_cast<std::uint8_t>(index * 3U + 7U);
}

inline std::uint8_t __fastcall read_action_extra(
    void*, void*, std::uint32_t index) noexcept {
  ++context().reads;
  return static_cast<std::uint8_t>(index * 5U + 11U);
}

inline std::uint8_t __fastcall read_action_index(
    void*, void*, std::uint32_t index) noexcept {
  ++context().reads;
  return action_byte(index);
}

inline std::uint32_t __fastcall read_class_index(
    const void*, void*) noexcept {
  ++context().class_reads;
  return context().vector->class_index;
}

inline std::uint32_t __fastcall evaluate_condition(
    void*, void*, std::uint8_t action) noexcept {
  ++context().evaluations;
  return action * 3U + context().vector->band_bias;
}

inline std::uint8_t __fastcall condition_band(
    const void* condition, void*) noexcept {
  ++context().bands;
  const auto address = reinterpret_cast<std::uintptr_t>(condition);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004A1140U) / 0x19U);
  return static_cast<std::uint8_t>(index * 7U + context().vector->band_bias);
}

inline std::intptr_t __fastcall notify_window(void*, void*) noexcept {
  const auto result = context().vector->notify_start + context().notifications;
  context().events += "notify:" + hex32(result) + ';';
  ++context().notifications;
  return static_cast<std::intptr_t>(result);
}

inline bool __fastcall insert_record(
    void*, void*, std::uint32_t action,
    const void* record) noexcept {
  const auto stride =
      context().vector->function == 0x004668E1U ? 12U : 8U;
  const auto index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(record) -
       reinterpret_cast<std::uintptr_t>(context().records)) / stride);
  context().events += "insert:" + hex32(index) + ':' + hex32(action) + ';';
  return true;
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x1000> storage;
  alignas(8) std::array<std::uint8_t, 0x40> receiver;
  storage.fill(0xCCU);
  receiver.fill(0xCDU);
  auto& current = context();
  current.vector = &vector;
  current.records = storage.data();
  current.reads = 0;
  current.class_reads = 0;
  current.evaluations = 0;
  current.bands = 0;
  current.notifications = 0;
  current.events.clear();

  if (vector.fill_values == 0U) {
    const auto count = vector.function == 0x00466B2DU ? 16U : 200U;
    const auto stride = vector.function == 0x004668E1U ? 12U : 8U;
    for (std::uint32_t index = 0; index < count; ++index) {
      auto* const record = storage.data() + index * stride;
      record[0] = action_byte(index);
      record[1] = static_cast<std::uint8_t>(index);
      record[2] = static_cast<std::uint8_t>(index + 0x20U);
      record[3] = static_cast<std::uint8_t>(index + 0x40U);
      record[4] = 0xA0U;
      record[5] = 0xA1U;
      record[6] = 0xA2U;
      record[7] = 0xA3U;
      if (stride == 12U) {
        record[8] = 0xA4U;
        record[9] = 0xA5U;
        record[10] = 0xA6U;
        record[11] = 0xA7U;
      }
    }
  }

  caocao::native::action_dialog_record_fill_dependencies() = {
      &read_action_name,
      &read_action_kind,
      &read_action_extra,
      &read_action_index,
      &read_class_index,
      &evaluate_condition,
      &condition_band,
      &notify_window,
      &insert_record,
  };
  std::uint32_t predicate = 0x13572468U;
  std::int32_t result = 0;
  if (vector.function == 0x0046677DU) {
    result = caocao::native::fill_action_dialog_records(
        receiver.data(), nullptr, storage.data(), vector.filter,
        vector.predicate_present != 0U ? &predicate : nullptr,
        static_cast<std::int32_t>(vector.fill_values));
  } else if (vector.function == 0x004668E1U) {
    result = caocao::native::fill_action_dialog_selection_records(
        receiver.data(), nullptr, storage.data(), vector.filter,
        vector.predicate_present != 0U ? &predicate : nullptr,
        static_cast<std::int32_t>(vector.fill_values));
  } else {
    result = caocao::native::populate_current_class_action_records(
        receiver.data(), nullptr, storage.data(), vector.filter,
        vector.predicate_present != 0U ? &predicate : nullptr,
        static_cast<std::int32_t>(vector.fill_values));
  }
  caocao::native::reset_action_dialog_record_fill_dependencies();

  const auto bytes = vector.function == 0x0046677DU
                         ? 0xA00U
                         : vector.function == 0x004668E1U ? 0x960U : 0x80U;
  return "name=" + vector.name + " result=" + hex32(result) +
         " records=" + hex32(fnv1a(storage.data(), bytes)) +
         " reads=" + hex32(current.reads) +
         " class_reads=" + hex32(current.class_reads) +
         " evaluations=" + hex32(current.evaluations) +
         " bands=" + hex32(current.bands) +
         " events=" + hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size()));
}

}  // namespace action_dialog_record_fill_test_support
