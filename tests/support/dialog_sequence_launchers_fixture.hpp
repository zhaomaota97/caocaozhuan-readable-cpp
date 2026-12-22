#pragma once

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_sequence_launchers.hpp>

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

namespace dialog_sequence_launchers_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t mode = 0;
  std::int32_t dialog_result = 0;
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
    if (fields.size() != 4U) return {};
    result.push_back({
        fields[0], fields[1],
        static_cast<std::int32_t>(parse_hex(fields[2])),
        static_cast<std::int32_t>(parse_hex(fields[3])),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  void* object = nullptr;
  void* instance = nullptr;
  void* parent = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  if (!context().events.empty()) context().events.push_back(';');
  context().events += text;
}

inline const char* object_identity(void* object) noexcept {
  if (context().object == nullptr) return "unset";
  return object == context().object ? "ok" : "bad";
}

inline std::string identity_suffix(
    void* object, void* instance, void* parent) {
  return std::string(":object:") + object_identity(object) +
      ":instance:" + (instance == context().instance ? "ok" : "bad") +
      ":parent:" + (parent == context().parent ? "ok" : "bad");
}

inline void* __fastcall construct_primary(void* object, void*) noexcept {
  context().object = object;
  event("construct:primary");
  return object;
}

inline std::intptr_t __fastcall open_primary(
    void* object, void*, void* instance, void* parent) noexcept {
  event(std::string("open:148") + identity_suffix(object, instance, parent));
  return context().vector->dialog_result;
}

inline void __fastcall destroy_primary(void* object, void*) noexcept {
  event(std::string("destroy:primary") +
        identity_suffix(object, context().instance, context().parent));
}

inline void* __fastcall construct_low_mode(void* object, void*) noexcept {
  context().object = object;
  event("construct:low-mode");
  return object;
}

inline std::intptr_t __fastcall open_low_mode(
    void* object, void*, void* instance, void* parent) noexcept {
  event(std::string("open:147") + identity_suffix(object, instance, parent));
  return context().vector->dialog_result;
}

inline void __fastcall destroy_low_mode(void* object, void*) noexcept {
  event(std::string("destroy:low-mode") +
        identity_suffix(object, context().instance, context().parent));
}

inline void* __fastcall construct_high_mode(void* object, void*) noexcept {
  context().object = object;
  event("construct:high-mode");
  return object;
}

inline std::intptr_t __fastcall open_high_mode(
    void* object, void*, void* instance, void* parent) noexcept {
  event(std::string("open:149") + identity_suffix(object, instance, parent));
  return context().vector->dialog_result;
}

inline void __fastcall destroy_high_mode(void* object, void*) noexcept {
  event(std::string("destroy:high-mode") +
        identity_suffix(object, context().instance, context().parent));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.object = nullptr;
  current.instance = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x11121314U));
  current.parent = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x21222324U));
  current.events.clear();

  caocao::native::set_dialog_instance(current.instance);
  caocao::native::set_dialog_parent(current.parent);
  caocao::native::dialog_sequence_launcher_dependencies() = {
      &construct_primary,
      &open_primary,
      &destroy_primary,
      &construct_low_mode,
      &open_low_mode,
      &destroy_low_mode,
      &construct_high_mode,
      &open_high_mode,
      &destroy_high_mode,
  };

  if (vector.operation == "primary") {
    caocao::native::show_primary_dialog_sequence();
  } else if (vector.operation == "mode") {
    caocao::native::show_mode_dialog_sequence(vector.mode);
  } else {
    current.events = "bad-operation";
  }

  caocao::native::reset_dialog_sequence_launcher_dependencies();
  caocao::native::set_dialog_instance(nullptr);
  caocao::native::set_dialog_parent(nullptr);
  return "case=" + vector.name + "|result=00000000|events=" +
      current.events;
}

}  // namespace dialog_sequence_launchers_test_support
