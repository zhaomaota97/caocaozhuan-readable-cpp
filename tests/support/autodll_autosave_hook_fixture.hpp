#pragma once

#include <caocao/native/autodll_autosave_hook.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_autosave_hook_test_support {

struct Vector {
  std::string name;
  std::uint32_t zero_path;
  std::uint32_t enabled;
  std::int32_t slot;
  caocao::native::AutoDllAutoSaveHookState state;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 14> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    caocao::native::AutoDllAutoSaveHookState state{};
    state.enabled = static_cast<std::uint8_t>(word(fields[2]));
    state.slot = static_cast<std::int32_t>(word(fields[3]));
    state.original_first_value = word(fields[4]);
    state.temporary_first_value = word(fields[5]);
    state.original_first_byte = static_cast<std::uint8_t>(word(fields[6]));
    state.temporary_first_byte = static_cast<std::uint8_t>(word(fields[7]));
    state.original_auxiliary_byte = static_cast<std::uint8_t>(word(fields[8]));
    state.temporary_auxiliary_byte = static_cast<std::uint8_t>(word(fields[9]));
    state.original_second_value = word(fields[10]);
    state.temporary_second_value = word(fields[11]);
    state.original_second_byte = static_cast<std::uint8_t>(word(fields[12]));
    state.temporary_second_byte = static_cast<std::uint8_t>(word(fields[13]));
    result.push_back({fields[0], word(fields[1]), word(fields[2]), state.slot,
                      state});
  }
  return result;
}

inline std::string trace;

inline const std::uint8_t* callback_first = nullptr;
inline const std::uint8_t* callback_second = nullptr;

inline std::string bytes_hex(const std::uint8_t* data, std::size_t size) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result;
  for (std::size_t index = 0; index < size; ++index) {
    result.push_back(digits[data[index] >> 4U]);
    result.push_back(digits[data[index] & 0x0FU]);
  }
  return result;
}

inline void __stdcall callback(std::uint32_t slot) noexcept {
  trace += "callback:" + std::to_string(slot) + ':' +
           bytes_hex(callback_first, 0x10U) + ':' +
           bytes_hex(callback_second, 5U) + ';';
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  trace.clear();
  std::array<std::uint8_t, 0x20> first{};
  std::array<std::uint8_t, 8> second{};
  first.fill(0xEEU);
  second.fill(0xEEU);
  callback_first = first.data();
  callback_second = second.data();
  auto state = vector.state;
  state.callback = &callback;
  auto& dependencies = autodll_autosave_hook_dependencies();
  dependencies.state = &state;
  dependencies.memory = {first.data(), second.data()};
  const auto continuation = run_autodll_autosave_hook(vector.zero_path != 0U);
  std::ostringstream output;
  output << "name=" << vector.name << " continuation="
         << static_cast<int>(continuation) << " trace=" << trace
         << " first=" << bytes_hex(first.data(), 0x10U)
         << " second=" << bytes_hex(second.data(), 5U);
  reset_autodll_autosave_hook_dependencies();
  callback_first = nullptr;
  callback_second = nullptr;
  return output.str();
}

}  // namespace autodll_autosave_hook_test_support
