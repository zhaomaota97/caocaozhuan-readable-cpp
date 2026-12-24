#pragma once

#include <caocao/native/action_dialog_class_list.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_class_list_test_support {

struct Vector {
  std::string name;
  std::uint32_t existing_image_list = 0;
  std::uint32_t users = 0;
  std::uint32_t created_image_list = 0;
  std::uint32_t module = 0;
  std::uint32_t window = 0;
  std::int32_t width_base = 0;
  std::int32_t width_step = 0;
  std::uint32_t notify_base = 0;
  std::uint32_t notify_step = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* receiver = nullptr;
  std::uint32_t notifications = 0;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed_hex(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string bytes_hex(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < 16U && text[index] != '\0'; ++index) {
    stream << std::setw(2)
           << (static_cast<unsigned>(text[index]) & 0xFFU);
  }
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    if (row.empty()) continue;
    std::istringstream fields(row);
    Vector vector;
    std::string existing;
    std::string users;
    std::string created;
    std::string module;
    std::string window;
    std::string width_base;
    std::string width_step;
    std::string notify_base;
    std::string notify_step;
    fields >> vector.name >> existing >> users >> created >> module >> window >>
        width_base >> width_step >> notify_base >> notify_step;
    vector.existing_image_list = parse_hex(existing);
    vector.users = parse_hex(users);
    vector.created_image_list = parse_hex(created);
    vector.module = parse_hex(module);
    vector.window = parse_hex(window);
    vector.width_base = parse_signed_hex(width_base);
    vector.width_step = parse_signed_hex(width_step);
    vector.notify_base = parse_hex(notify_base);
    vector.notify_step = parse_hex(notify_step);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(
    const std::uint8_t* bytes, std::size_t count) noexcept {
  std::uint32_t hash = 0x811C9DC5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline std::uint32_t state_hash(const std::uint8_t* object,
                                std::size_t count) noexcept {
  std::uint32_t hash = 0x811C9DC5U;
  for (std::size_t index = 0; index < count; ++index) {
    const auto byte = index < 4U ? std::uint8_t{0} : object[index];
    hash = (hash ^ byte) * 0x01000193U;
  }
  return hash;
}

inline std::uint32_t offset_from_receiver(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline void __fastcall assign_layout(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  std::string event = "assign=" + hex32(offset_from_receiver(object)) + ':' +
                      hex32(count);
  for (std::uint32_t index = 0; index < count; ++index) {
    event += ':' + hex32(values[index]);
  }
  trace(event);
}

inline std::int32_t __fastcall query_width(
    void* object, void*, std::uint32_t index) noexcept {
  const auto result = static_cast<std::uint32_t>(
      context().vector->width_base +
      static_cast<std::int32_t>(index) * context().vector->width_step);
  trace("width=" + hex32(offset_from_receiver(object)) + ':' + hex32(index) +
        ':' + hex32(result));
  return static_cast<std::int32_t>(result);
}

inline int __cdecl format_text(
    char* output, const char* format, const char* text) noexcept {
  (void)format;
  std::size_t length = 0;
  while (length < 7U && text[length] != '\0') {
    output[length] = text[length];
    ++length;
  }
  output[length] = '\0';
  return static_cast<int>(length);
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  std::string event = "send=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) +
      ':' + hex32(static_cast<std::uint32_t>(wparam));
  if (message == 0x101BU) {
    const auto* const record = reinterpret_cast<const std::uint8_t*>(lparam);
    std::uint32_t mask = 0;
    std::uint32_t style = 0;
    std::uint32_t width = 0;
    std::uintptr_t text = 0;
    std::memcpy(&mask, record, 4U);
    std::memcpy(&style, record + 4U, 4U);
    std::memcpy(&width, record + 8U, 4U);
    std::memcpy(&text, record + 12U, sizeof(text));
    event += ":" + hex32(mask) + ':' + hex32(style) + ':' + hex32(width) +
             ':' + bytes_hex(reinterpret_cast<const char*>(text));
  } else if (message == 0x1003U) {
    event += ":image-list";
  } else {
    event += ':' + hex32(static_cast<std::uint32_t>(lparam));
  }
  trace(event);
  return 0x76543210;
}

inline void* __stdcall create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  trace("create-list=" + hex32(static_cast<std::uint32_t>(width)) + ':' +
        hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(flags) + ':' +
        hex32(static_cast<std::uint32_t>(initial)) + ':' +
        hex32(static_cast<std::uint32_t>(grow)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->created_image_list));
}

inline const char* __cdecl build_module_path(const char* file_name) noexcept {
  trace("path=" + bytes_hex(file_name));
  return "fake-module-path";
}

inline void* __stdcall load_library(const char* file_name) noexcept {
  trace("load=" + bytes_hex(file_name) + ":module");
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->module));
}

inline void* __fastcall initialize_surface(void* surface, void*) noexcept {
  auto* const words = static_cast<std::uint32_t*>(surface);
  for (std::uint32_t index = 0; index < 7U; ++index) words[index] = 0U;
  trace("surface-init");
  return surface;
}

inline bool __cdecl load_bitmap(
    void* surface, void* module, std::uint32_t resource_id) noexcept {
  (void)surface;
  (void)module;
  trace("bitmap=module:" + hex32(resource_id));
  return true;
}

inline void* __cdecl refresh_bitmap(void* surface) noexcept {
  (void)surface;
  trace("refresh");
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x60000000U));
}

