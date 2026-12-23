#pragma once

#include <caocao/native/game_record.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace campaign_configuration_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 10> values{};
  std::uint32_t expected_result{0};
  std::string expected_scalars;
};

struct Result {
  std::string line;
  std::uint32_t value{0};
  std::string scalars;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 13> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    Vector vector;
    vector.name = text[0];
    for (std::size_t index = 0; index < vector.values.size(); ++index) {
      vector.values[index] = parse_hex(text[index + 1U]);
    }
    vector.expected_result = parse_hex(text[11]);
    vector.expected_scalars = text[12];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* command = nullptr;
inline std::size_t value_index = 0;
inline std::uint16_t campaign_word = 0xaaaaU;
inline std::uint8_t second_byte = 0xbbU;
inline std::uint8_t configuration_byte = 0xccU;
inline std::uint8_t progression_byte = 0xddU;
inline std::uint16_t first_presence = 0xeeeeU;
inline std::uint16_t first_value_word = 0xffffU;
inline std::uint16_t second_presence = 0x1111U;
inline std::uint16_t second_value_word = 0x2222U;
inline std::uint8_t support_byte = 0x33U;
inline std::uint8_t alternate_byte = 0x44U;
inline std::string trace;

inline std::string hex(std::uint32_t value, unsigned width) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(width) << value;
  return output.str();
}

inline void event(const std::string& text) { trace += text + ';'; }

inline void reset_globals() noexcept {
  campaign_word = 0xaaaaU;
  second_byte = 0xbbU;
  configuration_byte = 0xccU;
  progression_byte = 0xddU;
  first_presence = 0xeeeeU;
  first_value_word = 0xffffU;
  second_presence = 0x1111U;
  second_value_word = 0x2222U;
  support_byte = 0x33U;
  alternate_byte = 0x44U;
}

inline std::string scalars() {
  return hex(campaign_word, 4) + ':' + hex(second_byte, 2) + ':' +
         hex(configuration_byte, 2) + ':' + hex(progression_byte, 2) +
         ':' + hex(first_presence, 4) + ':' + hex(first_value_word, 4) +
         ':' + hex(second_presence, 4) + ':' +
         hex(second_value_word, 4) + ':' + hex(support_byte, 2) + ':' +
         hex(alternate_byte, 2);
}

inline std::uint32_t __fastcall select_value(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto value = current->values[value_index++];
  event("select=" + std::string(object == command ? "1" : "0") + ':' +
        hex(selector, 8) + ':' + hex(value, 8));
  return value;
}

inline void __cdecl store_global_byte(
    std::uint32_t address, std::uint32_t value) noexcept {
  switch (address) {
    case 0x00496C9FU:
      second_byte = static_cast<std::uint8_t>(value);
      break;
    case 0x00496E23U:
      progression_byte = static_cast<std::uint8_t>(value);
      break;
    case 0x00496E21U:
      support_byte = static_cast<std::uint8_t>(value);
      break;
    case 0x00496E22U:
      alternate_byte = static_cast<std::uint8_t>(value);
      break;
    default:
      break;
  }
}

inline void __cdecl store_global_word(
    std::uint32_t address, std::uint32_t value) noexcept {
  switch (address) {
    case 0x00494FD0U:
      campaign_word = static_cast<std::uint16_t>(value);
      break;
    case 0x00496C94U:
      first_presence = static_cast<std::uint16_t>(value);
      break;
    case 0x00496C96U:
      first_value_word = static_cast<std::uint16_t>(value);
      break;
    case 0x00496C98U:
      second_presence = static_cast<std::uint16_t>(value);
      break;
    case 0x00496C9AU:
      second_value_word = static_cast<std::uint16_t>(value);
      break;
    default:
      break;
  }
}

inline void __fastcall store_configuration_byte(
    void* object, void*, std::uint32_t value) noexcept {
  configuration_byte = static_cast<std::uint8_t>(value);
  event("config=" +
        std::string(reinterpret_cast<std::uintptr_t>(object) ==
                            0x00492F90U
                        ? "1"
                        : "0") +
        ":00492f90:" + hex(configuration_byte, 2));
}

inline caocao::native::CampaignConfigurationDependencies dependencies() {
  return {&select_value, &store_global_byte, &store_global_word,
          &store_configuration_byte};
}

}  // namespace detail

inline Result run(const Vector& vector) {
  detail::current = &vector;
  detail::value_index = 0;
  detail::trace.clear();
  detail::reset_globals();
  std::uint32_t storage = 0;
  detail::command = &storage;
  const auto value =
      caocao::native::apply_campaign_configuration_with_hooks(
          &storage, detail::dependencies());
  const auto trace = detail::trace;
  const auto scalar_text = detail::scalars();
  detail::current = nullptr;
  detail::command = nullptr;
  return {"name=" + vector.name + " result=" + detail::hex(value, 8) +
              " trace=" + trace + " scalars=" + scalar_text,
          value, scalar_text};
}

}  // namespace campaign_configuration_test_support
