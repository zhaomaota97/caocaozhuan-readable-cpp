#include <caocao/native/action_panel_runtime.hpp>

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

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t availability = 0;
  std::uint32_t current_item = 0;
  std::uint32_t capture_window = 0;
  std::uint32_t previous_item = 0;
  std::uint32_t array_nonnull = 0;
  std::uint32_t item_index = 0;
  std::array<std::uint32_t, 4> values{};
  std::uint32_t query_result = 0;
};

Vector* current = nullptr;
std::uint8_t* object_base = nullptr;
std::uint8_t* array_base = nullptr;
std::uint8_t* effect_base = nullptr;
std::string events;
bool cursor_message_sent = false;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

std::string value_label(std::uint32_t value) {
  return array_base != nullptr &&
                 value == static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(array_base))
             ? "array"
             : hex32(value);
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

template <typename T>
void store(std::uint8_t* object, std::size_t offset, T value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

template <typename T>
T load(const std::uint8_t* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open runtime vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 13U) throw std::runtime_error("bad runtime vector");
    Vector vector;
    vector.name = fields[0];
    vector.function = number(fields[1]);
    vector.availability = number(fields[2]);
    vector.current_item = number(fields[3]);
    vector.capture_window = number(fields[4]);
    vector.previous_item = number(fields[5]);
    vector.array_nonnull = number(fields[6]);
    vector.item_index = number(fields[7]);
    vector.values = {number(fields[8]), number(fields[9]),
                     number(fields[10]), number(fields[11])};
    vector.query_result = number(fields[12]);
    result.push_back(vector);
  }
  return result;
}

void __cdecl free_block(void* block) noexcept {
  events += std::string("free:") +
            (block == array_base ? "array/" : hex32(pointer_value(block)) + "/");
}

std::uint32_t __fastcall panel_available(void*, void*) noexcept {
  events += "a:" + hex32(current->availability) + "/";
  return current->availability;
}

std::uint32_t __fastcall current_item(void* object, void*) noexcept {
  return caocao::native::find_action_panel_selected_item_464535(object,
                                                                nullptr);
}

std::uint32_t __fastcall item_count(void*, void*) noexcept {
  events += 'q';
  events += hex32(current->query_result);
  events += '/';
  return current->query_result;
}

void* __stdcall get_capture() noexcept {
  events += "gc:" + hex32(current->capture_window) + "/";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->capture_window));
}

std::int32_t __stdcall release_capture() noexcept {
  events += "rc/";
  return 1;
}

void* __stdcall set_capture(void* window) noexcept {
  events += "sc:" + hex32(pointer_value(window)) + "/";
  return window;
}

std::int32_t __stdcall get_window_long(void* window, int index) noexcept {
  const auto handle = pointer_value(window);
  const auto style = handle == 0x1000U ? current->values[0] : 0U;
  events += "gwl:" + hex32(handle) + ":" +
            hex32(static_cast<std::uint32_t>(index)) + ":" +
            hex32(style) + "/";
  return static_cast<std::int32_t>(style);
}

void* __stdcall get_active_window() noexcept {
  events += "ga:" + hex32(current->values[2]) + "/";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->values[2]));
}

void* __stdcall get_parent(void* window) noexcept {
  const auto handle = pointer_value(window);
  const auto parent =
      handle == 0x1000U || handle == current->capture_window
          ? current->values[2]
          : 0U;
  events += "gp:" + hex32(handle) + ":" + hex32(parent) + "/";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(parent));
}

void* __cdecl find_dialog_owner(void* window) noexcept {
  events += "own:" + hex32(pointer_value(window)) + ":" +
            hex32(current->values[2]) + "/";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->values[2]));
}

void* __stdcall set_focus(void* window) noexcept {
  events += "sf:" + hex32(pointer_value(window)) + "/";
  return window;
}

