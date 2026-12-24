#pragma once

#include <caocao/native/exception_handler_cleanup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_handler_cleanup_test_support {

struct Vector {
  std::string name;
  std::uint32_t callback_result = 0U;
  std::uint32_t saved_frame_word = 0U;
  std::uint32_t state_seed = 0U;
  std::int32_t call_type = 0;
};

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
    std::array<std::string, 5> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    vectors.push_back({fields[0], parse_word(fields[1]), parse_word(fields[2]),
                       parse_word(fields[3]),
                       static_cast<std::int32_t>(parse_word(fields[4]))});
  }
  return vectors;
}

inline std::uint32_t callback_result = 0U;
inline std::uint32_t callback_count = 0U;

inline std::uint32_t __cdecl callback_entry() noexcept {
  ++callback_count;
  return callback_result;
}

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint32_t, 9> frame_storage{};
  auto* const frame = frame_storage.data() + 1;
  frame[-1] = vector.saved_frame_word;
  std::array<std::uint32_t, 8> exception_record{};
  caocao::native::reset_exception_handler_globals();
  const auto saved_globals =
      caocao::native::exception_handler_globals_snapshot();
  callback_result = vector.callback_result;
  callback_count = 0U;
  const auto result = caocao::native::run_exception_handler_cleanup(
      exception_record.data(), frame, nullptr, frame, &callback_entry,
      vector.state_seed, vector.call_type);
  const auto final_globals =
      caocao::native::exception_handler_globals_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << std::hex << std::nouppercase
         << std::setfill('0') << std::setw(8) << result << " calls="
         << callback_count << " frame=" << std::setw(8) << frame[-1]
         << " globals="
         << (final_globals.exception_record == saved_globals.exception_record &&
                     final_globals.catch_type == saved_globals.catch_type
                 ? "RESTORED"
                 : "CHANGED");
  return output.str();
}

}  // namespace exception_handler_cleanup_test_support
