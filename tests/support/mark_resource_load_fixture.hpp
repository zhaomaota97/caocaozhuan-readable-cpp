#pragma once

#include <caocao/native/mark_resource_loading.hpp>

#include <cstdint>
#include <string>

namespace mark_resource_load_test_support {

struct Case {
  std::uint32_t open_result;
  std::uint32_t probe_result;
  std::uint32_t read_result;
  std::uint32_t close_results[3];
};

inline std::string output;
inline std::uint32_t close_results[3] = {};
inline std::size_t close_index = 0U;
inline std::uint32_t open_result = 0U;
inline std::uint32_t probe_result = 0U;
inline std::uint32_t read_result = 0U;

inline void append_hex(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  for (int shift = 28; shift >= 0; shift -= 4) {
    output += digits[(value >> shift) & 0xFU];
  }
}

inline void* __fastcall initialize_handle(
    std::uint32_t* record, void*) noexcept {
  output += record == nullptr ? "initialize:null;" : "initialize;";
  if (record != nullptr) *record = 0U;
  return record;
}

inline std::uint32_t __fastcall open_file(
    std::uint32_t* record, void*, const char* path,
    std::uint16_t mode) noexcept {
  output += "open:";
  output += path == nullptr ? "null" : path;
  output += ":mode=";
  append_hex(mode);
  output += ":was=";
  append_hex(record == nullptr ? 0U : *record);
  output += ';';
  if (record != nullptr) {
    *record = open_result == 0U ? 0U : 0x11223344U;
  }
  return open_result;
}

inline std::uint32_t __fastcall probe_container(
    void* container, void*) noexcept {
  output += container == nullptr ? "probe:null;" : "probe;";
  return probe_result;
}

inline std::uint32_t __fastcall read_at(
    std::uint32_t* record, void*, std::uint32_t offset,
    void* destination, std::uint32_t byte_count) noexcept {
  output += "read:handle=";
  append_hex(record == nullptr ? 0U : *record);
  output += ":offset=";
  append_hex(offset);
  output += ":destination=";
  append_hex(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(destination)));
  output += ":bytes=";
  append_hex(byte_count);
  output += ';';
  return read_result;
}

inline std::uint32_t __fastcall close_handle(
    std::uint32_t* record) noexcept {
  const auto handle = record == nullptr ? 0U : *record;
  const auto result = close_index < 3U
      ? close_results[close_index++]
      : 1U;
  output += "close:handle=";
  append_hex(handle);
  output += ":result=";
  append_hex(result);
  output += ';';
  if (record != nullptr && result != 0U) *record = 0U;
  return result;
}

inline std::uint32_t run(const Case& item) {
  output.clear();
  close_index = 0U;
  open_result = item.open_result;
  probe_result = item.probe_result;
  read_result = item.read_result;
  for (std::size_t index = 0U; index < 3U; ++index) {
    close_results[index] = item.close_results[index];
  }

  auto& hooks = caocao::native::mark_resource_load_dependencies();
  hooks.initialize_handle = &initialize_handle;
  hooks.open_file = &open_file;
  hooks.probe_container = &probe_container;
  hooks.read_at = &read_at;
  hooks.close_handle = &close_handle;
  hooks.container = reinterpret_cast<void*>(0x1234U);
  hooks.resource_name = "MARK.E5";

  return caocao::native::load_mark_resource();
}

}  // namespace mark_resource_load_test_support
