#include <caocao/native/session_dialog_ui.hpp>

#include <algorithm>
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
const std::uint8_t* captured_local_bitmap = nullptr;

bool contains_chars(const std::string& text,
                    std::initializer_list<char> chars) {
  return text.find(std::string(chars)) != std::string::npos;
}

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
void mock_render_session_item(void*, std::uint32_t index) noexcept {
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
  const std::string address =
      bitmap == captured_local_bitmap
          ? "L"
          : std::to_string(reinterpret_cast<std::uintptr_t>(bitmap));
  events += "d" + std::to_string(x) + ":" + std::to_string(y) + ":" +
            std::to_string(width) + ":" + std::to_string(height) + ":" +
            address + ';';
}

void __cdecl capture_bitmap(std::int32_t x, std::int32_t y,
                            std::uint32_t width, std::int32_t height,
                            std::uint8_t* bitmap) noexcept {
  captured_local_bitmap = bitmap;
  events += "K" + std::to_string(x) + ":" + std::to_string(y) + ":" +
            std::to_string(width) + ":" + std::to_string(height) + ';';
}

void __cdecl shade_palette(
    std::uint32_t width, std::int32_t height, const std::uint8_t* bitmap,
    const std::uint8_t* source, std::uint8_t* mask,
    std::uint8_t value_0b, std::int32_t value_00,
    const std::uint8_t* optional, std::uint8_t value_06) noexcept {
  captured_local_bitmap = mask;
  events += "P" + std::to_string(width) + ":" + std::to_string(height) + ":" +
            std::to_string(reinterpret_cast<std::uintptr_t>(bitmap)) + ":" +
            std::to_string(value_0b) + ":" + std::to_string(value_00) + ":" +
            std::to_string(value_06) + ":" +
            (source == mask ? "1" : "0") + ":" +
            (optional == nullptr ? "1" : "0") + ';';
}

void __cdecl shade_bitmap(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t blue, std::uint8_t green, std::uint8_t red,
    std::uint8_t transparent, std::int32_t mode) noexcept {
  captured_local_bitmap = pixels;
  events += 'B' + std::to_string(width) + ':' + std::to_string(height) +
            ':' + std::to_string(blue) + ':' + std::to_string(green) +
            ':' + std::to_string(red) + ':' +
            std::to_string(transparent) + ':' + std::to_string(mode) + ';';
}

