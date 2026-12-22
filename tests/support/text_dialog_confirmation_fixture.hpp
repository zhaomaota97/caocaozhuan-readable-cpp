#pragma once

#include <caocao/native/text_dialog_confirmation.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_dialog_confirmation_test_support {

constexpr std::uint32_t kObjectLabel = 0x53000000U;

struct Vector {
  std::string name;
  std::uint32_t gate_result{0};
  std::int32_t mode{0};
  std::uint32_t value{0};
  std::uint32_t window{0};
  std::uint32_t zero_result{0};
  std::uint32_t nonzero_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* object{nullptr};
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

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto separator = line.find('\t', start);
    fields.push_back(line.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start));
    if (separator == std::string::npos) return fields;
    start = separator + 1;
  }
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
    const auto fields = split_tabs(line);
    if (fields.size() != 7U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]),
        static_cast<std::int32_t>(parse_hex(fields[2])),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]),
    });
  }
  return result;
}

inline std::uint32_t object_label(const void* object) {
  return object == context().object
             ? kObjectLabel
             : static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(object));
}

inline std::uint32_t __fastcall gate(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "gate:object=" + fixed(object_label(object)) +
      ":value=" + fixed(value) + ';';
  return context().vector->gate_result;
}

inline void __fastcall sound(void* object, void*) noexcept {
  context().events += "sound:object=" + fixed(object_label(object)) + ';';
}

inline std::uint32_t __fastcall confirm_zero(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "confirm-zero:object=" + fixed(object_label(object)) +
      ":value=" + fixed(value) + ';';
  return context().vector->zero_result;
}

inline std::uint32_t __fastcall confirm_nonzero(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "confirm-nonzero:object=" +
      fixed(object_label(object)) + ":value=" + fixed(value) + ';';
  return context().vector->nonzero_result;
}

inline std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  context().events += "end:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":result=" +
      fixed(static_cast<std::uint32_t>(result)) + ';';
  return 1;
}

inline std::string run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.object = nullptr;
  ctx.events.clear();

  std::array<std::uint8_t, 0x280> object{};
  ctx.object = object.data();
  *reinterpret_cast<void**>(object.data() + 0x0CU) =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window));
  *reinterpret_cast<std::int32_t*>(object.data() + 0x26CU) = vector.mode;

  using namespace caocao::native;
  text_dialog_confirmation_dependencies() = {
      &gate, &sound, &confirm_zero, &confirm_nonzero, &end_dialog,
  };
  confirm_text_dialog_41ac86(object.data(), nullptr, vector.value);
  reset_text_dialog_confirmation_dependencies();
  return ctx.events;
}

}  // namespace text_dialog_confirmation_test_support
