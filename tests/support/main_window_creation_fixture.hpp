#pragma once

#include <caocao/native/main_window_creation.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace main_window_creation_test_support {

struct Vector {
  std::string name;
  std::uint32_t existing;
  std::uint32_t register_class_argument;
  std::uint32_t iconic;
  std::uint32_t popup;
  std::uint32_t dc_valid;
  std::uint32_t bits;
  std::uint32_t register_result;
  std::uint32_t create_result;
  std::uint32_t query_width;
  std::uint32_t query_height;
  std::uint32_t work_width;
  std::uint32_t work_height;
  std::uint32_t maximum_width;
  std::uint32_t maximum_height;
  std::uint32_t cursor_result;
  std::uint32_t setup_result;
  std::uint32_t init_result;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    Vector vector{field(line, 0)};
    vector.existing = parse_hex(field(line, 1));
    vector.register_class_argument = parse_hex(field(line, 2));
    vector.iconic = parse_hex(field(line, 3));
    vector.popup = parse_hex(field(line, 4));
    vector.dc_valid = parse_hex(field(line, 5));
    vector.bits = parse_hex(field(line, 6));
    vector.register_result = parse_hex(field(line, 7));
    vector.create_result = parse_hex(field(line, 8));
    vector.query_width = parse_hex(field(line, 9));
    vector.query_height = parse_hex(field(line, 10));
    vector.work_width = parse_hex(field(line, 11));
    vector.work_height = parse_hex(field(line, 12));
    vector.maximum_width = parse_hex(field(line, 13));
    vector.maximum_height = parse_hex(field(line, 14));
    vector.cursor_result = parse_hex(field(line, 15));
    vector.setup_result = parse_hex(field(line, 16));
    vector.init_result = parse_hex(field(line, 17));
    vector.expected = field(line, 18);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::intptr_t __stdcall window_procedure(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept {
  return 0;
}

inline void* __stdcall find_window(
    const char* class_name, const char* window_name) noexcept {
  context().events += "find-window:class=" +
      hex32(pointer_value(class_name)) + ":name=" +
      hex32(pointer_value(window_name)) + ":result=" +
      hex32(context().vector->existing) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->existing));
}

inline std::int32_t __stdcall is_iconic(void* window) noexcept {
  context().events += "is-iconic:window=" + hex32(pointer_value(window)) +
      ":result=" + hex32(context().vector->iconic) + ";";
  return static_cast<std::int32_t>(context().vector->iconic);
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  context().events += "send-message:window=" + hex32(pointer_value(window)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(static_cast<std::uint32_t>(lparam)) + ";";
  return 0;
}

inline void* __stdcall get_last_active_popup(void*) noexcept {
  context().events += "last-popup:result=" +
      hex32(context().vector->popup) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->popup));
}

inline std::int32_t __stdcall bring_window_to_top(void* window) noexcept {
  context().events += "bring-window:window=" + hex32(pointer_value(window)) +
      ";";
  return 1;
}

inline void* __stdcall get_device_context(void*) noexcept {
  const auto result = context().vector->dc_valid == 0U ? 0U : 0x66660000U;
  context().events += "get-dc:result=" + hex32(result) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::int32_t __stdcall get_device_caps(void* context_value, int index) noexcept {
  context().events += "get-caps:context=" +
      hex32(pointer_value(context_value)) + ":index=" + hex32(index) +
      ":result=" + hex32(context().vector->bits) + ";";
  return static_cast<std::int32_t>(context().vector->bits);
}

inline std::int32_t __stdcall release_device_context(
    void* window, void* context_value) noexcept {
  context().events += "release-dc:window=" + hex32(pointer_value(window)) +
      ":context=" + hex32(pointer_value(context_value)) + ";";
  return 1;
}

inline void __cdecl show_error(const char* message) noexcept {
  context().events += "show-error:message=" + hex32(pointer_value(message)) +
      ";";
}

inline void* __stdcall load_icon(void* instance, const char* icon) noexcept {
  context().events += "load-icon:instance=" + hex32(pointer_value(instance)) +
      ":icon=" + hex32(pointer_value(icon)) + ":result=55550000;";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x55550000U));
}

inline std::uint16_t __stdcall register_class(
    const caocao::native::ApplicationWindowClass* definition) noexcept {
  context().events += "register-class:style=" + hex32(definition->style) +
      ":procedure=" +
      (definition->window_procedure == &window_procedure ? "fixed" : "other") +
      ":class-extra=" + hex32(static_cast<std::uint32_t>(
          definition->class_extra_bytes)) +
      ":window-extra=" + hex32(static_cast<std::uint32_t>(
          definition->window_extra_bytes)) +
      ":instance=" + hex32(pointer_value(definition->instance)) +
      ":icon=" + hex32(pointer_value(definition->icon)) +
      ":cursor=" + hex32(pointer_value(definition->cursor)) +
      ":background=" + hex32(pointer_value(definition->background_brush)) +
      ":menu=" + hex32(pointer_value(definition->menu_name)) +
      ":class=" + hex32(pointer_value(definition->class_name)) + ";";
  return static_cast<std::uint16_t>(context().vector->register_result);
}

