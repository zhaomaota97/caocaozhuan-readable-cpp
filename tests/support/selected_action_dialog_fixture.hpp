#pragma once

#include <caocao/native/selected_action_dialog.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace selected_action_dialog_test_support {

struct Vector {
  std::string name;
  std::int32_t selection{0};
  std::uint32_t action{0};
  std::uint32_t window{0};
  std::string expected_events;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 5> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    vectors.push_back({
        text[0], static_cast<std::int32_t>(parse_hex(text[1])),
        parse_hex(text[2]), parse_hex(text[3]), text[4]});
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* receiver = nullptr;
inline void* temporary = nullptr;
inline std::string events;

inline std::string hex(std::uint32_t value, unsigned width) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(width) << value;
  return output.str();
}

inline void event(const std::string& text) { events += text + ';'; }

inline void* __fastcall construct(void* object, void*) noexcept {
  temporary = object;
  event("construct=1");
  return object;
}

inline std::uint32_t __fastcall lookup(
    void* object, void*, std::int32_t selection) noexcept {
  event("lookup=" + std::string(object == receiver ? "1" : "0") + ':' +
        hex(static_cast<std::uint32_t>(selection), 8) + ':' +
        hex(current->action, 8));
  return current->action;
}

inline std::intptr_t __fastcall open(
    void* object, void*, void* parent, std::uint32_t action) noexcept {
  event("open=" + std::string(object == temporary ? "1" : "0") + ':' +
        std::string(reinterpret_cast<std::uintptr_t>(parent) ==
                            current->window
                        ? "1"
                        : "0") +
        ':' + hex(current->window, 8) + ':' + hex(action, 8));
  return 0;
}

inline void __fastcall destroy(void* object, void*) noexcept {
  event("destroy=" + std::string(object == temporary ? "1" : "0"));
}

inline caocao::native::SelectedActionDialogDependencies dependencies() {
  return {&construct, &lookup, &open, &destroy};
}

inline void store_pointer(void* object, std::size_t offset, void* value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::events.clear();
  detail::temporary = nullptr;
  std::array<std::uint8_t, 0x20> object{};
  detail::receiver = object.data();
  detail::store_pointer(object.data(), 0x0cU,
                        reinterpret_cast<void*>(vector.window));
  caocao::native::selected_action_dialog_dependencies() =
      detail::dependencies();
  caocao::native::open_selected_action_dialog(
      object.data(), nullptr, vector.selection);
  caocao::native::reset_selected_action_dialog_dependencies();
  const auto events = detail::events;
  detail::current = nullptr;
  detail::receiver = nullptr;
  detail::temporary = nullptr;
  return "name=" + vector.name + " events=" + events;
}

}  // namespace selected_action_dialog_test_support
