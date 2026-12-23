#pragma once

#include <caocao/native/logo_resource_mode.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace logo_resource_mode_test_support {

struct Vector {
  std::string name;
  std::uint32_t initial{};
  std::uint32_t requested{};
  std::uint32_t update{};
  std::uint32_t configuration{};
  std::uint32_t block_result{};
  std::uint32_t read_result{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 8> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* holder = nullptr;
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2) << (value & 0xffU);
  return output.str();
}

inline std::string yes(bool value) { return value ? "1" : "0"; }
inline void event(const std::string& value) { trace += value + ';'; }

inline void* clear_holder(void* object) noexcept {
  holder = object;
  std::uint32_t zero = 0;
  std::memcpy(object, &zero, sizeof(zero));
  event("clear");
  return object;
}

inline bool read_resource(void* object, const char* path) noexcept {
  event("read=" + yes(object == holder) + ':' + path);
  return current->read_result != 0U;
}

inline std::uint32_t locate_block(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  event("block=" + yes(reinterpret_cast<std::uintptr_t>(object) ==
                        static_cast<std::uintptr_t>(0x004AEB50U)) + ':' +
        hex8(offset) + ':' + hex8(first_index) + ':' + hex8(count));
  return current->block_result;
}

inline std::uint32_t decode_resource(
    void* object, std::int32_t index, std::uint8_t* output) noexcept {
  event("decode=" + yes(object == holder) + ':' +
        hex8(static_cast<std::uint32_t>(index)) + ':' +
        yes(reinterpret_cast<std::uintptr_t>(output) ==
            static_cast<std::uintptr_t>(current->block_result)));
  return 1;
}

inline std::uint32_t close_holder(void* object) noexcept {
  event("close=" + yes(object == holder));
  return 1;
}

inline std::uint32_t destroy_holder(void* object) noexcept {
  event("destroy=" + yes(object == holder));
  return 1;
}

inline std::uint8_t __cdecl read_configuration(
    std::uint32_t selector) noexcept {
  event("config-read=" + hex8(selector));
  return static_cast<std::uint8_t>(current->configuration);
}

inline void __cdecl write_configuration(
    std::uint32_t selector, std::uint8_t value) noexcept {
  event("config-write=" + hex8(selector) + ':' + hex2(value));
}

inline caocao::native::LogoResourceModeDependencies dependencies() {
  return {&clear_holder, &read_resource, &locate_block, &decode_resource,
          &close_holder, &destroy_holder, &read_configuration,
          &write_configuration};
}

inline std::string container_hex(
    const std::array<std::uint8_t, 12>& container) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto byte : container) {
    output << std::setw(2) << static_cast<std::uint32_t>(byte);
  }
  return output.str();
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::holder = nullptr;
  detail::trace.clear();
  std::array<std::uint8_t, 12> container{};
  container.fill(0xA5U);
  std::memcpy(container.data() + 4, &vector.initial, sizeof(vector.initial));
  const auto hooks = detail::dependencies();
  const auto result = caocao::native::select_logo_resource_mode_with_hooks(
      container.data() + 4, nullptr, vector.requested,
      static_cast<std::int32_t>(vector.update), hooks);
  detail::current = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex2(result)
         << " events=" << detail::trace << " container="
         << detail::container_hex(container);
  return output.str();
}

}  // namespace logo_resource_mode_test_support
