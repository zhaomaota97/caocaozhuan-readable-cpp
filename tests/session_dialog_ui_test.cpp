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
void* captured_window = nullptr;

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

int __cdecl format_status_text(char* buffer, const char*, std::uint32_t first,
                               std::uint32_t second) noexcept {
  events += "w:" + std::to_string(first) + ":" + std::to_string(second) + ';';
  std::strcpy(buffer, "status");
  return 6;
}

std::uintptr_t __stdcall send_dialog_item_message(
    void* window, std::int32_t item, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  events += "m" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
            ":" + std::to_string(item) + ":" + std::to_string(message) + ":" +
            std::to_string(wparam) + ":" +
            std::string(reinterpret_cast<const char*>(lparam)) + ';';
  return 0;
}

void* __stdcall set_capture(void* window) noexcept {
  events += "c" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
            ';';
  return window;
}

void* __stdcall get_capture() noexcept {
  events += "q;";
  return captured_window;
}

void __cdecl notify_hover_owner(void* owner,
                                std::uint32_t argument) noexcept {
  events += "n" + std::to_string(reinterpret_cast<std::uintptr_t>(owner)) +
            ":" + std::to_string(argument) + ';';
}

void refresh_hover(void* object) noexcept {
  events += "r" + std::to_string(reinterpret_cast<std::uintptr_t>(object)) +
            ';';
}

void __cdecl activate_unit(std::uint32_t value) noexcept {
  events += "a" + std::to_string(value) + ';';
}

void* __stdcall set_active_window(void* window) noexcept {
  events += "w" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
            ';';
  return window;
}

void __cdecl begin_render() noexcept { events += "b;"; }
void __cdecl end_render() noexcept { events += "z;"; }
void __cdecl select_surface(std::uint32_t surface) noexcept {
  events += "t" + std::to_string(surface) + ';';
}
void render_session_item(void*, std::uint32_t index) noexcept {
  events += "i" + std::to_string(index) + ';';
}
void refresh_session_unit(void*, std::uint32_t index) noexcept {
  events += "u" + std::to_string(index) + ';';
}

void __cdecl configure_surface(std::uint32_t state, std::uint32_t color,
                               std::uint32_t tail_color) noexcept {
  events += "h" + std::to_string(state) + ":" + std::to_string(color) + ":" +
            std::to_string(tail_color) + ';';
}

void __cdecl draw_bitmap(std::int32_t x, std::int32_t y, std::uint32_t width,
                         std::int32_t height,
                         const std::uint8_t* bitmap) noexcept {
  events += "d" + std::to_string(x) + ":" + std::to_string(y) + ":" +
            std::to_string(width) + ":" + std::to_string(height) + ":" +
            std::to_string(reinterpret_cast<std::uintptr_t>(bitmap)) + ';';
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
  deps.format_status_text = &format_status_text;
  deps.send_dialog_item_message = &send_dialog_item_message;
  deps.set_capture = &set_capture;
  deps.get_capture = &get_capture;
  deps.notify_hover_owner = &notify_hover_owner;
  deps.refresh_hover = &refresh_hover;
  deps.activate_unit = &activate_unit;
  deps.set_active_window = &set_active_window;
  deps.begin_render = &begin_render;
  deps.end_render = &end_render;
  deps.select_surface = &select_surface;
  deps.render_session_item = &render_session_item;
  deps.refresh_session_unit = &refresh_session_unit;
  deps.configure_surface = &configure_surface;
  deps.draw_bitmap = &draw_bitmap;
  deps.hover_window = reinterpret_cast<void*>(0x55667788U);
  deps.active_window = reinterpret_cast<void*>(0x66778899U);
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

  put_u32(object, 0x88, 0x44440000U);
  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 3U);
  events.clear();
  update_session_status_text_45daa5(object.data());
  EXPECT(events == "w:4:3;m1145307136:1388:12:0:status;");

  put_u32(object, 0x104, 0x7fU);
  point = {{7, 9}};
  events.clear();
  EXPECT(enter_session_hover_45dfa6(object.data(), point.data()) == 0U);
  EXPECT(object[0x104] == 0U);
  EXPECT(events.starts_with("p0:7:9;c1432778632;n"))
      ;
  EXPECT(events.ends_with(";r" +
                          std::to_string(reinterpret_cast<std::uintptr_t>(
                              object.data())) +
                          ';'));

  point = {{50, 50}};
  events.clear();
  EXPECT(enter_session_hover_45dfa6(object.data(), point.data()) == 0xffU);
  EXPECT(events == "p0:50:50;p16:50:50;");

  captured_window = reinterpret_cast<void*>(0x11223344U);
  put_u32(object, 0x104, 0xffU);
  point = {{7, 9}};
  events.clear();
  EXPECT(track_session_hover_45e002(object.data(), point.data()) == 0xffU);
  EXPECT(events == "q;");

  put_u32(object, 0x104, 0U);
  events.clear();
  EXPECT(track_session_hover_45e002(object.data(), point.data()) == 0xffU);
  EXPECT(object[0x104] == 0xffU);
  EXPECT(events.starts_with("q;r"));

  std::array<std::uint8_t, 8> unit_record{};
  unit_record[0] = 0xcdU;
  unit_record[1] = 0xabU;
  std::array<void*, 8> unit_records{};
  unit_records.fill(unit_record.data());
  put_pointer(object, 0x00, unit_records.data());
  object[0x08] = 3U;
  events.clear();
  finalize_session_selection_45d7af(object.data());
  EXPECT(events == "a3021;w1719109785;");

  object[0x08] = 0xffU;
  events.clear();
  finalize_session_selection_45d7af(object.data());
  EXPECT(events.empty());

  put_u32(object, 0x04, 2U);
  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 3U);
  events.clear();
  render_session_items_45d217(object.data());
  EXPECT(events == "b;i0;i1;t7;z;t0;w:4:3;m1145307136:1388:12:0:status;");

  put_u32(object, 0x108, 2U);
  events.clear();
  refresh_session_units_45ce20(object.data());
  EXPECT(events == "b;u0;u1;z;w:2:3;m1145307136:1388:12:0:status;");

  put_u32(object, 0x6c, 0x20000000U);
  put_u32(object, 0x70, 1U);
  put_u32(object, 0x44, 0x30000000U);
  put_u32(object, 0x48, 1U);
  object[0x2a] = 2U;
  events.clear();
  draw_session_unit_45cca0(object.data(), 1U);
  EXPECT(events ==
         "t8;b;h0:31:0;d51:1:48:48:536873216;z;t0;");

  events.clear();
  draw_session_unit_with_overlay_45cd34(object.data(), 2U);
  EXPECT(events ==
         "t8;b;h0:31:0;d101:1:48:48:536875520;h4:31:0;"
         "d101:1:48:48:805310976;h0:31:0;z;t0;");

  reset_session_dialog_ui_dependencies();
  return 0;
}