inline std::int32_t __stdcall add_image(
    void* image_list, void* color, void* mask) noexcept {
  (void)image_list;
  (void)color;
  trace(mask == nullptr ? "add=image-list:color:null"
                        : "add=image-list:color:mask");
  return 0;
}

inline void __fastcall destroy_surface(void* surface, void*) noexcept {
  (void)surface;
  trace("surface-clean");
}

inline std::int32_t __stdcall free_library(void* module) noexcept {
  (void)module;
  trace("free=module");
  return 1;
}

inline void __fastcall destroy_surface_holder(void* surface, void*) noexcept {
  (void)surface;
  trace("surface-destroy");
}

inline void __cdecl show_error(const char* text) noexcept {
  trace("error=" + bytes_hex(text));
}

inline std::intptr_t __fastcall notify_item(void* object, void*) noexcept {
  auto& current = context();
  const auto result = static_cast<std::uint32_t>(
      current.vector->notify_base +
      current.notifications * current.vector->notify_step);
  trace("notify=" + hex32(offset_from_receiver(object)) + ':' +
        hex32(current.notifications) + ':' + hex32(result));
  ++current.notifications;
  return static_cast<std::intptr_t>(result);
}

inline bool __fastcall insert_item(
    void* object, void*, std::uint32_t action,
    std::uintptr_t value) noexcept {
  trace("insert=" + hex32(offset_from_receiver(object)) + ':' +
        hex32(action) + ':' + hex32(static_cast<std::uint32_t>(value)));
  return true;
}

inline void __fastcall relayout(void* object, void*) noexcept {
  trace("relayout=" + hex32(offset_from_receiver(object)));
}

inline caocao::native::ActionDialogClassListDependencies dependencies() {
  return {
      &assign_layout,
      &query_width,
      &format_text,
      &send_message,
      &create_image_list,
      &build_module_path,
      &load_library,
      &initialize_surface,
      &load_bitmap,
      &refresh_bitmap,
      &add_image,
      &destroy_surface,
      &free_library,
      &destroy_surface_holder,
      &show_error,
      &notify_item,
      &insert_item,
      &relayout,
  };
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x100> object;
  object.fill(0xA5U);
  const std::uint32_t vtable = 0x70002000U;
  std::memcpy(object.data(), &vtable, sizeof(vtable));
  std::memcpy(object.data() + 0x10U, &vector.window, sizeof(vector.window));
  object[0x14U] = 14U;
  object[0x1CU] = 0x5AU;
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.notifications = 0;
  current.events.clear();

  using namespace caocao::native;
  action_dialog_class_list_dependencies() = dependencies();
  set_action_dialog_class_image_list(vector.existing_image_list, vector.users);
  initialize_action_dialog_class_list(object.data(), nullptr);
  reset_action_dialog_class_list_dependencies();
  const auto image_list = action_dialog_class_image_list();
  const auto users = action_dialog_class_image_list_users();
  const char* image_state = image_list == 0U
      ? "none"
      : (vector.existing_image_list != 0U ? "existing" : "created");

  return "name=" + vector.name +
         " events=" + hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " state=" + hex32(state_hash(object.data(), object.size())) +
         " image=" + image_state + " users=" + hex32(users) +
         "";
}

}  // namespace action_dialog_class_list_test_support
