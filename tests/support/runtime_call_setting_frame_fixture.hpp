#pragma once

#include <caocao/native/exception_context_capture.hpp>
#include <caocao/native/runtime_call_setting_frame.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace runtime_call_setting_frame_test_support {

struct Vector {
  std::string name;
  std::uint32_t callback_value = 0U;
  std::int32_t call_type = 0;
};

struct Result {
  std::uint32_t callback_result = 0U;
  caocao::native::ExceptionContextCapture capture{};
  bool frame_matches = false;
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
    std::string field;
    std::array<std::string, 3> fields{};
    for (auto& value : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
      value = field;
    }
    vectors.push_back({fields[0], parse_word(fields[1]),
                       static_cast<std::int32_t>(parse_word(fields[2]))});
  }
  return vectors;
}

#if defined(_M_IX86)
__declspec(naked) inline std::uint32_t __cdecl read_callback_frame() noexcept {
  __asm {
    mov eax, dword ptr [ebp + 4]
    ret
  }
}
#else
inline std::uint32_t __cdecl read_callback_frame() noexcept {
  return 0U;
}
#endif

inline Result run(const Vector& vector) noexcept {
  alignas(16) std::array<std::uint32_t, 8> frame{};
  frame[4] = vector.callback_value;
  const auto callback = reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(&read_callback_frame));
  const auto callback_result = caocao::native::call_setting_frame_recovered(
      callback, frame.data(), vector.call_type);
  Result result{};
  result.callback_result = callback_result;
  result.capture = caocao::native::exception_context_capture_snapshot();
  result.frame_matches =
      result.capture.frame_pointer ==
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(frame.data()) +
                                 0x0CU);
  return result;
}

inline std::uint32_t expected_selected(std::int32_t call_type) noexcept {
  return call_type == 0x100 ? 2U : static_cast<std::uint32_t>(call_type);
}

inline std::string describe(const Vector& vector, const Result& result) {
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << std::hex << std::nouppercase
         << std::setfill('0') << std::setw(8) << result.callback_result
         << " selected=" << std::setw(8) << result.capture.selected_value
         << " frame=" << (result.frame_matches ? "MATCH" : "MISMATCH");
  return output.str();
}

}  // namespace runtime_call_setting_frame_test_support
