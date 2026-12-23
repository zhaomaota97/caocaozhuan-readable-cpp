#include <caocao/native/session_dialog_surfaces.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace native = caocao::native;
namespace {

struct Vector {
  std::string name;
  std::uint32_t width;
  std::uint32_t height;
};

constexpr std::array<std::uintptr_t, 3> windows = {{
    0x11110000U, 0x22220000U, 0x33330000U}};
constexpr std::array<std::int32_t, 3> surfaces = {{7, 8, 16}};
std::uint32_t width = 0;
std::uint32_t height = 0;
std::string events;

int window_index(std::uintptr_t window) {
  const auto found = std::find(windows.begin(), windows.end(), window);
  return found == windows.end() ? -1 : static_cast<int>(found - windows.begin());
}

std::string hex32(std::uintptr_t value) {
  std::ostringstream output;
  output << std::hex << static_cast<std::uint32_t>(value);
  return output.str();
}

std::int32_t __stdcall show(void* window, std::int32_t command) noexcept {
  events += 'w';
  events += std::to_string(window_index(
      reinterpret_cast<std::uintptr_t>(window)));
  events += ':';
  events += std::to_string(command);
  events += ';';
  return 1;
}
void* __stdcall set_parent(void* child, void* owner) noexcept {
  events += 'p';
  events += std::to_string(window_index(
      reinterpret_cast<std::uintptr_t>(child)));
  events += ':';
  events += std::to_string(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(owner)));
  events += ';';
  return owner;
}
void __cdecl select(std::int32_t surface) noexcept {
  events += 's';
  events += std::to_string(surface);
  events += ';';
}
void __cdecl refresh() noexcept { events += 'r'; events += ';'; }
void __cdecl configure(std::uint32_t state, std::uint32_t color,
                       std::uint32_t tail) noexcept {
  events += 'c';
  events += hex32(state);
  events += ':';
  events += hex32(color);
  events += ':';
  events += hex32(tail);
  events += ';';
}
void __cdecl clip(std::int32_t x, std::int32_t y, std::int32_t w,
                  std::int32_t h) noexcept {
  events += 'k';
  events += std::to_string(x);
  events += ':';
  events += std::to_string(y);
  events += ':';
  events += std::to_string(w);
  events += ':';
  events += std::to_string(h);
  events += ';';
}
std::uint32_t __fastcall read_width(const void*, void*) noexcept {
  return width;
}
std::uint32_t __fastcall read_height(const void*, void*) noexcept {
  return height;
}
std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string header;
  std::getline(input, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(input, line)) {
    std::replace(line.begin(), line.end(), '\t', ' ');
    std::istringstream row(line);
    Vector vector{};
    std::string width_text;
    std::string height_text;
    row >> vector.name >> width_text >> height_text;
    vector.width = static_cast<std::uint32_t>(std::stoul(width_text, nullptr, 16));
    vector.height = static_cast<std::uint32_t>(std::stoul(height_text, nullptr, 16));
    result.push_back(vector);
  }
  return result;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  native::session_dialog_surface_dependencies() = {
      &show, &set_parent, &select, &refresh, &configure, &clip,
      &read_width, &read_height, windows.data(), surfaces.data(),
      reinterpret_cast<void*>(0x44440000U),
      reinterpret_cast<const void*>(0x55550000U)};
  for (const auto& vector : load_vectors(argv[1])) {
    width = vector.width;
    height = vector.height;
    events.clear();
    native::restore_session_dialog_surfaces();
    std::cout << vector.name << '|' << events << '\n';
  }
  native::reset_session_dialog_surface_dependencies();
  return 0;
}
