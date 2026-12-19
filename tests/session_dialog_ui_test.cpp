#include <caocao/native/session_dialog_ui.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

std::array<std::uint8_t, 0x20> rectangles{};
std::string events;
std::uintptr_t next_item = 0;

void* __stdcall get_dialog_item(void* window, std::int32_t item) noexcept {
  events += "g" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
            ":" + std::to_string(item) + ';';
  return reinterpret_cast<void*>(next_item);
}

int __stdcall enable_window(void* window, int enable) noexcept {
  events += "e" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
            ":" + std::to_string(enable) + ';';
  return 1;
}

std::uintptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  events += "s" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
            ":" + std::to_string(message) + ":" + std::to_string(wparam) +
            ":" + std::to_string(lparam) + ';';
  return 0;
}

int __stdcall point_in_rectangle(
    const void* rectangle, std::int32_t x, std::int32_t y) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(rectangle) -
                      reinterpret_cast<std::uintptr_t>(rectangles.data());
  events += "p" + std::to_string(offset) + ":" + std::to_string(x) + ":" +
            std::to_string(y) + ';';
  return x == 7 && y == 9 &&
         (offset == 0U || offset == 0x10U);
}

#define EXPECT(condition)                                                     \
  do {                                                                        \
    if (!(condition)) {                                                       \
      std::cerr << "expectation failed at line " << __LINE__ << '\n';        \
      std::abort();                                                           \
    }                                                                         \
  } while (false)

void put_u32(std::array<std::uint8_t, 0x120>& object,
             std::size_t offset, std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

void put_pointer(std::array<std::uint8_t, 0x120>& object,
                 std::size_t offset, void* value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

std::uint32_t get_u32(const std::array<std::uint8_t, 0x120>& object,
                      std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

}  // namespace

int main() {
  using namespace caocao::native;

  auto& deps = session_dialog_ui_dependencies();
  deps.get_dialog_item = &get_dialog_item;
  deps.enable_window = &enable_window;
  deps.send_message = &send_message;
  deps.point_in_rectangle = &point_in_rectangle;
  deps.point_rectangles = rectangles.data();
  next_item = 0x11110000U;

  std::array<std::uint8_t, 0x120> object{};
  object.fill(0xa5U);
  put_pointer(object, 0x88, reinterpret_cast<void*>(0x22220000U));
  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 3U);

  events.clear();
  set_session_selection_45c085(object.data(), 0x03U);
  EXPECT(object[0x09] == 0x03U);
  EXPECT(events == "g572653568:1;e286326784:1;");

  events.clear();
  set_session_selection_45c085(object.data(), 0xffU);
  EXPECT(object[0x09] == 0xffU);
  EXPECT(events == "g572653568:1;e286326784:0;");

  put_u32(object, 0x108, 0U);
  events.clear();
  attach_session_dialog_window_45c528(
      object.data(), reinterpret_cast<void*>(0x33330000U));
  EXPECT(get_u32(object, 0x88) == 0x33330000U);
  EXPECT(events.empty());

  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 9U);
  events.clear();
  attach_session_dialog_window_45c528(
      object.data(), reinterpret_cast<void*>(0x44440000U));
  EXPECT(events.empty());

  put_u32(object, 0x10c, 3U);
  events.clear();
  attach_session_dialog_window_45c528(object.data(), nullptr);
  EXPECT(events == "g1145307136:1;e286326784:1;");

  events.clear();
  send_session_previous_command_45d275(object.data());
  send_session_next_command_45d299(object.data());
  EXPECT(events ==
         "s1145307136:273:1:0;s1145307136:273:2:0;");

  std::array<std::int32_t, 2> point{{7, 9}};
  events.clear();
  EXPECT(session_hover_region_45df3c(point.data()) == 0U);
  EXPECT(events == "p0:7:9;");

  point = {{8, 9}};
  events.clear();
  EXPECT(session_hover_region_45df3c(point.data()) == 0xffU);
  EXPECT(events == "p0:8:9;p16:8:9;");

  reset_session_dialog_ui_dependencies();
  return 0;
}
