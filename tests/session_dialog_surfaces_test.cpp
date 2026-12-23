#include <caocao/native/session_dialog_surfaces.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <vector>

namespace native = caocao::native;
namespace {

struct Event {
  char kind;
  std::uintptr_t first;
  std::uintptr_t second;
  std::uintptr_t third;
  std::uintptr_t fourth;
};

std::vector<Event> events;
std::uint32_t width = 0;
std::uint32_t height = 0;
constexpr std::array<std::uintptr_t, 3> windows = {{
    0x11110000U, 0x22220000U, 0x33330000U}};
constexpr std::array<std::int32_t, 3> surfaces = {{7, 8, 16}};

std::int32_t __stdcall show(void* window, std::int32_t command) noexcept {
  events.push_back({'w', reinterpret_cast<std::uintptr_t>(window),
                    static_cast<std::uintptr_t>(command), 0, 0});
  return 1;
}
void* __stdcall parent(void* child, void* owner) noexcept {
  events.push_back({'p', reinterpret_cast<std::uintptr_t>(child),
                    reinterpret_cast<std::uintptr_t>(owner), 0, 0});
  return owner;
}
void __cdecl select(std::int32_t surface) noexcept {
  events.push_back({'s', static_cast<std::uintptr_t>(surface), 0, 0, 0});
}
void __cdecl refresh() noexcept {
  events.push_back({'r', 0, 0, 0, 0});
}
void __cdecl configure(std::uint32_t state, std::uint32_t color,
                       std::uint32_t tail) noexcept {
  events.push_back({'c', state, color, tail, 0});
}
void __cdecl clip(std::int32_t x, std::int32_t y, std::int32_t w,
                  std::int32_t h) noexcept {
  events.push_back({'k', static_cast<std::uintptr_t>(x),
                    static_cast<std::uintptr_t>(y),
                    static_cast<std::uintptr_t>(w),
                    static_cast<std::uintptr_t>(h)});
}
std::uint32_t __fastcall read_width(const void*, void*) noexcept {
  return width;
}
std::uint32_t __fastcall read_height(const void*, void*) noexcept {
  return height;
}
void check(bool value) {
  if (!value) std::abort();
}

void run(std::uint32_t width_value, std::uint32_t height_value,
         std::int32_t expected_width, std::int32_t expected_height) {
  width = width_value;
  height = height_value;
  events.clear();
  native::restore_session_dialog_surfaces();
  check(events.size() == 19);
  for (std::size_t index = 0; index < windows.size(); ++index) {
    const auto base = index * 6U;
    check(events[base].kind == 'w');
    check(events[base].first == windows[index]);
    check(events[base].second == 0);
    check(events[base + 1].kind == 's');
    check(events[base + 1].first ==
          static_cast<std::uintptr_t>(surfaces[index]));
    check(events[base + 2].kind == 'r');
    check(events[base + 3].kind == 'c');
    check(events[base + 3].first == 0 && events[base + 3].second == 0x1f);
    check(events[base + 4].kind == 's' && events[base + 4].first == 0);
    check(events[base + 5].kind == 'p');
    check(events[base + 5].first == windows[index]);
    check(events[base + 5].second == 0x44440000U);
  }
  check(events[18].kind == 'k');
  check(events[18].first == 0 && events[18].second == 0x28);
  check(static_cast<std::int32_t>(events[18].third) == expected_width);
  check(static_cast<std::int32_t>(events[18].fourth) == expected_height);
}

}  // namespace

int main() {
  native::session_dialog_surface_dependencies() = {
      &show, &parent, &select, &refresh, &configure, &clip,
      &read_width, &read_height, windows.data(), surfaces.data(),
      reinterpret_cast<void*>(0x44440000U),
      reinterpret_cast<const void*>(0x55550000U)};
  run(0, 0, 0, 40);
  run(47, 47, 48, 88);
  run(48, 48, 48, 88);
  run(95, 95, 96, 136);
  native::reset_session_dialog_surface_dependencies();
  return 0;
}
