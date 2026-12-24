#pragma once

#include <caocao/native/exception_translation.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_translation_test_support {

struct Vector {
  std::string name;
  std::string invoke_mode;
  std::uint32_t exception_code = 0U;
  std::uint32_t caller_context = 0U;
  std::uint32_t table_marker = 0U;
  std::uint32_t frame_marker = 0U;
  std::uint32_t handler_marker = 0U;
  std::uint32_t unwind_marker = 0U;
  std::uint32_t callback_result = 0U;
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
    std::array<std::string, 9> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    Vector vector{};
    vector.name = fields[0];
    vector.invoke_mode = fields[1];
    vector.exception_code = parse_word(fields[2]);
    vector.caller_context = parse_word(fields[3]);
    vector.table_marker = parse_word(fields[4]);
    vector.frame_marker = parse_word(fields[5]);
    vector.handler_marker = parse_word(fields[6]);
    vector.unwind_marker = parse_word(fields[7]);
    vector.callback_result = parse_word(fields[8]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string trace;
inline caocao::native::RangedRecordTable* expected_table = nullptr;
inline void* expected_frame = nullptr;
inline void* expected_handler = nullptr;
inline void* expected_unwind = nullptr;
inline std::uint32_t callback_result = 0U;

inline std::uint32_t __cdecl callback(
    std::uint32_t exception_code, caocao::native::ExceptionTranslationFrame* frame) {
  trace += "callback:" + std::to_string(exception_code) + ':' +
           (frame->exception_code_pointer != nullptr ? "R" : "0") + ':' +
           std::to_string(frame->caller_context) + ':' +
           (frame->dispatch_table == expected_table ? "T" : "0") + ':' +
           (frame->exception_object == expected_frame ? "F" : "0") + ':' +
           (frame->continuation == expected_handler ? "H" : "0") + ':' +
           (frame->frame_parameter == expected_unwind ? "U" : "0") + ':' +
           (reinterpret_cast<std::uintptr_t>(frame->fixed_continuation) ==
                    0x00480DAAU
                ? "C"
                : "0") +
           ';';
  return callback_result;
}

inline std::uint32_t __cdecl invoke_failure(
    caocao::native::ExceptionCatchTranslationEntry,
    std::uint32_t,
    caocao::native::ExceptionTranslationFrame*) {
  trace += "invoke-failure;";
  return 1U;
}

inline std::string run(const Vector& vector) {
  std::uint32_t exception_code = vector.exception_code;
  std::array<std::uint8_t, 0x40> table{};
  std::array<std::uint8_t, 0x40> frame{};
  std::array<std::uint8_t, 0x40> handler{};
  std::array<std::uint8_t, 0x40> unwind{};
  auto* const table_pointer =
      reinterpret_cast<caocao::native::RangedRecordTable*>(table.data());
  expected_table = table_pointer;
  expected_frame = frame.data();
  expected_handler = handler.data();
  expected_unwind = unwind.data();
  callback_result = vector.callback_result;
  trace.clear();

  caocao::native::ExceptionCatchTranslationEntry slot = &callback;
  auto& dependencies = caocao::native::exception_translation_dependencies();
  caocao::native::reset_exception_translation_dependencies();
  dependencies.callback_slot = &slot;
  if (vector.invoke_mode == "failure") {
    dependencies.invoke = &invoke_failure;
  }
  const auto result = caocao::native::dispatch_exception_translation(
      &exception_code, frame.data(), vector.caller_context, 0x55555555U,
      table_pointer, handler.data(), unwind.data());
  caocao::native::reset_exception_translation_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << std::hex
         << std::nouppercase << std::setfill('0') << std::setw(8) << result
         << " trace=" << trace;
  return output.str();
}

}  // namespace exception_translation_test_support
