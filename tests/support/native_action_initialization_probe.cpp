#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr std::uintptr_t kDialog = 0x00001000U;
constexpr std::uintptr_t kActionWindow = 0x00002000U;
constexpr std::uintptr_t kImageList = 0x00003000U;
constexpr std::uintptr_t kDeviceContext = 0x00004000U;
constexpr std::uintptr_t kControl409 = 0x00004090U;
constexpr std::uintptr_t kControl413 = 0x00004130U;

struct Rectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct Vector {
  std::string name;
  std::uint32_t address = 0;
  std::uint8_t mode = 0;
  std::int32_t visible = 0;
  std::int32_t iconic = 0;
  std::uint8_t count = 0;
  std::vector<std::uint32_t> values;
  std::int32_t caps = 0;
  Rectangle work{};
  Rectangle anchor{};
  Rectangle window{};
};

struct Trace {
  const Vector* vector = nullptr;
  std::string events;
};

Trace trace;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::uint32_t decimal(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 10));
}

std::vector<std::uint32_t> numbers(const std::string& text) {
  std::vector<std::uint32_t> output;
  std::istringstream stream(text);
  std::string item;
  while (std::getline(stream, item, ',')) {
    if (!item.empty()) output.push_back(decimal(item));
  }
  return output;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open initialization vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 20U) {
      throw std::runtime_error("bad action-initialization row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.address = number(fields[1]);
    vector.mode = static_cast<std::uint8_t>(decimal(fields[2]));
    vector.visible = static_cast<std::int32_t>(decimal(fields[3]));
    vector.iconic = static_cast<std::int32_t>(decimal(fields[4]));
    vector.count = static_cast<std::uint8_t>(decimal(fields[5]));
    vector.values = numbers(fields[6]);
    vector.caps = static_cast<std::int32_t>(decimal(fields[7]));
    vector.work = {
        static_cast<std::int32_t>(decimal(fields[8])),
        static_cast<std::int32_t>(decimal(fields[9])),
        static_cast<std::int32_t>(decimal(fields[10])),
        static_cast<std::int32_t>(decimal(fields[11]))};
    vector.anchor = {
        static_cast<std::int32_t>(decimal(fields[12])),
        static_cast<std::int32_t>(decimal(fields[13])),
        static_cast<std::int32_t>(decimal(fields[14])),
        static_cast<std::int32_t>(decimal(fields[15]))};
    vector.window = {
        static_cast<std::int32_t>(decimal(fields[16])),
        static_cast<std::int32_t>(decimal(fields[17])),
        static_cast<std::int32_t>(decimal(fields[18])),
        static_cast<std::int32_t>(decimal(fields[19]))};
    vectors.push_back(vector);
  }
  return vectors;
}

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::string handle(std::uintptr_t value) {
  return hex8(static_cast<std::uint32_t>(value));
}

std::string rect(const Rectangle& value) {
  return std::to_string(value.left) + ':' + std::to_string(value.top) + ':' +
         std::to_string(value.right) + ':' + std::to_string(value.bottom);
}

std::string text_bytes(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < 64U && text[index] != '\0'; ++index) {
    stream << std::setw(2) << (static_cast<unsigned>(text[index]) & 0xffU);
  }
  return stream.str();
}

void event(const std::string& value) { trace.events += value + '/'; }

