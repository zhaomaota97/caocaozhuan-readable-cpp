#pragma once

#include <caocao/native/main_window_creation.hpp>
#include <caocao/native/window_resource_setup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace window_resource_setup_test_support {

struct Vector {
  std::string name;
  std::uint32_t register_failure;
  std::uint32_t window_failure;
  std::uint32_t instance;
  std::uint32_t main_window;
  std::uint32_t maximum_width;
  std::uint32_t maximum_height;
  std::uint32_t offset_x;
  std::uint32_t offset_y;
  std::uint32_t client_result;
  std::uint32_t window_handle_base;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t window_index = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t pointer32(const void* value) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(value));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::int32_t wrap_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

inline std::string hex_bytes(const char* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(
        static_cast<unsigned char>(bytes[index]));
  }
  return stream.str();
}

inline std::uint32_t record_class(std::size_t index, void* instance) noexcept {
  const auto result = index == context().vector->register_failure ? 0U : 1U;
  context().events += "register-class:index=" + hex32(
      static_cast<std::uint32_t>(index)) + ":instance=" +
      hex32(pointer32(instance)) + ":result=" + hex32(result) + ';';
  return result;
}

#define CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(index)                         \
  inline std::uint32_t __cdecl register_class_##index(                  \
      void* instance) noexcept {                                        \
    return record_class(index, instance);                               \
  }

CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(0)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(1)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(2)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(3)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(4)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(5)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(6)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(7)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(8)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(9)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(10)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(11)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(12)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(13)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(14)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(15)
CAOCAO_DEFINE_WINDOW_CLASS_ENTRY(16)

#undef CAOCAO_DEFINE_WINDOW_CLASS_ENTRY

inline std::int32_t __stdcall client_to_screen(
    void* window, caocao::native::WindowResourcePoint* point) noexcept {
  const auto input_x = point->x;
  const auto input_y = point->y;
  point->x = wrap_add(
      input_x, static_cast<std::int32_t>(context().vector->offset_x));
  point->y = wrap_add(
      input_y, static_cast<std::int32_t>(context().vector->offset_y));
  context().events += "client-to-screen:window=" + hex32(pointer32(window)) +
      ":input-x=" + hex32(input_x) + ":input-y=" + hex32(input_y) +
      ":result=" + hex32(context().vector->client_result) +
      ":output-x=" + hex32(point->x) + ":output-y=" + hex32(point->y) + ';';
  return static_cast<std::int32_t>(context().vector->client_result);
}

inline void* __stdcall create_window(
    std::uint32_t extended_style, const char* class_name,
    const char* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    void* parent, void* menu, void* instance, void* parameter) noexcept {
  auto& current = context();
  const auto result =
      current.window_index == current.vector->window_failure
          ? 0U
          : current.vector->window_handle_base + current.window_index * 4U;
  const std::string name = window_name == nullptr
      ? "null"
      : hex_bytes(window_name, 10U);
  current.events += "create-window:index=" + hex32(current.window_index) +
      ":exstyle=" + hex32(extended_style) + ":class=" + class_name +
      ":name=" + name + ":style=" + hex32(style) + ":x=" + hex32(x) +
      ":y=" + hex32(y) + ":width=" + hex32(width) + ":height=" +
      hex32(height) + ":parent=" + hex32(pointer32(parent)) + ":menu=" +
      hex32(pointer32(menu)) + ":instance=" + hex32(pointer32(instance)) +
      ":parameter=" + hex32(pointer32(parameter)) + ":result=" +
      hex32(result) + ';';
  ++current.window_index;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::uint32_t __cdecl register_surface(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().events += "register-surface:window=" +
      hex32(pointer32(window)) + ":width=" + hex32(width) + ":height=" +
      hex32(height) + ":flags=" + hex32(flags) + ';';
  return 0U;
}

inline void __cdecl select_surface(std::int32_t index) noexcept {
  context().events += "select-surface:index=" + hex32(index) + ';';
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
    vector.register_failure = parse_hex(field(line, 1));
    vector.window_failure = parse_hex(field(line, 2));
    vector.instance = parse_hex(field(line, 3));
    vector.main_window = parse_hex(field(line, 4));
    vector.maximum_width = parse_hex(field(line, 5));
    vector.maximum_height = parse_hex(field(line, 6));
    vector.offset_x = parse_hex(field(line, 7));
    vector.offset_y = parse_hex(field(line, 8));
    vector.client_result = parse_hex(field(line, 9));
    vector.window_handle_base = parse_hex(field(line, 10));
    vector.expected = field(line, 11);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void install_dependencies() {
  caocao::native::window_resource_setup_dependencies() = {
      {
          &register_class_0,  &register_class_1,  &register_class_2,
          &register_class_3,  &register_class_4,  &register_class_5,
          &register_class_6,  &register_class_7,  &register_class_8,
          &register_class_9,  &register_class_10, &register_class_11,
          &register_class_12, &register_class_13, &register_class_14,
          &register_class_15, &register_class_16,
      },
      &create_window,
      &client_to_screen,
      &register_surface,
      &select_surface,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.window_index = 0;
  caocao::native::reset_window_resource_setup_state();
  caocao::native::reset_application_window_state();
  auto& application = caocao::native::application_window_state();
  application.main_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.main_window));
  application.maximum_width = static_cast<std::int32_t>(vector.maximum_width);
  application.maximum_height = static_cast<std::int32_t>(vector.maximum_height);
  install_dependencies();

  const auto instance = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.instance));
  const auto result = caocao::native::initialize_window_resources(instance);
  std::ostringstream windows;
  const auto& state = caocao::native::window_resource_setup_state();
  for (std::size_t index = 0; index < state.windows.size(); ++index) {
    if (index != 0U) windows << ',';
    windows << hex32(pointer32(state.windows[index]));
  }

  std::ostringstream output;
  output << "name=" << vector.name << " ret=" << hex32(result)
         << " instance=" << hex32(vector.instance) << " main="
         << hex32(vector.main_window) << " maximum="
         << hex32(vector.maximum_width) << ',' << hex32(vector.maximum_height)
         << " windows=" << windows.str() << " events=" << current.events;
  caocao::native::reset_window_resource_setup_dependencies();
  caocao::native::reset_window_resource_setup_state();
  caocao::native::reset_application_window_state();
  return output.str();
}

}  // namespace window_resource_setup_test_support
