#pragma once

#include <caocao/native/configuration_block_access.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace configuration_block_access_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t selector{0};
  std::uint8_t value{0};
  std::uint32_t existing{0};
  std::uint8_t read_value{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::uint32_t holder{0};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string byte_text(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xffU);
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(
          start, separator == std::string::npos ? std::string::npos
                                                : separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() != 6U) return {};
    result.push_back({fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
                      static_cast<std::uint8_t>(parse_hex(fields[3])),
                      parse_hex(fields[4]),
                      static_cast<std::uint8_t>(parse_hex(fields[5]))});
  }
  return result;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline void* __fastcall init_holder(void* holder) noexcept {
  event("init");
  auto* const words = static_cast<std::uint32_t*>(holder);
  words[0] = 0U;
  context().holder = reinterpret_cast<std::uintptr_t>(holder);
  return holder;
}

inline std::uint32_t __fastcall open_existing(
    void*, void*, const char* filename, std::uint16_t mode) noexcept {
  event(std::string("open:name=") + filename + ":mode=" + fixed(mode));
  return context().vector->existing;
}

inline const char* __cdecl current_directory_path(
    const char* filename) noexcept {
  event(std::string("path:name=") + filename);
  return "C:\\fixture\\SVCMN.E5S";
}

inline std::uint32_t __fastcall open_or_create(
    void*, void*, const char*) noexcept {
  event("create");
  return 1U;
}

inline std::uint32_t __fastcall write_at(
    void*, void*, std::int32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  const auto* const data = static_cast<const std::uint8_t*>(buffer);
  std::uint32_t sum = 0U;
  for (std::uint32_t index = 0; index < bytes; ++index) {
    sum = (sum + data[index]) & 0xffU;
  }
  event("write:offset=" + fixed(static_cast<std::uint32_t>(offset)) +
        ":length=" + fixed(bytes) + ":sum=" + byte_text(sum) +
        ":content=" + byte_text(bytes == 0U ? 0U : data[0]));
  return bytes;
}

inline std::uint32_t __fastcall read_at(
    void*, void*, std::int32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  event("read:index=" + fixed(static_cast<std::uint32_t>(offset)) +
        ":length=" + fixed(bytes));
  if (bytes != 0U) {
    static_cast<std::uint8_t*>(buffer)[0] = context().vector->read_value;
    return 1U;
  }
  return 0U;
}

inline std::uint32_t __fastcall close_handle(void*, void*) noexcept {
  event("close");
  return 1U;
}

inline std::uint32_t __fastcall release_handle(void*, void*) noexcept {
  event("release");
  return 1U;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.holder = 0U;
  ctx.events.clear();
  reset_configuration_block_access_dependencies();
  auto& deps = configuration_block_access_dependencies();
  deps.init_holder = &init_holder;
  deps.open_existing = &open_existing;
  deps.current_directory_path = &current_directory_path;
  deps.open_or_create = &open_or_create;
  deps.write_at = &write_at;
  deps.read_at = &read_at;
  deps.close_handle = &close_handle;
  deps.release_handle = &release_handle;
  deps.resource_name = "SVCMN.E5S";

  std::uint32_t output = 0U;
  if (vector.function == 0x0041A1B0U) {
    write_configuration_block_41a1b0(vector.selector, vector.value);
  } else if (vector.function == 0x0041A284U) {
    output = read_configuration_block_41a284(vector.selector);
  } else {
    reset_configuration_block_access_dependencies();
    return "unsupported-function";
  }
  reset_configuration_block_access_dependencies();
  return ctx.events + "output=" + byte_text(output);
}

}  // namespace configuration_block_access_test_support
