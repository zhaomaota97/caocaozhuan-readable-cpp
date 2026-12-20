#include <caocao/native/action_panel_redraw.hpp>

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
  std::uint32_t dialog;
};

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open redraw vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string name;
    std::string dialog;
    if (!std::getline(row, name, '\t') || !std::getline(row, dialog)) {
      throw std::runtime_error("bad redraw row");
    }
    vectors.push_back({name, static_cast<std::uint32_t>(
                                 std::stoul(dialog, nullptr, 16))});
  }
  return vectors;
}

std::string events;
void event(const std::string& text) { events += text + '/'; }

void* __stdcall get_item(void* dialog, std::int32_t id) noexcept {
  event("g=" + std::to_string(reinterpret_cast<std::uintptr_t>(dialog)) +
        ':' + std::to_string(id));
  return reinterpret_cast<void*>(0x700000U + static_cast<std::uint32_t>(id));
}

std::int32_t __stdcall redraw(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  event("R=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(reinterpret_cast<std::uintptr_t>(rectangle)) +
        ':' + std::to_string(reinterpret_cast<std::uintptr_t>(region)) + ':' +
        std::to_string(flags));
  return 1;
}

void install() {
  auto& hooks = action_panel_redraw_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.redraw_window = &redraw;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install();
    for (const auto& vector : load(argv[1])) {
      events.clear();
      redraw_action_panel_controls_47963c(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              vector.dialog)));
      std::cout << "name=" << vector.name << " events=" << events << '\n';
    }
    reset_action_panel_redraw_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