inline void __cdecl query_work_area(
    std::int32_t& width, std::int32_t& height) noexcept {
  width = static_cast<std::int32_t>(context().vector->query_width);
  height = static_cast<std::int32_t>(context().vector->query_height);
  context().events += "query-work-area:width=" + hex32(width) +
      ":height=" + hex32(height) + ";";
}

inline void __cdecl constrain_layout(
    std::int32_t width, std::int32_t height) noexcept {
  context().events += "constrain-layout:width=" + hex32(width) +
      ":height=" + hex32(height) + ";";
}

inline void* __stdcall create_window(
    std::uint32_t extended_style, const char* class_name,
    const char* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    void* parent, void* menu, void* instance, void* parameter) noexcept {
  context().events += "create-window:exstyle=" + hex32(extended_style) +
      ":class=" + hex32(pointer_value(class_name)) + ":name=" +
      hex32(pointer_value(window_name)) + ":style=" + hex32(style) +
      ":x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
      ":height=" + hex32(height) + ":parent=" + hex32(pointer_value(parent)) +
      ":menu=" + hex32(pointer_value(menu)) + ":instance=" +
      hex32(pointer_value(instance)) + ":parameter=" +
      hex32(pointer_value(parameter)) + ":result=" +
      hex32(context().vector->create_result) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->create_result));
}

inline std::int32_t __stdcall system_parameters(
    std::uint32_t action, std::uint32_t parameter,
    caocao::native::ApplicationWindowRectangle* output,
    std::uint32_t win_ini) noexcept {
  output->left = 0;
  output->top = 0;
  output->right = static_cast<std::int32_t>(context().vector->work_width);
  output->bottom = static_cast<std::int32_t>(context().vector->work_height);
  context().events += "system-parameters:action=" + hex32(action) +
      ":parameter=" + hex32(parameter) + ":win-ini=" + hex32(win_ini) +
      ":width=" + hex32(context().vector->work_width) + ":height=" +
      hex32(context().vector->work_height) + ":result=00000001;";
  return 1;
}

inline std::uint32_t __cdecl register_surface(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().events += "register-surface:window=" +
      hex32(pointer_value(window)) + ":width=" + hex32(width) +
      ":height=" + hex32(height) + ":flags=" + hex32(flags) + ";";
  return 0;
}

inline void __cdecl set_layout_origin(
    std::int32_t width, std::int32_t height) noexcept {
  context().events += "layout-origin:width=" + hex32(width) +
      ":height=" + hex32(height) + ";";
}

inline void __cdecl select_surface(std::int32_t index) noexcept {
  context().events += "select-surface:index=" + hex32(index) + ";";
}

inline void __cdecl resize_window(
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().events += "resize-window:width=" + hex32(width) +
      ":height=" + hex32(height) + ":flags=" + hex32(flags) + ";";
}

inline std::uint32_t __fastcall load_cursors(
    void* receiver, void*) noexcept {
  context().events += "load-cursors:receiver=" +
      hex32(pointer_value(receiver)) + ":result=" +
      hex32(context().vector->cursor_result) + ";";
  return context().vector->cursor_result;
}

inline std::uint32_t __cdecl setup_resources(void* instance) noexcept {
  context().events += "setup-resources:instance=" +
      hex32(pointer_value(instance)) + ":result=" +
      hex32(context().vector->setup_result) + ";";
  return context().vector->setup_result;
}

inline std::int32_t __cdecl initialize_session(void* window) noexcept {
  context().events += "initialize-session:window=" +
      hex32(pointer_value(window)) + ":result=" +
      hex32(context().vector->init_result) + ";";
  return static_cast<std::int32_t>(context().vector->init_result);
}

inline std::uintptr_t __stdcall set_timer(
    void* window, std::uintptr_t identifier, std::uint32_t timeout,
    void* procedure) noexcept {
  context().events += "set-timer:window=" + hex32(pointer_value(window)) +
      ":identifier=" + hex32(identifier) + ":timeout=" + hex32(timeout) +
      ":procedure=" + hex32(pointer_value(procedure)) + ";";
  return 1;
}

inline void install_dependencies() {
  caocao::native::main_window_creation_dependencies() = {
      &find_window, &is_iconic, &send_message, &get_last_active_popup,
      &bring_window_to_top, &get_device_context, &get_device_caps,
      &release_device_context, &show_error, &load_icon, &register_class,
      &window_procedure, &query_work_area, &constrain_layout, &create_window,
      &system_parameters, &register_surface, &set_layout_origin,
      &select_surface, &resize_window, &load_cursors, &setup_resources,
      &initialize_session, &set_timer,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::reset_application_window_state();
  caocao::native::application_window_state().maximum_width =
      static_cast<std::int32_t>(vector.maximum_width);
  caocao::native::application_window_state().maximum_height =
      static_cast<std::int32_t>(vector.maximum_height);
  install_dependencies();

  const auto result = caocao::native::create_main_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x44440000U)),
      vector.register_class_argument);

  const auto& state = caocao::native::application_window_state();
  std::ostringstream output;
  output << "name=" << vector.name << " ret=" << hex32(result)
         << " instance=" << hex32(pointer_value(state.application_instance))
         << " window=" << hex32(pointer_value(state.main_window))
         << " events=" << current.events;
  caocao::native::reset_main_window_creation_dependencies();
  caocao::native::reset_application_window_state();
  return output.str();
}

}  // namespace main_window_creation_test_support