std::uint32_t virtual_04(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  events += std::string("v04:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(first) + ":" + hex32(second) + ":" +
            value_label(third) +
            ":" + hex32(current->query_result) + "/";
  return current->query_result;
}

std::uint32_t virtual_08(
    void* object, std::uint32_t argument) noexcept {
  events += std::string("v08:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(argument) + ":" + hex32(current->query_result) + "/";
  return current->query_result;
}

std::uint32_t virtual_10(void* object) noexcept {
  events += std::string("v10:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(current->current_item) + "/";
  return current->current_item;
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (message == 0x102cU && current->function == 0x00464535U) {
    const auto index = static_cast<std::uint32_t>(wparam) & 31U;
    const std::uint32_t result =
        ((current->values[0] >> index) & 1U) != 0U ? 2U : current->values[1];
    events += 'm';
    events += hex32(pointer_value(window));
    events += ':';
    events += hex32(static_cast<std::uint32_t>(wparam));
    events += ':';
    events += hex32(static_cast<std::uint32_t>(lparam));
    events += ':';
    events += hex32(result);
    events += '/';
    return result;
  }
  if (message == 0x100dU) {
    const auto* request = reinterpret_cast<const std::uint32_t*>(lparam);
    events += std::string("m100d:") + hex32(pointer_value(window)) + ":" +
              hex32(request[0]) + ":" + hex32(request[2]) + ":" +
              hex32(current->query_result) + "/";
    return current->query_result;
  }
  if (message == 0x1012U) {
    cursor_message_sent = true;
    const auto* point = reinterpret_cast<const std::int32_t*>(lparam);
    events += std::string("m1012:") + hex32(pointer_value(window)) + ":" +
              hex32(static_cast<std::uint32_t>(point[0])) + ":" +
              hex32(static_cast<std::uint32_t>(point[1])) + ":" +
              hex32(current->query_result) + "/";
    return current->query_result;
  }
  if (message == 0x1030U) {
    const auto* request = reinterpret_cast<const std::uint32_t*>(wparam);
    events += "m30:" + hex32(pointer_value(window)) + ":" +
              hex32(request[1]) + ":" + hex32(request[2]) + "/";
  } else if (message == 0x102bU) {
    const auto* request = reinterpret_cast<const std::uint32_t*>(lparam);
    events += "m2b:" + hex32(pointer_value(window)) + ":" +
              hex32(static_cast<std::uint32_t>(wparam)) + ":" +
              hex32(request[3]) + ":" + hex32(request[4]) + "/";
  } else if (message == 0x102cU) {
    events += "m2c:" + hex32(pointer_value(window)) + ":" +
              hex32(static_cast<std::uint32_t>(wparam)) + ":" +
              hex32(static_cast<std::uint32_t>(lparam)) + ":" +
              hex32(current->query_result) + "/";
  } else if (message == 0x100eU) {
    auto* const rectangle = reinterpret_cast<std::int32_t*>(lparam);
    if (rectangle != nullptr) {
      rectangle[1] = 0x10;
      rectangle[2] = 0x640;
      rectangle[3] = 0x50;
      events += "m100e:" + hex32(pointer_value(window)) + ":" +
                hex32(static_cast<std::uint32_t>(wparam)) + ":" +
                hex32(static_cast<std::uint32_t>(rectangle[0])) + ":" +
                hex32(static_cast<std::uint32_t>(rectangle[1])) + ":" +
                hex32(static_cast<std::uint32_t>(rectangle[2])) + ":" +
                hex32(static_cast<std::uint32_t>(rectangle[3])) + ":" +
                hex32(current->values[1]) + "/";
    }
  } else if (message == 0x40bU) {
    const std::uint32_t result =
        static_cast<std::uint32_t>(wparam) == current->values[3]
            ? current->query_result
            : 0U;
    events += "m40b:" + hex32(pointer_value(window)) + ":" +
              hex32(static_cast<std::uint32_t>(wparam)) + ":" +
              hex32(result) + "/";
    return result;
  } else {
    events += "sm:" + hex32(pointer_value(window)) + ":" +
              hex32(message) + ":" +
              hex32(static_cast<std::uint32_t>(wparam)) + ":" +
              hex32(static_cast<std::uint32_t>(lparam)) + "/";
  }
  if (message == 0x102cU || message == 0x1004U) {
    return current->query_result;
  }
  if (message == 0x1027U) return current->values[0];
  return message == 0x100eU ? current->values[1] : 0;
}

std::int32_t __stdcall update_window(void* window) noexcept {
  events += std::string("uw:") + hex32(pointer_value(window)) + "/";
  return static_cast<std::int32_t>(current->query_result);
}

std::int32_t __stdcall get_cursor_position(void* point) noexcept {
  auto* const coordinates = static_cast<std::int32_t*>(point);
  coordinates[0] = static_cast<std::int32_t>(current->values[0]);
  coordinates[1] = static_cast<std::int32_t>(current->values[1]);
  events += std::string("gcp:") + hex32(current->values[0]) + ":" +
            hex32(current->values[1]) + "/";
  return 1;
}

void* __stdcall window_from_point(std::int32_t x, std::int32_t y) noexcept {
  events += std::string("wfp:") + hex32(static_cast<std::uint32_t>(x)) +
            ":" + hex32(static_cast<std::uint32_t>(y)) + ":" +
            hex32(current->capture_window) + "/";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current->capture_window));
}

std::int32_t __stdcall screen_to_client(
    void* window, void* point) noexcept {
  auto* const coordinates = static_cast<std::int32_t*>(point);
  coordinates[0] = static_cast<std::int32_t>(current->values[2]);
  coordinates[1] = static_cast<std::int32_t>(current->values[3]);
  events += std::string("s2c:") + hex32(pointer_value(window)) + ":" +
            hex32(current->values[2]) + ":" + hex32(current->values[3]) +
            ":" + hex32(current->availability) + "/";
  return static_cast<std::int32_t>(current->availability);
}

std::uint32_t virtual_20(void* object, std::uint32_t argument) noexcept {
  events += std::string("v20:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(argument) + ":" + hex32(current->query_result) + "/";
  return current->function == 0x00464599U ? current->values[0]
                                          : current->query_result;
}

void virtual_30(void* object, std::uint32_t argument) noexcept {
  events += std::string("v30:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(argument) + "/";
}

void virtual_34(void* object, std::uint32_t argument) noexcept {
  events += std::string("v34:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(argument) + "/";
}

void virtual_38(void* object, std::uint32_t argument) noexcept {
  events += std::string("v38:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(argument) + "/";
}

void virtual_40(void* object) noexcept {
  events += std::string("v40:") +
            (object == object_base ? "object/" : hex32(pointer_value(object)) +
                                                   "/");
}

std::uint32_t virtual_48(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  events += std::string("v48:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(first) + ":" + hex32(second & 0xffffU) + ":" +
            hex32(third) +
            ":" + hex32(current->query_result) + "/";
  return current->query_result;
}

std::uint32_t virtual_4c(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  events += std::string("v4c:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(first) + ":" + hex32(second & 0xffffU) + ":" +
            hex32(third) +
            ":" + hex32(current->query_result) + "/";
  return current->query_result;
}

void virtual_50(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  events += std::string("v50:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(first) + ":" + hex32(second) + ":" +
            hex32(third) + "/";
}

std::uint32_t secondary_10(
    void* object, std::uint32_t argument) noexcept {
  const auto is_secondary = object_base != nullptr && object == object_base;
  events += std::string("s10:") +
            (is_secondary ? "secondary" : hex32(pointer_value(object))) +
            ":" + value_label(argument) + ":" +
            hex32(current->query_result) + "/";
  return current->query_result;
}

void __fastcall apply_palette(
    void* palette_state, void*, void* device_context, int background) noexcept {
  events += "pal:" + hex32(pointer_value(palette_state)) + ":" +
            hex32(pointer_value(device_context)) + ":" +
            hex32(static_cast<std::uint32_t>(background)) + "/";
}

void __fastcall draw_panel(
    void* object, void*, void* device_context) noexcept {
  events += std::string("draw:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(pointer_value(device_context)) + "/";
}

void* __cdecl find_child_at_origin(void* parent) noexcept {
  events += "child:" + hex32(pointer_value(parent)) + ":" +
            hex32(current->capture_window) + "/";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current->capture_window));
}

void __fastcall attach_child(
    void* secondary, void*, void* child) noexcept {
  const auto is_secondary = object_base != nullptr &&
                            secondary == object_base + 0x40U;
  const auto is_object = object_base != nullptr &&
                         secondary == object_base;
  events += std::string("attach:") +
            (is_secondary ? "secondary" :
             is_object ? "object" : hex32(pointer_value(secondary))) +
            ":" + hex32(pointer_value(child)) + "/";
}

void __fastcall destroy_action_object(void*, void*) noexcept {
  events += "destroy-object/";
}

void __cdecl destroy_action_objects(
    void* base, std::uint32_t stride, std::int32_t count,
    caocao::native::ActionPanelRuntimeObjectDestroyEntry destroy) noexcept {
  events += "destroy-range:" + hex32(pointer_value(base)) + ":" +
            hex32(stride) + ":" +
            hex32(static_cast<std::uint32_t>(count)) + ":destructor/";
  (void)destroy;
}

void* __stdcall get_secondary_window(void* object) noexcept {
  const auto value = current->capture_window;
  events += std::string("gsw:secondary:") + hex32(value) + "/";
  (void)object;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::int32_t __stdcall is_window(void* window) noexcept {
  events += "iw:" + hex32(pointer_value(window)) + ":" +
            hex32(current->availability) + "/";
  return static_cast<std::int32_t>(current->availability);
}

std::int32_t __stdcall get_client_rect(
    void* window, void* rectangle) noexcept {
  auto* const rect = static_cast<std::int32_t*>(rectangle);
  rect[0] = 0x100;
  rect[1] = static_cast<std::int32_t>(current->values[3] >> 16U);
  rect[2] = 0x500;
  rect[3] = static_cast<std::int32_t>(current->values[3] & 0xffffU);
  events += "gcr:" + hex32(pointer_value(window)) + ":" +
            hex32(static_cast<std::uint32_t>(rect[0])) + ":" +
            hex32(static_cast<std::uint32_t>(rect[1])) + ":" +
            hex32(static_cast<std::uint32_t>(rect[2])) + ":" +
            hex32(static_cast<std::uint32_t>(rect[3])) + "/";
  return 1;
}

void __fastcall begin_suppressed_layout(
    void* object, void*, std::uint32_t first, std::uint32_t second) noexcept {
  events += std::string("begin:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(first) + ":" + hex32(second) + "/";
}

void __fastcall end_suppressed_layout(
    void* object, void*, std::uint32_t argument) noexcept {
  events += std::string("end:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(argument) + "/";
}

void __fastcall draw_action_row(
    void* object, void*, void* device_context, std::uint32_t row_index,
    std::uint32_t row_color) noexcept {
  events += std::string("row:") +
            (object == object_base ? "object" : hex32(pointer_value(object))) +
            ":" + hex32(pointer_value(device_context)) + ":" +
            hex32(row_index) + ":" + hex32(row_color) + "/";
}

std::uint32_t __stdcall set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  events += "st:" + hex32(pointer_value(device_context)) + ":" +
            hex32(color) + "/";
  return color;
}

std::int32_t __stdcall show_scroll_bar(
    void* window, int bar, std::int32_t show) noexcept {
  events += "ss:" + hex32(pointer_value(window)) + ":" +
            hex32(static_cast<std::uint32_t>(bar)) + ":" +
            hex32(static_cast<std::uint32_t>(show)) + "/";
  return 1;
}

std::int32_t __stdcall get_window_rect(
    void* window, void* rectangle) noexcept {
  auto* const rect = static_cast<std::int32_t*>(rectangle);
  rect[0] = 0x200;
  rect[1] = 0x300;
  rect[2] = 0x900;
  rect[3] = 0x700;
  events += "gwr:" + hex32(pointer_value(window));
  events += ':';
  events += hex32(static_cast<std::uint32_t>(rect[0]));
  events += ':';
  events += hex32(static_cast<std::uint32_t>(rect[1]));
  events += ':';
  events += hex32(static_cast<std::uint32_t>(rect[2]));
  events += ':';
  events += hex32(static_cast<std::uint32_t>(rect[3]));
  events += '/';
  return 1;
}

std::int32_t __stdcall set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  events += "sw:" + hex32(pointer_value(window)) + ":" +
            hex32(pointer_value(insert_after)) + ":" + hex32(x) + ":" +
            hex32(y) + ":" + hex32(width) + ":" + hex32(height) + ":" +
            hex32(flags) + "/";
  return 1;
}

std::int32_t __stdcall lock_window_update(void* window) noexcept {
  events += "lw:" + hex32(pointer_value(window)) + "/";
  return 1;
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  events += "swin:" + hex32(pointer_value(window)) + ":" +
            hex32(static_cast<std::uint32_t>(command)) + "/";
  return 1;
}

std::int32_t __stdcall destroy_window(void* window) noexcept {
  events += "dwin:" + hex32(pointer_value(window)) + "/";
  return static_cast<std::int32_t>(current->query_result);
}

void __cdecl repaint_window(
    void* window, std::uint32_t context) noexcept {
  events += "rep:" + hex32(pointer_value(window)) + ":" +
            hex32(context) + "/";
}

void __fastcall play_direct_sound(
    void* state, void*, std::uint32_t sound) noexcept {
  events += "snd:" + hex32(pointer_value(state)) + ":" +
            hex32(sound) + "/";
}

void install_hooks() noexcept {
  auto& hooks = caocao::native::action_panel_runtime_dependencies();
  hooks.free_block = &free_block;
  hooks.send_message = &send_message;
  hooks.update_window = &update_window;
  hooks.get_cursor_position = &get_cursor_position;
  hooks.window_from_point = &window_from_point;
  hooks.screen_to_client = &screen_to_client;
  hooks.panel_available = &panel_available;
  hooks.current_item = &current_item;
  hooks.item_count = &item_count;
  hooks.get_capture = &get_capture;
  hooks.release_capture = &release_capture;
  hooks.set_capture = &set_capture;
  hooks.get_window_long = &get_window_long;
  hooks.get_active_window = &get_active_window;
  hooks.get_parent = &get_parent;
  hooks.find_dialog_owner = &find_dialog_owner;
  hooks.set_focus = &set_focus;
  hooks.virtual_04 = &virtual_04;
  hooks.virtual_08 = &virtual_08;
  hooks.virtual_10 = &virtual_10;
  hooks.virtual_20 = &virtual_20;
  hooks.virtual_30 = &virtual_30;
  hooks.virtual_34 = &virtual_34;
  hooks.virtual_38 = &virtual_38;
  hooks.virtual_40 = &virtual_40;
  hooks.virtual_48 = &virtual_48;
  hooks.virtual_4c = &virtual_4c;
  hooks.virtual_50 = &virtual_50;
  hooks.secondary_10 = &secondary_10;
  hooks.apply_palette = &apply_palette;
  hooks.find_child_at_origin = &find_child_at_origin;
  hooks.attach_child = &attach_child;
  hooks.destroy_action_object = &destroy_action_object;
  hooks.destroy_action_objects = &destroy_action_objects;
  hooks.get_secondary_window = &get_secondary_window;
  hooks.is_window = &is_window;
  hooks.get_client_rect = &get_client_rect;
  hooks.begin_suppressed_layout = &begin_suppressed_layout;
  hooks.end_suppressed_layout = &end_suppressed_layout;
  hooks.draw_action_row = &draw_action_row;
  hooks.set_text_color = &set_text_color;
  hooks.show_scroll_bar = &show_scroll_bar;
  hooks.get_window_rect = &get_window_rect;
  hooks.set_window_pos = &set_window_pos;
  hooks.lock_window_update = &lock_window_update;
  hooks.show_window = &show_window;
  hooks.destroy_window = &destroy_window;
  hooks.repaint_window = &repaint_window;
  hooks.play_direct_sound = &play_direct_sound;
}

std::string run(const Vector& vector) {
  current = const_cast<Vector*>(&vector);
  events.clear();
  cursor_message_sent = false;
  std::array<std::uint8_t, 0x60> object{};
  std::array<std::int32_t, 4> rectangle = {
      static_cast<std::int32_t>(0xaaaaaaaaU),
      static_cast<std::int32_t>(0xbbbbbbbbU),
      static_cast<std::int32_t>(0xccccccccU),
      static_cast<std::int32_t>(0xddddddddU)};
  std::array<std::uint32_t, 4> values = vector.values;
  std::array<std::uint8_t, 0x28> effects{};
  std::array<std::uint8_t, 0x1c> item{};
  store(item.data(), 0x08U, vector.item_index);
  store(item.data(), 0x18U, vector.capture_window);
  object_base = object.data();
  array_base = reinterpret_cast<std::uint8_t*>(values.data());
  effect_base = effects.data();
  store(object.data(), 0x0cU, static_cast<std::uint32_t>(0x1000U));
  store(object.data(), 0x10U, static_cast<std::uint32_t>(0x2000U));
  store(object.data(), 0x14U, static_cast<std::uint8_t>(0x55U));
  store(object.data(), 0x18U,
        vector.array_nonnull != 0U
            ? pointer_value(values.data())
            : static_cast<std::uint32_t>(0U));
  store(object.data(), 0x1cU, vector.previous_item);
  store(object.data(), 0x20U,
        vector.function == 0x004652b9U ? vector.values[3]
                                        : static_cast<std::uint32_t>(0x99U));
  if (vector.function == 0x0046305aU ||
      vector.function == 0x0046364fU ||
      vector.function == 0x00463691U) {
    store(object.data(), 0x08U, vector.capture_window);
  }
  if (vector.function == 0x00463691U) {
    store(object.data(), 0x10U, pointer_value(effects.data()));
    store(object.data(), 0x14U, vector.previous_item);
    store(effects.data(), 0x04U, vector.values[2]);
    store(effects.data(), 0x18U, vector.values[3]);
  }
  if (vector.function == 0x00463e67U) {
    store(object.data(), 0x20U, vector.previous_item);
  }
  if (vector.function == 0x00463ecdU) {
    store(object.data(), 0x20U, vector.previous_item);
  }
  if (vector.function == 0x00463f36U ||
      vector.function == 0x00463f67U) {
    store(object.data(), 0x24U, vector.previous_item);
  }
  if (vector.function == 0x00464239U ||
      vector.function == 0x004649afU) {
    store(object.data(), 0x4cU, vector.values[2]);
  }
  if (vector.function == 0x004649afU) {
    store(object.data(), 0x28U, static_cast<std::uint32_t>(0x11112222U));
    store(object.data(), 0x2cU, static_cast<std::uint32_t>(0x33334444U));
  }
  if (vector.function == 0x00464599U) {
    store(object.data(), 0x28U, static_cast<std::uint32_t>(0x11111111U));
    store(object.data(), 0x2cU, static_cast<std::uint32_t>(0x22222222U));
    store(object.data(), 0x30U, static_cast<std::uint32_t>(0x33333333U));
    store(object.data(), 0x34U, static_cast<std::uint32_t>(0x44444444U));
    store(object.data(), 0x38U, static_cast<std::uint32_t>(0x55555555U));
  }

  std::uint32_t result = 0;
  if (vector.function == 0x00464fefU) {
    caocao::native::reset_action_panel_state_464fef(object.data(), nullptr);
  } else if (vector.function == 0x00464e1fU) {
    caocao::native::update_action_panel_item_464e1f(
        object.data(), nullptr, static_cast<std::int32_t>(vector.item_index));
  } else if (vector.function == 0x00464f8eU) {
    caocao::native::select_action_panel_current_item_464f8e(
        object.data(), nullptr);
  } else if (vector.function == 0x00464535U) {
    result = caocao::native::find_action_panel_selected_item_464535(
        object.data(), nullptr);
  } else if (vector.function == 0x00464599U) {
    caocao::native::draw_action_panel_item_464599(object.data(), nullptr,
                                                  item.data());
  } else if (vector.function == 0x004643dfU) {
    result = static_cast<std::uint32_t>(
        caocao::native::resize_action_panel_4643df(
            object.data(), nullptr,
            static_cast<std::int32_t>(vector.item_index)));
  } else if (vector.function == 0x0046403fU) {
    caocao::native::notify_action_panel_changed(object.data(), nullptr);
  } else if (vector.function == 0x00463ecdU) {
    result = caocao::native::action_panel_available_463ecd(
        object.data(), nullptr);
  } else if (vector.function == 0x00463636U) {
    caocao::native::attach_action_window_child_463636(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.values[0])));
  } else if (vector.function == 0x0046364fU) {
    caocao::native::destroy_action_window_46364f(object.data(), nullptr);
  } else if (vector.function == 0x00463691U) {
    result = caocao::native::route_action_window_message_463691(
        object.data(), nullptr, vector.item_index, vector.values[0],
        vector.values[1]);
  } else if (vector.function == 0x0046305aU) {
    caocao::native::set_action_window_visible_46305a(
        object.data(), nullptr,
        static_cast<std::int32_t>(vector.item_index));
  } else if (vector.function == 0x00463e67U) {
    caocao::native::begin_action_panel_capture_463e67(object.data(), nullptr);
  } else if (vector.function == 0x00463f36U) {
    caocao::native::begin_action_panel_update_463f36(object.data(), nullptr);
  } else if (vector.function == 0x00463f67U) {
    caocao::native::end_action_panel_update_463f67(object.data(), nullptr);
  } else if (vector.function == 0x00465225U) {
    result = caocao::native::validate_action_panel_capture_465225(
        object.data(), nullptr);
  } else if (vector.function == 0x00464e90U) {
    result = caocao::native::handle_action_panel_pointer_464e90(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.capture_window)),
        vector.item_index, static_cast<std::uint16_t>(vector.previous_item));
  } else if (vector.function == 0x004652b9U) {
    caocao::native::relay_action_panel_pointer_4652b9(
        object.data(), nullptr, vector.item_index,
        static_cast<std::uintptr_t>(vector.previous_item),
        static_cast<std::intptr_t>(vector.array_nonnull));
  } else if (vector.function == 0x00465053U) {
    const auto lparam = vector.array_nonnull == 1U
                            ? pointer_value(values.data())
                            : vector.array_nonnull;
    result = caocao::native::dispatch_action_panel_input_465053(
        object.data(), nullptr, vector.item_index, vector.previous_item,
        lparam);
  } else if (vector.function == 0x004651f7U) {
    result = caocao::native::paint_action_panel_4651f7(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.capture_window)));
  } else if (vector.function == 0x00464994U) {
    caocao::native::destroy_fixed_action_panel_objects_464994();
  } else if (vector.function == 0x00464a44U) {
    caocao::native::attach_action_child_at_origin_464a44(
        object.data(), nullptr);
  } else if (vector.function == 0x0046400eU) {
    result = static_cast<std::uint32_t>(
        caocao::native::query_action_panel_item_count_46400e(
            object.data(), nullptr));
  } else if (vector.function == 0x00463fdaU) {
    result = caocao::native::find_action_item_by_value_463fda(
        object.data(), nullptr, vector.item_index);
  } else if (vector.function == 0x00464060U) {
    result = static_cast<std::uint32_t>(
        caocao::native::redraw_action_item_by_value_464060(
            object.data(), nullptr, vector.item_index));
  } else if (vector.function == 0x00463dfaU) {
    result = static_cast<std::uint32_t>(
        caocao::native::delete_action_item_by_value_463dfa(
            object.data(), nullptr, vector.item_index));
  } else if (vector.function == 0x004644a6U) {
    result = caocao::native::handle_action_panel_cursor_4644a6(
        object.data(), nullptr);
  } else if (vector.function == 0x00464239U) {
    result = static_cast<std::uint32_t>(
        caocao::native::layout_action_panel_rectangle_464239(
            object.data(), nullptr, rectangle.data()));
    events += "rect:" + hex32(static_cast<std::uint32_t>(rectangle[0])) +
              ":" + hex32(static_cast<std::uint32_t>(rectangle[1])) + ":" +
              hex32(static_cast<std::uint32_t>(rectangle[2])) + ":" +
              hex32(static_cast<std::uint32_t>(rectangle[3])) + "/";
  } else if (vector.function == 0x004649afU) {
    caocao::native::draw_action_panel_rows_4649af(
        object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.capture_window)));
  } else {
    return "bad-function";
  }

  std::ostringstream output;
  output << "name=" << vector.name << " ret="
         << (cursor_message_sent ? std::string("uninitialized")
                                 : hex32(result))
         << " dialog=" << hex32(load<std::uint32_t>(object.data(), 0x0cU))
         << " control="
         << (effect_base != nullptr &&
                     load<std::uint32_t>(object.data(), 0x10U) ==
                         pointer_value(effect_base)
                 ? "effects"
                 : hex32(load<std::uint32_t>(object.data(), 0x10U)))
         << " len=" << hex32(load<std::uint8_t>(object.data(), 0x14U))
         << " array="
         << (load<std::uint32_t>(object.data(), 0x18U) == 0U ? "0" : "array")
         << " prev=" << hex32(load<std::uint32_t>(object.data(), 0x1cU))
         << " depth=" << hex32(load<std::uint32_t>(object.data(), 0x20U))
         << " events=" << events;
  if (vector.function == 0x00464599U) {
    output << " color=" << hex32(load<std::uint32_t>(object.data(), 0x3cU));
  } else if (vector.function == 0x00463f36U ||
             vector.function == 0x00463f67U) {
    output << " update="
           << hex32(load<std::uint32_t>(object.data(), 0x24U));
  } else if (vector.function == 0x004644a6U) {
    output << " cache=" << hex32(load<std::uint32_t>(object.data(), 0x4cU));
  }
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  install_hooks();
  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << run(vector) << '\n';
  }
  return 0;
}
