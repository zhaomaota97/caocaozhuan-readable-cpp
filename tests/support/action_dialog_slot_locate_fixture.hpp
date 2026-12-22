#pragma once

#include <caocao/native/action_dialog_record_insert.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_slot_locate_test_support {

struct Vector {
  std::string name;
  std::uint8_t count{0};
  std::uint8_t insert_result{0};
  std::uint8_t half{0};
  std::uint32_t identity{0};
  std::uint32_t window{0};
  std::array<std::uint8_t, 4> source{};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string count;
    std::string insert_result;
    std::string half;
    std::string identity;
    std::string window;
    std::string source;
    fields >> vector.name >> count >> insert_result >> half >> identity >>
        window >> source;
    vector.count = static_cast<std::uint8_t>(parse_hex(count));
    vector.insert_result =
        static_cast<std::uint8_t>(parse_hex(insert_result));
    vector.half = static_cast<std::uint8_t>(parse_hex(half));
    vector.identity = parse_hex(identity);
    vector.window = parse_hex(window);
    const auto source_value = parse_hex(source);
    vector.source = {
        static_cast<std::uint8_t>(source_value),
        static_cast<std::uint8_t>(source_value >> 8U),
        static_cast<std::uint8_t>(source_value >> 16U),
        static_cast<std::uint8_t>(source_value >> 24U),
    };
    result.push_back(vector);
  }
  return result;
}

inline std::uint8_t __fastcall count_entries(
    const void* table, void*) noexcept {
  context().events += "count=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(table))) + ':' +
      hex32(context().vector->count) + ';';
  return context().vector->count;
}

inline std::uint8_t __fastcall insert_request(
    void* table, void*, std::uint8_t class_index, std::uint8_t selection_x,
    std::uint8_t selection_y) noexcept {
  context().events += "insert=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(table))) + ':' +
      hex32(class_index) + ':' + hex32(selection_x) + ':' +
      hex32(selection_y) + ';';
  return context().vector->insert_result;
}

inline std::uint32_t __fastcall state_half(
    const void* table, void*) noexcept {
  context().events += "half=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(table))) + ':' +
      hex32(context().vector->half) + ';';
  return context().vector->half;
}

inline std::uint32_t __fastcall record_identity(
    const void* record, void*) noexcept {
  context().events += "identity=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' +
      hex32(context().vector->identity) + ';';
  return context().vector->identity;
}

inline std::uint32_t __cdecl dispatch_dialog(
    void* window, std::uint32_t identity, const std::uint16_t* text,
    std::int32_t mode) noexcept {
  context().events += "dialog=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(identity) + ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(text))) + ':' + hex32(mode) + ';';
  return 0x13572468U;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes,
                           std::size_t count) noexcept {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  std::array<std::uint8_t, 0x40> receiver;
  receiver.fill(0xa5U);
  std::memcpy(receiver.data() + 0x0CU, &vector.window, sizeof(vector.window));
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  action_dialog_slot_locate_dependencies() = {
      &count_entries,
      &insert_request,
      &state_half,
      &record_identity,
      &dispatch_dialog,
  };
  const auto result = locate_action_record_slot(
      receiver.data(), nullptr, vector.source.data());
  reset_action_dialog_slot_locate_dependencies();
  current.events += "return=" + hex32(result) + ';';
  return {current.events, fnv1a(receiver.data(), receiver.size())};
}

}  // namespace action_dialog_slot_locate_test_support