void __cdecl move_text(std::uint32_t x, std::uint32_t y) noexcept {
  events += "X" + std::to_string(x) + ":" + std::to_string(y) + ';';
}
void __cdecl set_text_surface_state(std::uint32_t value) noexcept {
  events += "S" + std::to_string(value) + ';';
}
void __cdecl set_text_shadow_enabled(std::uint32_t value) noexcept {
  events += "E" + std::to_string(value) + ';';
}
void __cdecl set_text_shadow_index(std::uint32_t value) noexcept {
  events += "I" + std::to_string(value) + ';';
}
void __cdecl set_text_color(std::uint32_t value) noexcept {
  events += "C" + std::to_string(value) + ';';
}
void __cdecl set_text_tail_color(std::uint32_t value) noexcept {
  events += "L" + std::to_string(value) + ';';
}
void __cdecl draw_level(const char* format, std::uint32_t level) noexcept {
  events += "N" + std::string(format) + ":" + std::to_string(level) + ';';
}
void __cdecl draw_unit_name(const char* name) noexcept {
  events += "Q" + std::string(name) + ';';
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
  reset_session_dialog_ui_dependencies();
#define EXPECT_DEFAULT_CALLBACK(member) EXPECT(deps.member != nullptr)
  EXPECT_DEFAULT_CALLBACK(get_dialog_item);
  EXPECT_DEFAULT_CALLBACK(enable_window);
  EXPECT_DEFAULT_CALLBACK(send_message);
  EXPECT_DEFAULT_CALLBACK(point_in_rectangle);
  EXPECT_DEFAULT_CALLBACK(format_status_text);
  EXPECT_DEFAULT_CALLBACK(send_dialog_item_message);
  EXPECT_DEFAULT_CALLBACK(set_capture);
  EXPECT_DEFAULT_CALLBACK(get_capture);
  EXPECT_DEFAULT_CALLBACK(notify_hover_owner);
  EXPECT_DEFAULT_CALLBACK(refresh_hover);
  EXPECT_DEFAULT_CALLBACK(activate_unit);
  EXPECT_DEFAULT_CALLBACK(set_active_window);
  EXPECT_DEFAULT_CALLBACK(begin_render);
  EXPECT_DEFAULT_CALLBACK(end_render);
  EXPECT_DEFAULT_CALLBACK(select_surface);
  EXPECT_DEFAULT_CALLBACK(render_session_item);
  EXPECT_DEFAULT_CALLBACK(refresh_session_unit);
  EXPECT_DEFAULT_CALLBACK(configure_surface);
  EXPECT_DEFAULT_CALLBACK(draw_bitmap);
  EXPECT_DEFAULT_CALLBACK(capture_bitmap);
  EXPECT_DEFAULT_CALLBACK(shade_palette);
  EXPECT_DEFAULT_CALLBACK(shade_bitmap);
  EXPECT_DEFAULT_CALLBACK(move_text);
  EXPECT_DEFAULT_CALLBACK(set_text_surface_state);
  EXPECT_DEFAULT_CALLBACK(set_text_shadow_enabled);
  EXPECT_DEFAULT_CALLBACK(set_text_shadow_index);
  EXPECT_DEFAULT_CALLBACK(set_text_color);
  EXPECT_DEFAULT_CALLBACK(set_text_tail_color);
  EXPECT_DEFAULT_CALLBACK(draw_level);
  EXPECT_DEFAULT_CALLBACK(draw_unit_name);
  EXPECT(deps.point_rectangles != nullptr);
#undef EXPECT_DEFAULT_CALLBACK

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
  deps.render_session_item = &mock_render_session_item;
  deps.refresh_session_unit = &refresh_session_unit;
  deps.configure_surface = &configure_surface;
  deps.draw_bitmap = &draw_bitmap;
  deps.capture_bitmap = &capture_bitmap;
  deps.shade_palette = &shade_palette;
  deps.shade_bitmap = &shade_bitmap;
  deps.move_text = &move_text;
  deps.set_text_surface_state = &set_text_surface_state;
  deps.set_text_shadow_enabled = &set_text_shadow_enabled;
  deps.set_text_shadow_index = &set_text_shadow_index;
  deps.set_text_color = &set_text_color;
  deps.set_text_tail_color = &set_text_tail_color;
  deps.draw_level = &draw_level;
  deps.draw_unit_name = &draw_unit_name;
  deps.hover_window = reinterpret_cast<void*>(0x55667788U);
  deps.active_window = reinterpret_cast<void*>(0x66778899U);
  deps.point_rectangles = rectangles.data();
  next_item = 0x11110000U;

  std::array<std::uint8_t, 0x120> object{};
  captured_local_bitmap = nullptr;
  object.fill(0xa5U);
  put_pointer(object, 0x88, reinterpret_cast<void*>(0x22220000U));
  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 3U);

  std::array<std::uint8_t, 0xE00 * 2> item_graphics{};
  std::array<std::uint8_t, 0x58 * 0x10> panel_pixels{};
  std::array<std::uint8_t, 0x900 * 0x0F> unit_icons{};
  put_u32(object, 0x50, 0x100000U);
  put_u32(object, 0x58, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(item_graphics.data())));
  put_u32(object, 0x5c, 1U);
  put_u32(object, 0x64, 0x100000U);
  put_u32(object, 0x6c, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(unit_icons.data())));
  put_u32(object, 0x70, 1U);
  put_u32(object, 0x78, 0x100000U);
  put_u32(object, 0x80, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(panel_pixels.data())));
  put_u32(object, 0x84, 1U);

  events.clear();
  set_session_selection(object.data(), 0x03U);
  EXPECT(object[0x09] == 0x03U);
  EXPECT(events == "g572653568:1;e286326784:1;");

  events.clear();
  set_session_selection(object.data(), 0xffU);
  EXPECT(object[0x09] == 0xffU);
  EXPECT(events == "g572653568:1;e286326784:0;");

  put_u32(object, 0x108, 0U);
  events.clear();
  attach_session_dialog_window(
      object.data(), reinterpret_cast<void*>(0x33330000U));
  EXPECT(get_u32(object, 0x88) == 0x33330000U);
  EXPECT(events.empty());

  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 9U);
  events.clear();
  attach_session_dialog_window(
      object.data(), reinterpret_cast<void*>(0x44440000U));
  EXPECT(events.empty());

  put_u32(object, 0x10c, 3U);
  events.clear();
  attach_session_dialog_window(object.data(), nullptr);
  EXPECT(events == "g1145307136:1;e286326784:1;");

  events.clear();
  send_session_previous_command(object.data());
  send_session_next_command(object.data());
  EXPECT(events ==
         "s1145307136:273:1:0;s1145307136:273:2:0;");

  std::array<std::int32_t, 2> point{{7, 9}};
  events.clear();
  EXPECT(session_hover_region(point.data()) == 0U);
  EXPECT(events == "p0:7:9;");

  point = {{8, 9}};
  events.clear();
  EXPECT(session_hover_region(point.data()) == 0xffU);
  EXPECT(events == "p0:8:9;p16:8:9;");

  put_u32(object, 0x88, 0x44440000U);
  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 3U);
  events.clear();
  update_session_status_text(object.data());
  EXPECT(events == "w:4:3;m1145307136:1388:12:0:status;");

  put_u32(object, 0x104, 0x7fU);
  point = {{7, 9}};
  events.clear();
  EXPECT(enter_session_hover(object.data(), point.data()) == 0U);
  EXPECT(object[0x104] == 0U);
  EXPECT(events.starts_with("p0:7:9;c1432778632;n"))
      ;
  EXPECT(events.ends_with(";r" +
                          std::to_string(reinterpret_cast<std::uintptr_t>(
                              object.data())) +
                          ';'));

  point = {{50, 50}};
  events.clear();
  EXPECT(enter_session_hover(object.data(), point.data()) == 0xffU);
  EXPECT(events == "p0:50:50;p16:50:50;");

  captured_window = reinterpret_cast<void*>(0x11223344U);
  put_u32(object, 0x104, 0xffU);
  point = {{7, 9}};
  events.clear();
  EXPECT(track_session_hover(object.data(), point.data()) == 0xffU);
  EXPECT(events == "q;");

  put_u32(object, 0x104, 0U);
  events.clear();
  EXPECT(track_session_hover(object.data(), point.data()) == 0xffU);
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
  finalize_session_selection(object.data());
  EXPECT(events == "a3021;w1719109785;");

  object[0x08] = 0xffU;
  events.clear();
  finalize_session_selection(object.data());
  EXPECT(events.empty());

  put_u32(object, 0x04, 2U);
  put_u32(object, 0x108, 4U);
  put_u32(object, 0x10c, 3U);
  object[0x0a] = 0U;
  object[0x0b] = 1U;
  const std::array<std::int32_t, 8> panel_rectangles{{
      300, 244, 388, 260, 300, 266, 388, 282}};
  std::memcpy(rectangles.data(), panel_rectangles.data(),
              sizeof(panel_rectangles));
  events.clear();
  initialize_session_dialog_graphics(object.data());
  EXPECT(events[0] == 't' && events[1] == '7' && events[2] == ';');
  EXPECT(contains_chars(events, {'K', '8', ':', '8', ':', '5', '6',
                                 ':', '6', '4', ';'}));
  EXPECT(contains_chars(events, {'K', '6', '4', ':', '8', ':', '5', '6',
                                 ':', '6', '4', ';'}));
  EXPECT(contains_chars(events, {'K', '3', '0', '2', ':', '2', '4', '8',
                                 ':', '8', '8', ':', '1', '6', ';'}));
  EXPECT(contains_chars(events, {'d', '3', '0', '2', ':', '2', '4', '8',
                                 ':', '8', '8', ':', '1', '6', ':', 'L'}));
  EXPECT(contains_chars(events, {'K', '3', '0', '2', ':', '2', '7', '0',
                                 ':', '8', '8', ':', '1', '6', ';'}));
  EXPECT(contains_chars(events, {'K', '3', '0', '0', ':', '2', '4', '4',
                                 ':', '9', '0', ':', '4', '2', ';'}));
  EXPECT(contains_chars(events, {'t', '8', ';', 'K', '1', ':', '1', ':'}));
  EXPECT(contains_chars(events, {'K', '3', '0', '1', ':', '6', '5', ':'}));
  EXPECT(std::count(events.begin(), events.end(), 'd') == 2);
  EXPECT(std::count(events.begin(), events.end(), 'K') == 20);
  EXPECT(std::count(events.begin(), events.end(), 'B') == 2);
  EXPECT(contains_chars(events, {'B', '8', '8', ':', '1', '6', ':', '0',
                                 ':', '1', '1', '2', ':', '2', '4', '0',
                                 ':', '6', '1', ':', '0', ';'}));
  EXPECT(events.ends_with(std::string{'t', '0', ';'}));

  events.clear();
  render_session_items(object.data());
  EXPECT(events == "b;i0;i1;t7;z;t0;w:4:3;m1145307136:1388:12:0:status;");

  put_u32(object, 0x108, 2U);
  events.clear();
  refresh_session_units(object.data());
  EXPECT(events == "b;u0;u1;z;w:2:3;m1145307136:1388:12:0:status;");

  put_u32(object, 0x6c, 0x20000000U);
  put_u32(object, 0x70, 1U);
  put_u32(object, 0x44, 0x30000000U);
  put_u32(object, 0x48, 1U);
  object[0x2a] = 2U;
  events.clear();
  draw_session_unit(object.data(), 1U);
  EXPECT(events ==
         "t8;b;h0:31:0;d51:1:48:48:536873216;z;t0;");

  events.clear();
  draw_session_unit_with_overlay(object.data(), 2U);
  EXPECT(events ==
         "t8;b;h0:31:0;d101:1:48:48:536875520;h4:31:0;"
         "d101:1:48:48:805310976;h0:31:0;z;t0;");

  std::array<std::uint8_t, 0x120> render_object{};
  render_object.fill(0xa5U);
  std::array<std::uint8_t, 0x60> session_record{};
  std::memcpy(session_record.data() + 0x08, "Lu Bu 123", 10);
  session_record[0x2c] = 7U;
  std::array<void*, 8> session_records{};
  session_records.fill(session_record.data());
  put_pointer(render_object, 0x00, session_records.data());
  put_u32(render_object, 0x04, 1U);
  render_object[0x0a] = 0U;
  put_u32(render_object, 0x58, 0x20000000U);
  put_u32(render_object, 0x5c, 4U);
  put_u32(render_object, 0x44, 0x30000000U);
  put_u32(render_object, 0x48, 4U);
  put_u32(render_object, 0x110, 4U);
  put_u32(render_object, 0x8c, 0U);

  events.clear();
  render_session_item(render_object.data(), 0xffU);
  EXPECT(events.empty());

  events.clear();
  render_session_item(render_object.data(), 0U);
  EXPECT(events ==
         "t7;b;h0:31:0;d8:8:56:64:536870912;h4:31:0;"
         "d8:8:48:48:805306368;X1:40;S4;E1;I58;C18;L0;"
         "NLv. %2d:7;X1:56;S4;L0;E0;C18;QLu Bu ;C18;I31;E0;"
         "z;h0:31:0;t0;");

  session_record.fill(0U);
  std::memcpy(session_record.data() + 0x08, "Lu Bu 123", 10);
  session_record[0x2c] = 7U;
  render_object[0x0a] = 7U;
  put_u32(render_object, 7U * 4U + 0x8cU, 2U);
  events.clear();
  render_session_item(render_object.data(), 7U);
  EXPECT(events.starts_with(
      "t7;b;h0:31:0;d8:8:56:64:536870912;h4:31:0;"
      "K8:8:48:48;P48:48:805322496:11:0:6:1:1;h0:0:0;"
      "d8:8:48:48:L;"
      "X1:40;S4;E1;I31;"));

  session_record.fill(0U);
  std::memcpy(session_record.data() + 0x08, "Lu Bu 123", 10);
  session_record[0x2c] = 7U;
  put_u32(render_object, 0x110, 10U);
  events.clear();
  render_session_item(render_object.data(), 7U);
  EXPECT(events.find("X1:40;S4;E1;I40;") != std::string::npos);

  reset_session_dialog_ui_dependencies();
  return 0;
}
