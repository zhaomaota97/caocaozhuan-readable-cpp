#pragma once

#include <caocao/native/packed_configuration_override.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace packed_configuration_override_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 6> values{};
  std::uint32_t match_index{0xffU};
  std::string expected_trace;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 9> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    vectors.push_back({text[0], {parse_hex(text[1]), parse_hex(text[2]),
                                parse_hex(text[3]), parse_hex(text[4]),
                                parse_hex(text[5]), parse_hex(text[6])},
                       parse_hex(text[7]), text[8]});
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* command = nullptr;
inline std::size_t value_index = 0;
inline std::array<std::uint8_t, 0x30> record;
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string yes(bool value) { return value ? "1" : "0"; }
inline void event(const std::string& text) { trace += text + ';'; }

inline std::uint32_t __fastcall select_value(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto value = current->values[value_index++];
  event("select=" + yes(object == command) + ':' + hex8(selector) + ':' +
        hex8(value));
  return value;
}

inline std::uint32_t __cdecl read_identifier(std::uint32_t index) noexcept {
  return index == current->match_index ? current->values[0] & 0xffffU
                                      : 0xdeadbeefU;
}

inline std::uint8_t* __cdecl resolve_record(
    std::uint8_t* base, std::uint32_t index) noexcept {
  event("resolve=" + yes(reinterpret_cast<std::uintptr_t>(base) ==
                          static_cast<std::uintptr_t>(0x00492F90U)) + ':' +
        hex8(index));
  return record.data();
}

inline caocao::native::PackedConfigurationOverrideDependencies dependencies() {
  return {&select_value, &read_identifier, &resolve_record};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::value_index = 0;
  detail::trace.clear();
  detail::record.fill(0xa5U);
  std::uint32_t storage = 0;
  detail::command = &storage;
  const auto result =
      caocao::native::apply_packed_configuration_override_with_hooks(
          &storage, detail::dependencies());
  detail::current = nullptr;
  detail::command = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << detail::trace << " record=";
  for (std::size_t offset = 0x14U; offset <= 0x21U; ++offset) {
    output << std::hex << std::setfill('0') << std::setw(2)
           << static_cast<unsigned>(detail::record[offset]);
  }
  return output.str();
}

}  // namespace packed_configuration_override_test_support
