#pragma once

#include <caocao/native/exception_catch_copy.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_catch_copy_test_support {

struct Vector {
  std::string name;
  std::uint32_t handler_flags = 0U;
  std::uint32_t type_present = 0U;
  std::uint32_t destination_offset = 0U;
  std::uint32_t copy_flags = 0U;
  std::uint32_t size = 0U;
  std::uint32_t copy_function_present = 0U;
  std::uint32_t source_value = 0U;
  std::uint32_t marker = 0U;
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
    vectors.push_back({fields[0], parse_word(fields[1]), parse_word(fields[2]),
                       parse_word(fields[3]), parse_word(fields[4]),
                       parse_word(fields[5]), parse_word(fields[6]),
                       parse_word(fields[7]), parse_word(fields[8])});
  }
  return vectors;
}

#if defined(_M_IX86)
__declspec(naked) inline void __cdecl copy_constructor() noexcept {
  __asm {
    mov edx, 24h
    mov dword ptr [ecx], edx
    ret 4
  }
}
#else
inline void __cdecl copy_constructor() noexcept {}
#endif

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint8_t, 0x100> frame{};
  alignas(16) std::array<std::uint8_t, 0x80> record{};
  alignas(16) std::array<std::uint8_t, 0x40> source{};
  alignas(16) caocao::native::ExceptionCatchTypeDescriptor type{};
  caocao::native::ExceptionCatchHandlerDescriptor handler{};
  caocao::native::ExceptionCatchCopyDescriptor copy{};
  const auto source_pointer = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source.data()));
  std::memcpy(record.data() + 0x18, &source_pointer, sizeof(source_pointer));
  std::memcpy(source.data(), &vector.source_value, sizeof(vector.source_value));
  type.active = vector.type_present != 0U ? 1U : 0U;
  handler.flags = vector.handler_flags;
  handler.type_descriptor = &type;
  handler.destination_offset = vector.destination_offset;
  copy.flags = vector.copy_flags;
  copy.adjustment[0] = 0U;
  copy.adjustment[1] = 0xFFFFFFFFU;
  copy.adjustment[2] = 0U;
  copy.size = vector.size;
  copy.copy_function = vector.copy_function_present != 0U
                           ? reinterpret_cast<void*>(
                                 reinterpret_cast<std::uintptr_t>(
                                     &copy_constructor))
                           : nullptr;
  caocao::native::copy_exception_catch_object(record.data(), frame.data(),
                                               &handler, &copy);
  std::uint32_t destination = 0U;
  if (vector.destination_offset != 0U &&
      vector.destination_offset + 0x0CU + sizeof(destination) <= frame.size()) {
    std::memcpy(&destination,
                frame.data() + vector.destination_offset + 0x0CU,
                sizeof(destination));
  }
  std::ostringstream output;
  output << "name=" << vector.name << " dest=";
  if ((vector.handler_flags & 8U) != 0U) {
    output << "ADJUSTED";
  } else {
    output << std::hex << std::nouppercase << std::setfill('0')
           << std::setw(8) << destination;
  }
  output << " pointer="
         << (destination == source_pointer ? "SOURCE" : "OTHER");
  return output.str();
}

}  // namespace exception_catch_copy_test_support
