#pragma once

#include <caocao/native/exception_catch_dispatch.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_catch_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t copy_present = 0U;
  std::uint32_t unwind_frame_present = 0U;
  std::uint32_t handler_result = 0U;
  std::uint32_t handler_state = 0U;
  std::uint32_t chain_next = 0U;
  std::uint32_t chain_end = 0U;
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
    std::array<std::string, 7> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    vectors.push_back({fields[0], parse_word(fields[1]), parse_word(fields[2]),
                       parse_word(fields[3]), parse_word(fields[4]),
                       parse_word(fields[5]), parse_word(fields[6])});
  }
  return vectors;
}

inline std::string trace;

inline void __cdecl copy_object(
    void* record, void* frame, const void* handler, const void* descriptor) {
  trace += "copy:" + std::string(record != nullptr ? "R" : "0") +
           (frame != nullptr ? "F" : "0") +
           (handler != nullptr ? "H" : "0") +
           (descriptor != nullptr ? "D" : "0") + ";";
}

inline void __stdcall unwind_frame(void* frame, void* record) {
  trace += "unwind:" + std::string(frame != nullptr ? "F" : "0") +
           (record != nullptr ? "R" : "0") + ";";
}

inline void __cdecl cleanup_chain(
    void* frame, void* state, const void* table, std::int32_t start) {
  trace += "cleanup:" + std::string(frame != nullptr ? "F" : "0") +
           (state != nullptr ? "S" : "0") +
           (table != nullptr ? "T" : "0") + ":" + std::to_string(start) + ";";
}

inline std::uint32_t handler_result = 0U;

inline std::uint32_t __cdecl run_handler(
    void* record, void* frame, void* catch_type, void* table, void* callback,
    std::uint32_t state, std::int32_t call_type) {
  trace += "handler:" + std::string(record != nullptr ? "R" : "0") +
           (frame != nullptr ? "F" : "0") +
           (catch_type != nullptr ? "C" : "0") +
           (table != nullptr ? "T" : "0") +
           (callback != nullptr ? "B" : "0") + ":" +
           std::to_string(state) + ":" + std::to_string(call_type) + ";";
  return handler_result;
}

inline void __stdcall resume(void* continuation, void* registration) {
  std::ostringstream address;
  address << std::hex << std::nouppercase << std::setfill('0')
          << std::setw(8) << reinterpret_cast<std::uintptr_t>(continuation);
  trace += "resume:" + address.str() + ":" +
           (registration != nullptr ? "F" : "0") + ";";
}

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint32_t, 8> frame{};
  std::array<std::uint32_t, 8> record{};
  std::array<std::uint32_t, 8> catch_type{};
  std::array<std::uint32_t, 8> unwind_data{};
  std::array<std::uint32_t, 8> table{};
  std::array<std::uint32_t, 8> handler{};
  std::array<std::uint32_t, 8> descriptor{};
  std::array<std::int32_t, 2> entry{static_cast<std::int32_t>(vector.chain_next),
                                    static_cast<std::int32_t>(vector.chain_end)};
  handler[3] = 0x11111111U;
  trace.clear();
  handler_result = vector.handler_result;
  caocao::native::exception_catch_dispatch_dependencies() = {
      &copy_object, &unwind_frame, &cleanup_chain, &run_handler, &resume};
  caocao::native::dispatch_exception_catch(
      record.data(), frame.data(), catch_type.data(), unwind_data.data(),
      table.data(), handler.data(),
      vector.copy_present != 0U ? descriptor.data() : nullptr, entry.data(),
      vector.handler_state,
      vector.unwind_frame_present != 0U ? frame.data() + 1 : nullptr);
  caocao::native::reset_exception_catch_dispatch_dependencies();
  std::ostringstream output;
  output << "name=" << vector.name << " index=" << std::hex << std::nouppercase
         << std::setfill('0') << std::setw(8) << frame[2] << " trace=" << trace;
  return output.str();
}

}  // namespace exception_catch_dispatch_test_support