std::int32_t __stdcall visible_window(void* window) noexcept {
  event("v=" + handle(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(trace.vector->visible));
  return trace.vector->visible;
}

std::int32_t __stdcall iconic_window(void* window) noexcept {
  event("i=" + handle(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(trace.vector->iconic));
  return trace.vector->iconic;
}

std::int32_t __stdcall window_rectangle(
    void* window, void* rectangle) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(window);
  const auto& source = address == kDialog ? trace.vector->window
                                           : trace.vector->anchor;
  event("r=" + handle(address) + ':' + rect(source));
  if (rectangle != nullptr) {
    std::memcpy(rectangle, &source, sizeof(source));
  }
  return 1;
}

std::int32_t __stdcall parameters_info(
    std::uint32_t action, std::uint32_t parameter, void* data,
    std::uint32_t ini) noexcept {
  event("spi=" + std::to_string(action) + ':' +
        std::to_string(parameter) + ':' + std::to_string(ini));
  if (action == 0x30U && data != nullptr) {
    std::memcpy(data, &trace.vector->work, sizeof(trace.vector->work));
  }
  return 1;
}

std::int32_t __stdcall set_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  event("x=" + handle(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        handle(reinterpret_cast<std::uintptr_t>(insert_after)) + ':' +
        std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        hex8(flags));
  return 1;
}

void* __stdcall get_dialog_item(void*, std::int32_t identifier) noexcept {
  event("g=" + std::to_string(identifier));
  return reinterpret_cast<void*>(identifier == 0x409 ? kControl409
                                                      : kControl413);
}

std::uint8_t __cdecl query_mode() noexcept {
  event("q=" + std::to_string(trace.vector->mode));
  return trace.vector->mode;
}

void __cdecl set_session_end(void* window, std::int32_t ending) noexcept {
  event("s=" + handle(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(ending));
}

std::uint32_t __fastcall layout_width(
    void*, void*, std::uint32_t index) noexcept {
  const auto width = 10U + index;
  event("w=" + std::to_string(index) + ':' + std::to_string(width));
  return width;
}

std::uintptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(window);
  if (message == 0x101bU) {
    struct Record {
      std::uint32_t sentinel;
      std::int32_t style;
      std::uint32_t width;
      const char* text;
    };
    const auto* const record = reinterpret_cast<const Record*>(lparam);
    event("m=" + hex8(message) + ':' + std::to_string(wparam) + ':' +
          std::to_string(record->style) + ':' +
          std::to_string(record->width) + ':' + text_bytes(record->text));
  } else {
    event("m=" + hex8(message) + ':' + hex8(static_cast<std::uint32_t>(wparam)) +
          ':' + handle(static_cast<std::uintptr_t>(lparam)));
  }
  return 1;
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("xsw=" + handle(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(command));
  return 1;
}

void __fastcall update_layout(void* object, void*) noexcept {
  (void)object;
  event("u");
}

void* __stdcall get_device_context(void* window) noexcept {
  event("dc=" + handle(reinterpret_cast<std::uintptr_t>(window)));
  return reinterpret_cast<void*>(kDeviceContext);
}

std::int32_t __stdcall get_device_caps(void*, std::int32_t index) noexcept {
  event("caps=" + std::to_string(index) + ':' +
        std::to_string(trace.vector->caps));
  return trace.vector->caps;
}

void* __stdcall create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  event("create=" + std::to_string(width) + ':' + std::to_string(height) +
        ':' + std::to_string(flags) + ':' + std::to_string(initial) + ':' +
        std::to_string(grow));
  return reinterpret_cast<void*>(kImageList);
}

std::int32_t __stdcall release_device_context(
    void* window, void* device_context) noexcept {
  event("release=" + handle(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        handle(reinterpret_cast<std::uintptr_t>(device_context)));
  return 1;
}

std::string run(const Vector& vector) {
  trace = {&vector, {}};
  alignas(4) std::array<std::uint8_t, 0x60> object{};
  const std::uintptr_t dialog = kDialog;
  const std::uintptr_t action_window = kActionWindow;
  const std::uint32_t initial_mode = 0xdeadbeefU;
  const std::uint32_t initial_selector = 0xcafebabeU;
  std::memcpy(object.data() + 0x0c, &dialog, sizeof(dialog));
  std::memcpy(object.data() + 0x10, &action_window, sizeof(action_window));
  std::memcpy(object.data() + 0x50, &action_window, sizeof(action_window));
  object[0x14] = vector.count;
  auto* values = reinterpret_cast<std::uint32_t*>(
      reinterpret_cast<std::uintptr_t>(vector.values.data()));
  std::memcpy(object.data() + 0x18, &values, sizeof(values));
  std::memcpy(object.data() + 0x54, &initial_mode, sizeof(initial_mode));
  std::memcpy(object.data() + 0x58, &initial_selector,
              sizeof(initial_selector));

  switch (vector.address) {
    case 0x004623a6U:
      caocao::native::center_action_window_4623a6(
          reinterpret_cast<void*>(dialog),
          reinterpret_cast<void*>(action_window));
      break;
    case 0x0046436dU:
      caocao::native::initialize_action_image_list_46436d(object.data(),
                                                            nullptr);
      break;
    case 0x0047a3ccU:
      caocao::native::initialize_action_panel_content_47a3cc(object.data(),
                                                              nullptr);
      break;
    default:
      throw std::runtime_error("unknown action-initialization address");
  }

  std::uint32_t mode = 0;
  std::uint32_t selector = 0;
  std::memcpy(&mode, object.data() + 0x54, sizeof(mode));
  std::memcpy(&selector, object.data() + 0x58, sizeof(selector));
  return "name=" + vector.name + " result=00000000 mode=" + hex8(mode) +
         " selector=" + hex8(selector) + " events=" + trace.events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto old_visible = caocao::native::get_is_window_visible_entry();
    const auto old_iconic = caocao::native::get_is_iconic_entry();
    const auto old_rectangle =
        caocao::native::get_window_geometry_rectangle_entry();
    const auto old_parameters =
        caocao::native::get_system_parameters_info_entry();
    const auto old_position = caocao::native::get_set_window_position_entry();
    caocao::native::set_is_window_visible_entry(&visible_window);
    caocao::native::set_is_iconic_entry(&iconic_window);
    caocao::native::set_window_geometry_rectangle_entry(&window_rectangle);
    caocao::native::set_system_parameters_info_entry(&parameters_info);
    caocao::native::set_set_window_position_entry(&set_position);

    auto& hooks = caocao::native::action_list_initialization_dependencies();
    hooks.get_dialog_item = &get_dialog_item;
    hooks.query_mode = &query_mode;
    hooks.set_session_end = &set_session_end;
    hooks.center_windows = &caocao::native::center_action_window_4623a6;
    hooks.layout_width = &layout_width;
    hooks.send_message = &send_message;
    hooks.show_window = &show_window;
    hooks.initialize_image_list =
        &caocao::native::initialize_action_image_list_46436d;
    hooks.update_layout = &update_layout;
    hooks.get_device_context = &get_device_context;
    hooks.release_device_context = &release_device_context;
    hooks.get_device_caps = &get_device_caps;
    hooks.create_image_list = &create_image_list;

    for (const auto& vector : load_vectors(argv[1])) std::cout << run(vector)
                                                                << '\n';

    caocao::native::reset_action_list_initialization_dependencies();
    caocao::native::set_is_window_visible_entry(old_visible);
    caocao::native::set_is_iconic_entry(old_iconic);
    caocao::native::set_window_geometry_rectangle_entry(old_rectangle);
    caocao::native::set_system_parameters_info_entry(old_parameters);
    caocao::native::set_set_window_position_entry(old_position);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
