#pragma once

#include <caocao/native/action_data_loading.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_data_loading_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation{};
  std::uint32_t load_success{};
  std::uint32_t index{};
  std::uint32_t variant{};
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
    std::array<std::string, 5> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x8000> source{};
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& value) { trace += value + ';'; }

inline std::uint32_t source_offset(const std::uint8_t* pointer) {
  return static_cast<std::uint32_t>(pointer - source.data());
}

inline std::uint8_t* decode(
    std::uint8_t* record, std::uint16_t selector,
    const std::uint8_t* source_pointer, std::int32_t variant) noexcept {
  event("decode=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":" + hex8(selector) +
      ":" + hex8(source_offset(source_pointer)) + ":" +
      hex8(static_cast<std::uint32_t>(variant)));
  return const_cast<std::uint8_t*>(source_pointer + 0x20U);
}

inline const void* load_resource(
    const void* resource_name, std::int32_t mode) noexcept {
  event("load=" + hex8(static_cast<std::uint32_t>(mode)) + ":" +
        hex8(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(resource_name))));
  return current->load_success != 0U ? source.data() : nullptr;
}

inline const std::uint8_t* parse_header(
    void* record, const std::uint8_t* source_pointer) noexcept {
  event("parse=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":" +
      hex8(source_offset(source_pointer)));
  return source_pointer + 0x19U;
}

inline const std::uint8_t* copy_prefix(
    void* record, const std::uint8_t* source_pointer) noexcept {
  event("copy=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":" +
      hex8(source_offset(source_pointer)));
  return source_pointer + 0x1BU;
}

inline std::uint8_t* copy_blocks(
    void* record, const std::uint8_t* source_pointer) noexcept {
  event("blocks=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":" +
      hex8(source_offset(source_pointer)));
  return const_cast<std::uint8_t*>(source_pointer + 0x3CU);
}

inline std::uint8_t* decode_header(
    void* record, const std::uint8_t* source_pointer) noexcept {
  event("header=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":" +
      hex8(source_offset(source_pointer)));
  return const_cast<std::uint8_t*>(source_pointer + 0x24U);
}

inline std::uint8_t* decode_body(
    void* record, const std::uint8_t* source_pointer) noexcept {
  event("body=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":" +
      hex8(source_offset(source_pointer)));
  return const_cast<std::uint8_t*>(source_pointer + 0x46U);
}

inline std::uint32_t __fastcall initialize_resource(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  event("init=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))));
  return 1U;
}

inline caocao::native::ActionDataLoadingDependencies dependencies() {
  return {&decode, &load_resource, &parse_header, &copy_prefix,
          &copy_blocks, &decode_header, &decode_body, &initialize_resource};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::source.fill(0x5AU);
  detail::trace.clear();
  const auto hooks = detail::dependencies();
  switch (vector.operation) {
    case 0x0041B606U:
      caocao::native::load_action_record_41b606_with_dependencies(
          detail::source.data(), static_cast<std::int32_t>(vector.index),
          static_cast<std::int32_t>(vector.variant), hooks);
      break;
    case 0x0041B6CFU:
      caocao::native::load_condition_records_41b6cf_with_dependencies(hooks);
      break;
    case 0x0041B72FU:
      caocao::native::load_class_records_41b72f_with_dependencies(hooks);
      break;
    case 0x0041B666U:
      caocao::native::load_unit_records_41b666_with_dependencies(hooks);
      break;
    case 0x0041B78FU:
      caocao::native::load_block_records_41b78f_with_dependencies(hooks);
      break;
    case 0x0041B7EFU:
      caocao::native::load_header_records_41b7ef_with_dependencies(hooks);
      break;
    case 0x0041B84FU:
      caocao::native::load_body_records_41b84f_with_dependencies(hooks);
      break;
    case 0x0041B639U:
      caocao::native::load_action_tables_41b639_with_dependencies(hooks);
      break;
    default:
      break;
  }
  detail::current = nullptr;
  return "name=" + vector.name + " result=void events=" + detail::trace;
}

}  // namespace action_data_loading_test_support
