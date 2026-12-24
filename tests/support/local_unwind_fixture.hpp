#pragma once

#include <caocao/native/exception_context_capture.hpp>
#include <caocao/native/local_unwind.hpp>

#include <intrin.h>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace local_unwind_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t current_index = 0U;
  std::uint32_t stop_index = 0U;
};

struct Context {
  LocalUnwindRegistration* registration = nullptr;
  std::uint32_t cleanup_mask = 0U;
  std::uint32_t capture_count = 0U;
  std::uint32_t cleanup_count = 0U;
  std::int32_t pending_cleanup = -1;
  bool bad = false;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    if (fields.size() != 3U) return {};
    vectors.push_back(
        {fields[0], parse_word(fields[1]), parse_word(fields[2])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

template <std::uint32_t Id>
inline void __cdecl cleanup() noexcept;

inline std::int32_t cleanup_id(std::uint32_t cleanup_entry) noexcept {
  const std::array<std::uint32_t, 6> entries{{
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&cleanup<0>)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&cleanup<1>)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&cleanup<2>)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&cleanup<3>)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&cleanup<4>)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&cleanup<5>)),
  }};
  for (std::int32_t index = 0; index < 6; ++index) {
    if (entries[static_cast<std::size_t>(index)] == cleanup_entry) {
      return index;
    }
  }
  return -1;
}

inline void check_registration_node() noexcept {
  auto& current = context();
#if defined(_M_IX86)
  auto* const node = reinterpret_cast<std::uint32_t*>(__readfsdword(0));
  const auto expected_scope = current.pending_cleanup == 5
      ? 0xFFFFFFFFU : current.pending_cleanup >= 0
      ? static_cast<std::uint32_t>(current.pending_cleanup + 1)
      : 0xFFFFFFFEU;
  if (node[1] != 0x00480F10U || node[2] != expected_scope ||
      node[3] != static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(current.registration))) {
    current.bad = true;
  }
#else
  current.bad = true;
#endif
}

inline void __cdecl record_capture(
    std::uint32_t cleanup_token, std::uint32_t cleanup_entry) noexcept {
  auto& current = context();
  ++current.capture_count;
  current.pending_cleanup = cleanup_id(cleanup_entry);
  if (cleanup_token != 0x101U || current.pending_cleanup < 0) {
    current.bad = true;
  }
  check_registration_node();
  std::uint32_t caller_frame[3] = {0U, 0U, cleanup_token};
  capture_exception_context_from_caller_frame(
      caller_frame, cleanup_entry);
  const auto capture = exception_context_capture_snapshot();
  if (capture.selected_value != cleanup_token ||
      capture.accumulator != cleanup_entry ||
      capture.frame_pointer != static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(caller_frame))) {
    current.bad = true;
  }
}

inline void record_cleanup(std::uint32_t id) noexcept {
  auto& current = context();
  ++current.cleanup_count;
  current.cleanup_mask |= 1U << id;
  if (current.pending_cleanup != static_cast<std::int32_t>(id)) {
    current.bad = true;
  }
  check_registration_node();
  current.pending_cleanup = -1;
}

template <std::uint32_t Id>
inline void __cdecl cleanup() noexcept {
  record_cleanup(Id);
}

inline std::string run(const Vector& vector) {
  std::array<LocalUnwindHandlerEntry, 6> handlers{{
      {1, 0U, &cleanup<0>},
      {2, 1U, &cleanup<1>},
      {3, 0U, &cleanup<2>},
      {4, 0U, &cleanup<3>},
      {5, 0U, &cleanup<4>},
      {-1, 0U, &cleanup<5>},
  }};
  LocalUnwindRegistration registration{
      0U, 1U, handlers.data(), static_cast<std::int32_t>(vector.current_index)};
  auto& current = context();
  current = {};
  current.registration = &registration;
  reset_local_unwind_capture_dependencies();
  local_unwind_capture_dependencies() = &record_capture;
#if defined(_M_IX86)
  const std::uint32_t previous = __readfsdword(0);
#else
  const std::uint32_t previous = 0U;
#endif
  local_unwind2(&registration, static_cast<std::int32_t>(vector.stop_index));
  if (current.pending_cleanup != -1) current.bad = true;
#if defined(_M_IX86)
  const bool restored = __readfsdword(0) == previous;
#else
  const bool restored = false;
#endif
  reset_local_unwind_capture_dependencies();
  std::string output = vector.name;
  output.push_back(' ');
  output.append(hex8(current.cleanup_mask));
  output.push_back(' ');
  output.append(std::to_string(current.capture_count));
  output.push_back(' ');
  output.append(std::to_string(current.cleanup_count));
  output.push_back(' ');
  output.append(hex8(static_cast<std::uint32_t>(registration.current_index)));
  output.push_back(' ');
  output.push_back(restored ? '1' : '0');
  output.push_back(' ');
  output.push_back(current.bad ? '1' : '0');
  return output;
}

}  // namespace local_unwind_test_support
