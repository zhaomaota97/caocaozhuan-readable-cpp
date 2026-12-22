#pragma once

#include <caocao/native/action_option_dialogs.hpp>
#include <caocao/native/dialog_entry.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_option_dialogs_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint8_t mask_bits = 0;
  std::uint8_t initial_bits = 0;
  std::int32_t dialog_1 = 0;
  std::int32_t dialog_2 = 0;
  std::int32_t dialog_3 = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 7U) return {};
    result.push_back({
        fields[0], fields[1],
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        static_cast<std::int32_t>(parse_hex(fields[4])),
        static_cast<std::int32_t>(parse_hex(fields[5])),
        static_cast<std::int32_t>(parse_hex(fields[6])),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xffU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  void* object = nullptr;
  void* wrapper_object = nullptr;
  void* parent = nullptr;
  std::string kind;
  std::string events;
  std::size_t dialog_index = 0U;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  auto& events = context().events;
  if (!events.empty()) events.push_back(';');
  events += text;
}

inline std::int32_t next_dialog_result() noexcept {
  auto& current = context();
  const auto index = current.dialog_index++;
  const std::int32_t values[] = {
      current.vector->dialog_1,
      current.vector->dialog_2,
      current.vector->dialog_3,
  };
  const auto result = index < 3U ? values[index] : -1;
  event("prompt:" + std::to_string(index) + ':' +
        hex32(static_cast<std::uint32_t>(result)));
  return result;
}

inline void* __fastcall construct_layout(void* object, void*) noexcept {
  context().wrapper_object = object;
  context().kind = "layout";
  event(std::string("construct:") + context().kind);
  return object;
}

inline void* __fastcall construct_composite(void* object, void*) noexcept {
  context().wrapper_object = object;
  context().kind = "composite";
  event(std::string("construct:") + context().kind);
  return object;
}

inline void __fastcall set_text(
    void* object, void*, const void* text) noexcept {
  event(std::string("set:") + context().kind + ':' +
        (object == context().wrapper_object ? "" : "bad-object:") +
        static_cast<const char*>(text));
}

inline std::int32_t __fastcall open_dialog_11a(
    void* object, void*, void* parent) noexcept {
  event(std::string("open:11a:") +
        (object == context().wrapper_object ? "object" : "bad-object") + ':' +
        (parent == context().parent ? "parent" : "bad-parent"));
  return context().vector->dialog_1;
}

inline std::int32_t __fastcall open_dialog_f2(
    void* object, void*, void* parent) noexcept {
  event(std::string("open:f2:") +
        (object == context().wrapper_object ? "object" : "bad-object") + ':' +
        (parent == context().parent ? "parent" : "bad-parent"));
  return context().vector->dialog_1;
}

inline void __fastcall destroy_layout(void* object, void*) noexcept {
  event(std::string("destroy:layout:") +
        (object == context().wrapper_object ? "object" : "bad-object"));
}

inline void __fastcall destroy_composite(void* object, void*) noexcept {
  event(std::string("destroy:composite:") +
        (object == context().wrapper_object ? "object" : "bad-object"));
}

inline std::uint32_t __fastcall test_mask(
    void* object, void*, std::uint32_t mask) noexcept {
  const auto byte = static_cast<const std::uint8_t*>(object)[0x0d];
  const auto expected = static_cast<std::uint8_t>(mask);
  return (byte & expected) == expected ? 1U : 0U;
}

inline std::int32_t __cdecl prompt(const void*) noexcept {
  return next_dialog_result();
}

inline void __fastcall mark_sound(
    void* object, void*, std::uint8_t sound) noexcept {
  event(std::string("mark:") +
        (object == context().object ? "object" : "bad-object") + ':' +
        hex8(static_cast<const std::uint8_t*>(object)[4]) + ':' +
        hex8(sound));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.object = nullptr;
  current.wrapper_object = nullptr;
  current.parent = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x51525354U));
  current.kind.clear();
  current.events.clear();
  current.dialog_index = 0U;
  caocao::native::set_dialog_parent(current.parent);

  std::array<std::uint8_t, 0x160> object{};
  current.object = object.data();
  current.wrapper_object = object.data();
  object[0x04] = 0x2a;
  object[0x0d] = vector.initial_bits;

  caocao::native::action_option_text_dialog_dependencies() = {
      &construct_layout,
      &set_text,
      &open_dialog_11a,
      &destroy_layout,
      &construct_composite,
      &open_dialog_f2,
      &destroy_composite,
  };
  caocao::native::action_option_loop_dependencies() = {
      &test_mask,
      &prompt,
      &mark_sound,
  };

  std::int32_t result = 0;
  if (vector.operation == "text11a") {
    result = caocao::native::show_layout_text_dialog(vector.name.c_str());
  } else if (vector.operation == "textf2") {
    result = caocao::native::show_composite_text_dialog(vector.name.c_str());
  } else if (vector.operation == "dialogloop") {
    caocao::native::dispatch_text_dialog_results(object.data(), nullptr);
  } else {
    current.events = "bad-operation";
  }

  caocao::native::reset_action_option_text_dialog_dependencies();
  caocao::native::reset_action_option_loop_dependencies();
  caocao::native::set_dialog_parent(nullptr);
  return "case=" + vector.name + "|result=" +
      hex32(static_cast<std::uint32_t>(result)) + "|bits=" +
      hex8(object[0x0d]) + "|events=" + current.events;
}

}  // namespace action_option_dialogs_test_support
