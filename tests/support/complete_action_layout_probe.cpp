#include <caocao/native/complete_action_layout.hpp>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t width;
  std::uint32_t height;
  CompleteActionLayoutRectangle rectangle;
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open layout vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 7U) throw std::runtime_error("bad layout row");
    Vector vector;
    vector.name = fields[0];
    vector.width = number(fields[1]);
    vector.height = number(fields[2]);
    vector.rectangle.left = static_cast<std::int32_t>(number(fields[3]));
    vector.rectangle.top = static_cast<std::int32_t>(number(fields[4]));
    vector.rectangle.right = static_cast<std::int32_t>(number(fields[5]));
    vector.rectangle.bottom = static_cast<std::int32_t>(number(fields[6]));
    vectors.push_back(vector);
  }
  return vectors;
}

const Vector* current = nullptr;
std::string events;

void event(const std::string& text) { events += text + '/'; }

std::uint32_t __cdecl window_value(std::uint32_t address) noexcept {
  if (address == 0x004B7508U) return 0x600000U;
  if (address == 0x004B5FD0U) return 0x810000U;
  if (address == 0x004867F8U) return current->width;
  return current->height;
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  return reinterpret_cast<void*>(0x700000U + static_cast<std::uint32_t>(id));
}

void* __stdcall set_parent(void* child, void* parent) noexcept {
  event("N=" + std::to_string(reinterpret_cast<std::uintptr_t>(child)) + ':' +
        std::to_string(reinterpret_cast<std::uintptr_t>(parent)));
  return parent;
}

std::int32_t __cdecl client_rect(
    void* window, CompleteActionLayoutRectangle* rectangle) noexcept {
  event("L=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)));
  *rectangle = current->rectangle;
  return 1;
}

std::int32_t __stdcall set_window_pos(
    void* window, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  event("W=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        std::to_string(flags));
  return 1;
}

std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  event("Q=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        std::to_string(repaint));
  return 1;
}

std::int32_t __stdcall show_window(void* window, std::int32_t command) noexcept {
  event("H=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(command));
  return 1;
}

void install() {
  auto& hooks = complete_action_layout_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.window_value = &window_value;
  hooks.set_parent = &set_parent;
  hooks.client_rect = &client_rect;
  hooks.set_window_pos = &set_window_pos;
  hooks.move_window = &move_window;
  hooks.show_window = &show_window;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install();
    for (const auto& vector : load(argv[1])) {
      current = &vector;
      events.clear();
      complete_action_layout_460863();
      std::cout << "name=" << vector.name << " events=" << events << '\n';
    }
    reset_complete_action_layout_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
