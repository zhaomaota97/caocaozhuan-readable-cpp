#pragma once

#include <caocao/native/runtime_exit_notice.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace runtime_exit_notice_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t exit_mode = 0U;
  std::uint32_t diagnostic_mode = 0U;
  bool callback_present = false;
};

struct Context {
  std::uint32_t notice_count = 0U;
  std::array<std::uint32_t, 2> notices{};
  std::uint32_t callback_count = 0U;
};

inline Context context;

inline void __cdecl record_notice(std::uint32_t notice) noexcept {
  if (context.notice_count < context.notices.size()) {
    context.notices[context.notice_count] = notice;
  }
  ++context.notice_count;
}

inline void __cdecl record_callback() noexcept {
  ++context.callback_count;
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
    if (fields.size() != 4U) return {};
    vectors.push_back(
        {fields[0], parse_word(fields[1]), parse_word(fields[2]),
         fields[3][0] != '0'});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string run(const Vector& vector) {
  std::uint32_t exit_mode = vector.exit_mode;
  std::uint32_t diagnostic_mode = vector.diagnostic_mode;
  RuntimeExitCallback callback =
      vector.callback_present ? &record_callback : nullptr;
  context = {};
  reset_runtime_exit_notice_dependencies();
  auto& hooks = runtime_exit_notice_dependencies();
  hooks.exit_mode = &exit_mode;
  hooks.diagnostic_mode = &diagnostic_mode;
  hooks.report_notice = &record_notice;
  hooks.callback_slot = &callback;
  publish_runtime_exit_notices();
  reset_runtime_exit_notice_dependencies();

  std::string output = vector.name;
  output.push_back(' ');
  output.append(hex8(exit_mode));
  output.push_back(' ');
  output.append(hex8(diagnostic_mode));
  output.push_back(' ');
  output.append(std::to_string(context.notice_count));
  output.push_back(' ');
  output.append(hex8(context.notices[0]));
  output.push_back(' ');
  output.append(hex8(context.notices[1]));
  output.push_back(' ');
  output.append(std::to_string(context.callback_count));
  output.push_back(' ');
  output.push_back(vector.callback_present ? '1' : '0');
  return output;
}

}  // namespace runtime_exit_notice_test_support
