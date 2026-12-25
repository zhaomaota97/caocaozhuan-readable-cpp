#pragma once

#include <caocao/native/autodll_autosave_configuration.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_autosave_configuration_test_support {

struct Vector {
  std::string name;
  std::uint32_t module_result;
  std::string module_path_hex;
  std::array<std::uint32_t, 5> profile_values;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 8> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]), fields[2],
                      {word(fields[3]), word(fields[4]), word(fields[5]),
                       word(fields[6]), word(fields[7])}});
  }
  return result;
}

inline std::string hex_text(const char* data, std::size_t size) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result;
  result.reserve(size * 2U);
  for (std::size_t index = 0; index < size; ++index) {
    const auto value = static_cast<std::uint8_t>(data[index]);
    result.push_back(digits[value >> 4U]);
    result.push_back(digits[value & 0x0FU]);
  }
  return result;
}

inline const Vector* active = nullptr;
inline std::string trace;
inline std::size_t profile_index = 0U;

inline std::uint32_t __stdcall get_module_file_name(
    void*, char* path, std::uint32_t) noexcept {
  trace += "module:" + std::to_string(active->module_result) + ';';
  if (active->module_result == 0U) return 0U;
  const auto module_path = bytes(active->module_path_hex);
  for (std::size_t index = 0; index < module_path.size(); ++index) {
    path[index] = static_cast<char>(module_path[index]);
  }
  path[module_path.size()] = '\0';
  return active->module_result;
}

inline std::uint32_t __stdcall get_private_profile_int(
    const char* section, const char* key, std::int32_t default_value,
    const char* file_name) noexcept {
  trace += "ini:";
  trace += section;
  trace += ':';
  trace += key;
  trace += ':';
  trace += std::to_string(default_value);
  trace += ':';
  trace += file_name;
  trace += ';';
  return active->profile_values[profile_index++];
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  active = &vector;
  trace.clear();
  profile_index = 0U;
  AutoDllAutoSaveConfigurationState state{};
  auto& dependencies = autodll_autosave_configuration_dependencies();
  reset_autodll_autosave_configuration_dependencies();
  dependencies.state = &state;
  dependencies.get_module_file_name = &get_module_file_name;
  dependencies.get_private_profile_int = &get_private_profile_int;
  load_autodll_autosave_configuration();

  std::size_t path_length = 0U;
  while (path_length < state.module_path.size() &&
         state.module_path[path_length] != '\0') {
    ++path_length;
  }
  std::ostringstream output;
  const auto& configuration = state.configuration;
  output << "name=" << vector.name << " trace=" << trace
         << " path=" << hex_text(state.module_path.data(), path_length)
         << " fast=" << static_cast<unsigned>(configuration.enable_fast_key)
         << " hot=" << configuration.hot_key
         << " delay=" << configuration.delay_time
         << " autosave=" << static_cast<unsigned>(
                configuration.enable_auto_save)
         << " slot=" << configuration.auto_save_slot;
  reset_autodll_autosave_configuration_dependencies();
  active = nullptr;
  return output.str();
}

}  // namespace autodll_autosave_configuration_test_support
