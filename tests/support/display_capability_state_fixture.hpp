#pragma once

#include <caocao/native/display_capability_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace display_capability_state_test_support {

constexpr std::uintptr_t kCapabilities = 0x004BCBF8U;
constexpr std::uintptr_t kSelectedCandidate = 0x004BCBC0U;
constexpr std::uintptr_t kFormatResults = 0x004BCBD0U;
constexpr std::uintptr_t kInstalledCallbackResult = 0x004BCBC8U;
constexpr std::uintptr_t kFirstCallbackSlot = 0x004BCBF0U;
constexpr std::uintptr_t kClearStateDword1 = 0x004BCBECU;
constexpr std::uintptr_t kClearStateDword2 = 0x004BCBF4U;

struct Vector {
  std::string name;
  std::uint32_t rebuild_first;
  std::uint32_t rebuild_second;
  std::uint32_t secondary;
  std::uint32_t tertiary;
  std::array<std::uint32_t, 26> formats;
  std::uint32_t selected_source;
  std::uint32_t previous_callback;
  std::uint32_t finalize;
};

struct Context {
  const Vector* vector = nullptr;
  std::map<std::uintptr_t, std::uint32_t> dwords;
  std::map<std::uintptr_t, std::uint8_t> bytes;
  std::string trace;
  std::uint32_t rebuild_calls = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::uint32_t hex_value(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(start, separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() != 34U) return {};
    Vector vector{};
    vector.name = fields[0];
    vector.rebuild_first = hex_value(fields[1]);
    vector.rebuild_second = hex_value(fields[2]);
    vector.secondary = hex_value(fields[3]);
    vector.tertiary = hex_value(fields[4]);
    for (std::size_t index = 0; index < vector.formats.size(); ++index) {
      vector.formats[index] = hex_value(fields[5U + index]);
    }
    vector.selected_source = hex_value(fields[31]);
    vector.previous_callback = hex_value(fields[32]);
    vector.finalize = hex_value(fields[33]);
    result.push_back(vector);
  }
  return result;
}

inline std::uint32_t __cdecl load_u32(std::uintptr_t address) noexcept {
  return context().dwords[address];
}

inline void __cdecl store_u32(
    std::uintptr_t address, std::uint32_t value) noexcept {
  context().dwords[address] = value;
}

inline std::uint8_t __cdecl load_u8(std::uintptr_t address) noexcept {
  return context().bytes[address];
}

inline void __cdecl store_u8(
    std::uintptr_t address, std::uint8_t value) noexcept {
  context().bytes[address] = value;
}

inline std::uint32_t __cdecl rebuild_surfaces() noexcept {
  auto& current = context();
  const auto value = current.rebuild_calls++ == 0U
                         ? current.vector->rebuild_first
                         : current.vector->rebuild_second;
  current.trace += "rebuild=" + hex32(value) + ';';
  return value;
}

inline void __cdecl initialize_format_state() noexcept {
  context().trace += "initialize-format;";
}

inline std::uint32_t __cdecl query_secondary_support() noexcept {
  context().trace += "secondary=" + hex32(context().vector->secondary) + ';';
  return context().vector->secondary;
}

inline std::uint32_t __cdecl query_tertiary_support() noexcept {
  context().trace += "tertiary=" + hex32(context().vector->tertiary) + ';';
  return context().vector->tertiary;
}

inline std::uint32_t __cdecl query_format(std::uint32_t index) noexcept {
  const auto value = context().vector->formats[index - 1U];
  context().trace += "format=" + hex32(index) + ':' + hex32(value) + ';';
  return value;
}

inline std::uint32_t __cdecl select_default_format() noexcept {
  const auto value = context().vector->selected_source;
  context().trace += "source=" + hex32(value) + ';';
  return value;
}

inline std::uint32_t __cdecl install_callback(
    std::uint32_t callback_address) noexcept {
  const auto value = context().vector->previous_callback;
  context().trace += "install=" + hex32(callback_address) + ':' +
                     hex32(value) + ';';
  return value;
}

inline std::uint32_t __cdecl finalize_callback(
    std::uint32_t callback_address) noexcept {
  const auto value = context().vector->finalize;
  context().trace += "finalize=" + hex32(callback_address) + ':' +
                     hex32(value) + ';';
  return value;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.dwords.clear();
  current.bytes.clear();
  current.trace.clear();
  current.rebuild_calls = 0;
  display_capability_state_dependencies() = {
      &rebuild_surfaces,
      &initialize_format_state,
      &query_secondary_support,
      &query_tertiary_support,
      &query_format,
      &select_default_format,
      &install_callback,
      &finalize_callback,
      &load_u32,
      &store_u32,
      &load_u8,
      &store_u8,
  };
  const auto result = initialize_display_capabilities();
  reset_display_capability_state_dependencies();

  std::string results;
  for (std::uint32_t index = 0U; index <= 26U; ++index) {
    results += hex32(current.bytes[kFormatResults + index]).substr(6);
  }
  return vector.name + '|' + current.trace + "return=" + hex32(result) +
         ";state=caps=" + hex32(current.dwords[kCapabilities]) +
         ";selected=" + hex32(current.dwords[kSelectedCandidate]) +
         ";results=" + results +
         ";callback_result=" + hex32(current.dwords[kInstalledCallbackResult]) +
         ";callback_slot=" + hex32(current.dwords[kFirstCallbackSlot]) +
         ";clear1=" + hex32(current.dwords[kClearStateDword1]) +
         ";clear2=" + hex32(current.dwords[kClearStateDword2]) + ';';
}

}  // namespace display_capability_state_test_support
