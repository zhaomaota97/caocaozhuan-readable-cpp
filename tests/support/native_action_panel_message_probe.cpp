#include <caocao/native/action_panel_message.hpp>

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
  std::uint32_t message = 0;
  std::uint32_t window = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::uint32_t initial_dialog = 0;
  std::uint32_t initial_control = 0;
  std::uint32_t row_window = 0;
  std::uint32_t row_code = 0;
  std::uint32_t row_item = 0;
  std::uint32_t row_action = 0;
  std::uint32_t row_dc = 0;
  std::uint32_t child = 0;
  std::uint32_t control = 0;
  std::uint32_t send_result = 0;
  std::uint32_t paint_result = 0;
};

Vector* current = nullptr;
std::string events;
std::uint8_t* object_base = nullptr;
std::uint8_t* row_base = nullptr;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

std::string pointer_label(const void* pointer) {
  if (pointer == nullptr) return "0";
  if (pointer == row_base) return "row";
  if (pointer == object_base) return "object";
  if (pointer == object_base + 0x40U) return "object+40";
  return hex32(pointer_value(pointer));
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
  if (!stream) throw std::runtime_error("cannot open message vectors");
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
    if (fields.size() != 16U) throw std::runtime_error("bad vector");
    Vector vector;
    vector.name = fields[0];
    vector.message = number(fields[1]);
    vector.window = number(fields[2]);
    vector.wparam = number(fields[3]);
    vector.lparam = number(fields[4]);
    vector.initial_dialog = number(fields[5]);
    vector.initial_control = number(fields[6]);
    vector.row_window = number(fields[7]);
    vector.row_code = number(fields[8]);
    vector.row_item = number(fields[9]);
    vector.row_action = number(fields[10]);
    vector.row_dc = number(fields[11]);
    vector.child = number(fields[12]);
    vector.control = number(fields[13]);
    vector.send_result = number(fields[14]);
    vector.paint_result = number(fields[15]);
    result.push_back(vector);
  }
  return result;
}

void* __stdcall get_dialog_item(void* dialog, std::int32_t identifier) noexcept {
  events += "g:" + hex32(pointer_value(dialog)) + ":" +
            hex32(static_cast<std::uint32_t>(identifier)) + ":" +
            hex32(current->control) + "/";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->control));
}

void* __cdecl find_child_at_origin(void* parent) noexcept {
  events += "h:" + hex32(pointer_value(parent)) + "/";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(current->child));
}

void __fastcall set_control_window(
    void* object, void*, void* window) noexcept {
  const auto object_value = pointer_value(object);
  const auto base_value = pointer_value(object_base);
  events += (object_value == base_value + 0x40U ? "s40:" : "s0:") +
            hex32(pointer_value(window)) + "/";
}

void __cdecl install_palette(void* device_context) noexcept {
  events += "p:" + hex32(pointer_value(device_context)) + "/";
}

std::uint32_t __cdecl paint_unmatched_row(
    void* rectangle, std::uint32_t mode, void* clip) noexcept {
  events += "u:" + pointer_label(rectangle) + ":" + hex32(mode) + ":" +
            pointer_label(clip) + ":" + hex32(current->paint_result) +
            "/";
  return current->paint_result;
}

void __fastcall format_action_selection(void* object, void*) noexcept {
  events += "f:" + pointer_label(object) + "/";
}

void __cdecl activate_window(void* window) noexcept {
  events += "a:" + hex32(pointer_value(window)) + "/";
}

void __cdecl refresh_window(void* window) noexcept {
  events += "r:" + hex32(pointer_value(window)) + "/";
}

void __cdecl draw_control_135(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* parameters, void* clip) noexcept {
  events += "d35:" + hex32(pointer_value(device_context)) + ":" +
            pointer_label(rectangle) + ":" + hex32(mode) + ":" +
            pointer_label(parameters) + ":" + pointer_label(clip) +
            "/";
}

