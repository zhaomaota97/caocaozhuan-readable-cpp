#pragma once

#include <caocao/native/action_record_delta_display.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_delta_selection_test_support {

struct Vector {
  std::string name;
  std::int32_t index{0};
  std::uint32_t selected_address{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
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
    std::string index;
    std::string selected;
    fields >> vector.name >> index >> selected;
    const auto raw_index = parse_hex(index);
    std::memcpy(&vector.index, &raw_index, sizeof(vector.index));
    vector.selected_address = parse_hex(selected);
    result.push_back(vector);
  }
  return result;
}

inline const std::uint8_t* __fastcall resolve_selected_record(
    void* receiver, void*, std::int32_t index) noexcept {
  context().events += "select=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver) -
      reinterpret_cast<std::uintptr_t>(context().receiver))) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ';';
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(context().vector->selected_address));
}

inline std::uint32_t __fastcall display_delta(
    void* controller, void*, const std::uint8_t* record) noexcept {
  context().events += "display=";
  if (context().vector->index < 0) {
    context().events += "synthetic:";
    for (std::size_t index = 0; index < 8U; ++index) {
      context().events += hex32(record[index]).substr(6);
    }
  } else {
    context().events += "selected:" + hex32(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(record)));
  }
  context().events += ":controller=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(controller))) + ';';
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
  std::array<std::uint8_t, 0x80> receiver;
  receiver.fill(0xa5U);
  constexpr std::uint32_t kController = 0x51515151U;
  std::memcpy(receiver.data() + 0x50U, &kController, sizeof(kController));
  auto& current = context();
  current.vector = &vector;
  current.receiver = receiver.data();
  current.events.clear();
  using namespace caocao::native;
  action_delta_selection_dependencies() = {
      &resolve_selected_record,
      &display_delta,
  };
  display_selected_action_record_delta(
      receiver.data(), nullptr, vector.index);
  reset_action_delta_selection_dependencies();
  return {current.events, fnv1a(receiver.data(), receiver.size())};
}

}  // namespace action_record_delta_selection_test_support
