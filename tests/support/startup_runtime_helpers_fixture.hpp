#pragma once

#include <caocao/native/startup_runtime_helpers.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_runtime_helpers_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t arg0{0};
  std::uint32_t arg1{0};
  std::uint32_t arg2{0};
  std::uint32_t arg3{0};
  std::uint32_t arg4{0};
  std::uint32_t flag{0};
  std::uint32_t code{0};
  std::uint32_t target_result{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_hex(field(line, 6)),
        parse_hex(field(line, 7)), parse_hex(field(line, 8)),
        parse_hex(field(line, 9))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;

inline std::uint32_t __stdcall get_current_directory(
    std::uint32_t capacity, char* buffer) noexcept {
  std::fill_n(buffer, capacity, static_cast<char>(0xCC));
  if (capacity != 0U) buffer[0] = static_cast<char>(current->arg0);
  events += "cwd:" + hex32(capacity) + ':' + hex32(current->arg0 & 0xFFU) +
            ';';
  return current->arg1;
}

inline void __cdecl draw_masked(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask) noexcept {
  events += "draw:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
            hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
            hex32(static_cast<std::uint32_t>(height)) + ':' +
            hex32(static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(mask))) + ';';
}

inline std::uint32_t __cdecl read_global_u32(
    const void* address) noexcept {
  (void)address;
  return current->flag;
}

inline std::uint32_t __cdecl abort_482770() noexcept {
  events += "abort:00482770:" + hex32(current->target_result) + ';';
  return current->target_result;
}

inline std::uint32_t __cdecl terminate_483e80() noexcept {
  events += "terminate:00483e80:" + hex32(current->target_result) + ';';
  return current->target_result;
}

inline void install_dependencies() {
  caocao::native::startup_runtime_helper_dependencies() = {
      &get_current_directory,
      &draw_masked,
      &read_global_u32,
      &abort_482770,
      &terminate_483e80,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();
  std::uint32_t result = 0;
  switch (vector.function) {
    case 0x004805A0U:
      events += "entry:cwd;";
      result = caocao::native::current_drive_from_directory_4805a0();
      break;
    case 0x004806BDU:
      events += "entry:draw:" + hex32(vector.flag) + ';';
      caocao::native::guarded_masked_draw_4806bd(
          static_cast<std::int32_t>(vector.arg0),
          static_cast<std::int32_t>(vector.arg1), vector.arg2,
          static_cast<std::int32_t>(vector.arg3),
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(vector.arg4)));
      break;
    case 0x00482230U: {
      events += "entry:dispatch:" + hex32(vector.code) + ';';
      std::array<std::uint32_t, 8> record{};
      record[0] = vector.code;
      const void* pointer = record.data();
      result = caocao::native::dispatch_exception_or_abort_482230(&pointer);
      break;
    }
    case 0x004827DEU:
      events += "entry:abort-wrapper;";
      result = caocao::native::abort_via_483e80_4827de();
      break;
    default:
      events += "invalid;";
      break;
  }
  caocao::native::reset_startup_runtime_helper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace startup_runtime_helpers_test_support