void __cdecl draw_control_136(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept {
  events += "d36:" + hex32(pointer_value(device_context)) + ":" +
            pointer_label(rectangle) + ":" + hex32(mode) + ":" +
            pointer_label(clip) + "/";
}

void __cdecl draw_control_138(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept {
  events += "d38:" + hex32(pointer_value(device_context)) + ":" +
            pointer_label(rectangle) + ":" + hex32(mode) + ":" +
            pointer_label(clip) + "/";
}

void virtual_noargs(void* object, const char* name) noexcept {
  events += name + (":" + pointer_label(object) + "/");
}

void virtual_28(void* object) noexcept { virtual_noargs(object, "v28"); }
void virtual_40(void* object) noexcept { virtual_noargs(object, "v40"); }
void virtual_44(void* object) noexcept { virtual_noargs(object, "v44"); }

void virtual_2c(void* object, void* argument) noexcept {
  events += "v2c:" + pointer_label(object) + ":" +
            pointer_label(argument) + "/";
}

void virtual_30(void* object, std::uint32_t argument) noexcept {
  events += "v30:" + pointer_label(object) + ":" + hex32(argument) +
            "/";
}

void virtual_3c(void* object, std::uint32_t argument) noexcept {
  events += "v3c:" + pointer_label(object) + ":" + hex32(argument) +
            "/";
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  events += "m:" + hex32(pointer_value(window)) + ":" + hex32(message) + ":" +
            hex32(static_cast<std::uint32_t>(wparam)) + ":" +
            hex32(static_cast<std::uint32_t>(lparam)) + ":" +
            hex32(current->send_result) + "/";
  return current->send_result;
}

void install_hooks() noexcept {
  auto& hooks = caocao::native::action_panel_message_dependencies();
  hooks.get_dialog_item = &get_dialog_item;
  hooks.find_child_at_origin = &find_child_at_origin;
  hooks.set_control_window = &set_control_window;
  hooks.install_palette = &install_palette;
  hooks.paint_unmatched_row = &paint_unmatched_row;
  hooks.format_action_selection = &format_action_selection;
  hooks.activate_window = &activate_window;
  hooks.refresh_window = &refresh_window;
  hooks.draw_control_135 = &draw_control_135;
  hooks.draw_control_136 = &draw_control_136;
  hooks.draw_control_138 = &draw_control_138;
  hooks.virtual_28 = &virtual_28;
  hooks.virtual_2c = &virtual_2c;
  hooks.virtual_30 = &virtual_30;
  hooks.virtual_3c = &virtual_3c;
  hooks.virtual_40 = &virtual_40;
  hooks.virtual_44 = &virtual_44;
  hooks.send_message = &send_message;
}

std::string run(const Vector& vector) {
  current = const_cast<Vector*>(&vector);
  events.clear();

  std::array<std::uint8_t, 0x80> object{};
  std::array<std::uint8_t, 0x40> row{};
  object_base = object.data();
  row_base = row.data();
  store(object.data(), 0x0cU, vector.initial_dialog);
  store(object.data(), 0x10U, vector.initial_control);
  store(row.data(), 0x00U, vector.row_window);
  store(row.data(), 0x08U, vector.row_code);
  store(row.data(), 0x0cU, vector.row_item);
  store(row.data(), 0x10U, vector.row_action);
  store(row.data(), 0x14U, vector.row_window);
  store(row.data(), 0x18U, vector.row_dc);

  const auto lparam = vector.message == 0x110U
                          ? static_cast<std::uintptr_t>(vector.lparam)
                          : reinterpret_cast<std::uintptr_t>(row.data());

  const auto result = caocao::native::dispatch_action_panel_message_464a97(
      object.data(), nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.message, static_cast<std::uintptr_t>(vector.wparam),
      lparam);

  std::ostringstream output;
  output << "name=" << vector.name << " ret=" << hex32(result)
         << " dialog=" << hex32(load<std::uint32_t>(object.data(), 0x0cU))
         << " control=" << hex32(load<std::uint32_t>(object.data(), 0x10U))
         << " events=" << events;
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
