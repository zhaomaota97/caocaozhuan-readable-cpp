#pragma once

#include <caocao/native/text_dialog_dispatch.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_dialog_dispatch_test_support {

constexpr std::uint32_t kTextObject = 0x51000040U;
constexpr std::uint32_t kCompositeObject = 0x51000000U;

struct Vector {
  std::string name;
  std::uint32_t editor_mode{0};
  std::uint32_t fixed_zero{0};
  std::int32_t mode{0};
  std::uint32_t window{0};
  std::uint32_t field_2{0};
  std::uint32_t text{0};
  std::uint32_t confirm_result{0};
  std::int32_t quantity_result{0};
};

struct Output {
  std::string events;
  std::uint32_t result{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* text_object{nullptr};
  const void* composite_object{nullptr};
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
    if (fields.size() != 9U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        static_cast<std::int32_t>(parse_hex(fields[3])),
        parse_hex(fields[4]), parse_hex(fields[5]), parse_hex(fields[6]),
        parse_hex(fields[7]),
        static_cast<std::int32_t>(parse_hex(fields[8])),
    });
  }
  return result;
}

inline std::uint32_t object_label(const void* object) {
  auto& ctx = context();
  if (object == ctx.text_object) return kTextObject;
  if (object == ctx.composite_object) return kCompositeObject;
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object));
}

inline std::uint32_t __cdecl editor_mode() noexcept {
  context().events += "editor=" + fixed(context().vector->editor_mode) + ';';
  return context().vector->editor_mode;
}

inline std::uint32_t __fastcall fixed_state_is_zero(
    const void* object, void*) noexcept {
  context().events += "fixed:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ';';
  return context().vector->fixed_zero;
}

inline std::int32_t __stdcall get_window_rect(
    void* window, void* rectangle) noexcept {
  context().events += "getrect:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  auto* words = static_cast<std::uint32_t*>(rectangle);
  words[0] = 0x11111111U;
  words[1] = 0x22222222U;
  words[2] = 0x33333333U;
  words[3] = 0x44444444U;
  return 1;
}

inline void __cdecl show_fixed(
    void* window, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  context().events += "plain:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":text=" +
      fixed(field_10) + ":field14=" + fixed(field_14) + ":field0c=" +
      fixed(field_0c) + ';';
}

inline std::uint32_t __cdecl confirm_fixed(
    void* window, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  context().events += "confirm:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":text=" +
      fixed(field_10) + ":alternate=" + fixed(field_14) + ":field0c=" +
      fixed(field_0c) + ';';
  return context().vector->confirm_result;
}

inline void* __fastcall construct_text(void* object, void*) noexcept {
  context().text_object = object;
  context().events += "construct-text:object=51000040;";
  return object;
}

inline void* __fastcall construct_composite(void* object, void*) noexcept {
  context().composite_object = object;
  context().events += "construct-composite:object=51000000;";
  return object;
}

inline std::intptr_t __fastcall create_child(
    void* object, void*, void* parent, void* field_24) noexcept {
  context().events += "create:object=" + fixed(object_label(object)) +
      ":parent=" + fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ":field=" +
      fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(field_24))) + ';';
  return 0;
}

inline void __fastcall render_fragment(
    void*, void*, const std::uint8_t* text) noexcept {
  context().events += "render:text=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text))) + ';';
}

inline std::uint32_t __fastcall pump(void* object) noexcept {
  context().events += "pump:object=" + fixed(object_label(object)) + ';';
  return 0;
}

inline void __fastcall destroy_child(void* object) noexcept {
  context().events += "destroy-child:object=" + fixed(object_label(object)) +
      ';';
}

inline std::uint32_t __fastcall destroy_base(void* object, void*) noexcept {
  context().events += "destroy-base:object=" + fixed(object_label(object)) +
      ';';
  return 0;
}

inline std::int32_t __fastcall initialize_quantity(
    void* object, void*, std::uint32_t resource, void* parent,
    const std::uint8_t* text, std::uint32_t flag) noexcept {
  context().events += "quantity:object=" + fixed(object_label(object)) +
      ":resource=" + fixed(resource) + ":window=" +
      fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ":text=" +
      fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(text))) + ":flag=" +
      fixed(flag) + ';';
  return context().vector->quantity_result;
}

inline void __fastcall destroy_members(void* object, void*) noexcept {
  context().events += "destroy-members:object=" + fixed(object_label(object)) +
      ';';
}

inline Output run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.text_object = nullptr;
  ctx.composite_object = nullptr;
  ctx.events.clear();
  using namespace caocao::native;
  text_dialog_dispatch_dependencies() = {
      &editor_mode,
      &fixed_state_is_zero,
      &get_window_rect,
      &show_fixed,
      &confirm_fixed,
      &construct_text,
      &construct_composite,
      &create_child,
      &render_fragment,
      &pump,
      &destroy_child,
      &destroy_base,
      &initialize_quantity,
      &destroy_members,
  };
  const auto result = dispatch_text_dialog_46d9a4(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.field_2,
      reinterpret_cast<const std::uint16_t*>(
          static_cast<std::uintptr_t>(vector.text)),
      vector.mode);
  reset_text_dialog_dispatch_dependencies();
  return {ctx.events, result};
}

}  // namespace text_dialog_dispatch_test_support
