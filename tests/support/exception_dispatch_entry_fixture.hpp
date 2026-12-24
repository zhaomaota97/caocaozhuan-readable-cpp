#pragma once

#include <caocao/native/exception_dispatch_entry.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_dispatch_entry_test_support {

struct Vector {
  std::string name;
  std::uint32_t metadata_version = 0U;
  std::uint32_t metadata_second = 0U;
  std::uint32_t metadata_fourth = 0U;
  std::uint32_t record_flags = 0U;
  std::uint32_t record_code = 0U;
  std::uint32_t information_zero = 0U;
  std::uint32_t information_two = 0U;
  std::uint32_t catch_object_present = 0U;
  std::uint32_t nested_handler_present = 0U;
  std::uint32_t nested_result = 0U;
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
    std::array<std::string, 11> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    Vector vector{};
    vector.name = fields[0];
    for (std::size_t index = 0; index < 10U; ++index) {
      const auto value = parse_word(fields[index + 1U]);
      switch (index) {
        case 0: vector.metadata_version = value; break;
        case 1: vector.metadata_second = value; break;
        case 2: vector.metadata_fourth = value; break;
        case 3: vector.record_flags = value; break;
        case 4: vector.record_code = value; break;
        case 5: vector.information_zero = value; break;
        case 6: vector.information_two = value; break;
        case 7: vector.catch_object_present = value; break;
        case 8: vector.nested_handler_present = value; break;
        case 9: vector.nested_result = value; break;
      }
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string trace;
inline std::uint32_t nested_result = 0U;

inline void __cdecl terminate() {
  trace += "terminate;";
}

inline void __cdecl dispatch_cpp(
    void*, void*, uintptr_t, uintptr_t, std::uint32_t*, std::uint32_t flag,
    void*, void*) {
  trace += "cpp:" + std::to_string(flag) + ";";
}

inline void __cdecl cleanup_chain(
    void* frame, uintptr_t state, std::uint32_t*, std::int32_t stop) {
  trace += "cleanup:" + std::string(frame != nullptr ? "F" : "0") +
           (state != 0U ? "S" : "0") + ":" + std::to_string(stop) + ";";
}

inline std::uint32_t __cdecl nested_handler(
    void*, void*, uintptr_t, uintptr_t, std::uint32_t*, void*, void*,
    std::uint32_t) {
  trace += "nested;";
  return nested_result;
}

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint8_t, 0x40> record{};
  std::array<std::uint32_t, 4> metadata{vector.metadata_version,
                                        vector.metadata_second, 0U,
                                        vector.metadata_fourth};
  std::array<std::uint32_t, 4> frame{};
  std::uint32_t catch_object = 0U;
  std::array<std::uint32_t, 8> handler_data{};
  handler_data[2] = vector.nested_handler_present != 0U
                        ? static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(
                                  &nested_handler))
                        : 0U;
  const auto metadata_address = metadata.data();
  std::memcpy(record.data(), &vector.record_code, sizeof(vector.record_code));
  std::memcpy(record.data() + 4, &vector.record_flags,
              sizeof(vector.record_flags));
  std::memcpy(record.data() + 0x14, &vector.information_zero,
              sizeof(vector.information_zero));
  const auto information_two_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(handler_data.data()));
  std::memcpy(record.data() + 0x1c, &information_two_address,
              sizeof(information_two_address));
  (void)metadata_address;
  trace.clear();
  nested_result = vector.nested_result;
  caocao::native::exception_dispatch_entry_dependencies() = {
      &terminate, &dispatch_cpp, &cleanup_chain};
  const auto result = caocao::native::dispatch_exception_entry(
      record.data(), frame.data(), 0x11111111U, 0x22222222U, metadata.data(),
      vector.catch_object_present != 0U ? &catch_object : nullptr,
      frame.data(), 0x33333333U);
  caocao::native::reset_exception_dispatch_entry_dependencies();
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << std::hex
         << std::nouppercase << std::setfill('0') << std::setw(8) << result
         << " trace=" << trace;
  return output.str();
}

}  // namespace exception_dispatch_entry_test_support
