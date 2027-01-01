#include <caocao/native/action_row_paint.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstddef>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace native = caocao::native;
namespace {

struct Event {
  char kind;
  std::intptr_t first;
  std::intptr_t second;
  std::intptr_t third;
};

struct Object {
  std::uint8_t prefix[0x0c]{};
  void* dialog_window{};
  void* control_window{};
  std::uint8_t column_count{};
  std::uint8_t padding[0x13]{};
  std::uint32_t first_color{};
  std::uint32_t second_color{};
};

std::vector<Event> events;
native::ActionRowPaintState state;
int top_window_marker = 0;
int parent_marker = 0;

void add(char kind, std::intptr_t first = 0,
         std::intptr_t second = 0, std::intptr_t third = 0) {
  events.push_back({kind, first, second, third});
}

void __fastcall initialize(void* resource, void*, std::uint32_t width,
                           std::uint32_t height) noexcept {
  add('i', reinterpret_cast<std::intptr_t>(resource), width, height);
}
std::int32_t __cdecl register_cleanup(std::uint32_t callback) noexcept {
  add('c', callback);
  return 0;
}
std::intptr_t __fastcall rectangle(void* object, void*, void* output) noexcept {
  auto* const values = static_cast<std::int32_t*>(output);
  values[0] = 10;
  values[1] = 20;
  values[2] = 90;
  values[3] = 80;
  add('r', reinterpret_cast<std::intptr_t>(object));
  return 1;
}
std::intptr_t __fastcall count(void* object, void*) noexcept {
  add('n', reinterpret_cast<std::intptr_t>(object));
  return 2;
}
std::uint32_t __cdecl tiled(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* value, const std::int32_t* point,
    std::int32_t mode) noexcept {
  add('t', reinterpret_cast<std::intptr_t>(resource),
      reinterpret_cast<std::intptr_t>(device_context), color);
  add('T', value[0], value[1], value[3]);
  add('P', point[0], point[1], mode);
  return 0;
}
std::int32_t __stdcall window_long(void* window, int index) noexcept {
  add('l', reinterpret_cast<std::intptr_t>(window), index);
  return window == reinterpret_cast<void*>(0x1000U) ? 0x40000000 : 0;
}
void* __stdcall parent(void* window) noexcept {
  add('p', reinterpret_cast<std::intptr_t>(window));
  return &parent_marker;
}
std::int32_t __stdcall client_to_screen(void* window,
                                        std::int32_t* point) noexcept {
  add('s', reinterpret_cast<std::intptr_t>(window), point[0], point[1]);
  point[0] = 100;
  point[1] = 200;
  return 1;
}
std::int32_t __stdcall screen_to_client(void* window,
                                        std::int32_t* point) noexcept {
  add('S', reinterpret_cast<std::intptr_t>(window), point[0], point[1]);
  point[0] = 7;
  point[1] = 9;
  return 1;
}
void* __stdcall brush(std::uint32_t color) noexcept {
  add('b', color);
  return reinterpret_cast<void*>(0x3000U);
}
std::int32_t __stdcall fill(void* dc, const std::int32_t* rectangle,
                            void* object) noexcept {
  add('f', reinterpret_cast<std::intptr_t>(dc), rectangle[1],
      rectangle[3]);
  add('F', reinterpret_cast<std::intptr_t>(object));
  return 1;
}
std::int32_t __stdcall destroy_object(void* object) noexcept {
  add('d', reinterpret_cast<std::intptr_t>(object));
  return 1;
}
void* __stdcall pen(std::int32_t style, std::int32_t width,
                    std::uint32_t color) noexcept {
  add('e', style, width, color);
  return color == 0xffffffU
      ? reinterpret_cast<void*>(0x4000U)
      : reinterpret_cast<void*>(0x5000U);
}
void* __stdcall select(void* dc, void* object) noexcept {
  add('o', reinterpret_cast<std::intptr_t>(dc),
      reinterpret_cast<std::intptr_t>(object));
  return object == reinterpret_cast<void*>(0x5000U) &&
          events.size() > 0U && events.back().first ==
              reinterpret_cast<std::intptr_t>(dc)
      ? reinterpret_cast<void*>(0x9000U)
      : reinterpret_cast<void*>(0x8000U);
}
std::int32_t __stdcall move(void* dc, std::int32_t x,
                            std::int32_t y, std::int32_t*) noexcept {
  add('m', reinterpret_cast<std::intptr_t>(dc), x, y);
  return 1;
}
std::int32_t __stdcall line(void* dc, std::int32_t x,
                            std::int32_t y) noexcept {
  add('v', reinterpret_cast<std::intptr_t>(dc), x, y);
  return 1;
}
std::intptr_t __stdcall send(void* window, std::uint32_t message,
                             std::uintptr_t wparam,
                             std::intptr_t lparam) noexcept {
  add('q', reinterpret_cast<std::intptr_t>(window), message, wparam);
  if (lparam != 0) std::abort();
  return 25;
}

void check(bool condition, int line) {
  if (condition) return;
  std::fprintf(stderr, "failure at line %d\n", line);
  std::_Exit(2);
}

#define CHECK(expression) check((expression), __LINE__)

void reset(Object& object) {
  events.clear();
  state = {};
  object.column_count = 2;
  object.first_color = 0x00112233U;
  object.second_color = 0x00445566U;
  object.dialog_window = reinterpret_cast<void*>(0x1000U);
  object.control_window = reinterpret_cast<void*>(0x2000U);
  native::action_row_paint_dependencies() = {
      &state, &initialize, &register_cleanup, &rectangle, &count, &tiled,
      &window_long, &parent, &client_to_screen, &screen_to_client, &brush,
      &fill, &destroy_object, &pen, &select, &move, &line, &send};
}

void test_first_color() {
  Object object{};
  reset(object);
  native::paint_action_row_background(
      &object, reinterpret_cast<void*>(0x7000U), 3, object.first_color);
  CHECK(events.size() == 39U);
  CHECK(events[0].kind == 'i' && events[0].first ==
      reinterpret_cast<std::intptr_t>(state.resources.data()));
  CHECK(events[3].kind == 'i');
  CHECK(events[4].kind == 'c');
  CHECK(events[5].kind == 'l' && events[5].second == -16);
  CHECK(events[6].kind == 'p');
  CHECK(events[7].kind == 'l' && events[7].first ==
      reinterpret_cast<std::intptr_t>(&parent_marker));
  CHECK(events[8].kind == 's' && events[8].second == 0 &&
        events[8].third == 0);
  CHECK(events[9].kind == 'S' && events[9].second == 100 &&
        events[9].third == 200);
  CHECK(events[10].kind == 'r');
  CHECK(events[11].kind == 'n');
  CHECK(events[12].kind == 't' && events[12].first ==
      reinterpret_cast<std::intptr_t>(state.resources.data()));
  CHECK(events[13].kind == 'T' && events[13].first == 10 &&
        events[13].second == 80 && events[13].third == 140);
  CHECK(events[14].kind == 'P' && events[14].first == 7 &&
        events[14].second == 129 && events[14].third == 0);
  CHECK(events[15].kind == 'b' && events[15].first == 0x00112233);
  CHECK(events[16].kind == 'f' && events[16].second == 80 &&
        events[16].third == 140);
  CHECK(events[18].kind == 'd' && events[18].first == 0x3000);
  CHECK(events[19].kind == 'e' && events[19].third == 0xffffff);
  CHECK(events[20].kind == 'e' && events[20].third == 0xc0c0c0);
  CHECK(events[21].kind == 'o' && events[21].second == 0x5000);
  CHECK(events[22].kind == 'o' && events[22].second == 0x4000);
  CHECK(events[23].kind == 'm' && events[23].second == 10 &&
        events[23].third == 80);
  CHECK(events[24].kind == 'v' && events[24].second == 10 &&
        events[24].third == 140);
  CHECK(events[25].kind == 'q' && events[25].second == 0x101d &&
        events[25].third == 0);
  CHECK(events[26].kind == 'o' && events[26].second == 0x5000);
  CHECK(events[27].kind == 'm' && events[27].second == 34 &&
        events[27].third == 80);
  CHECK(events[28].kind == 'v' && events[28].second == 34 &&
        events[28].third == 140);
  CHECK(events[29].kind == 'o' && events[29].second == 0x4000);
  CHECK(events[30].kind == 'm' && events[30].second == 35);
  CHECK(events[31].kind == 'v' && events[31].second == 35);
  CHECK(events[32].kind == 'q' && events[32].second == 0x101d &&
        events[32].third == 1);
  CHECK(events[33].kind == 'o' && events[33].second == 0x5000);
  CHECK(events[34].kind == 'm' && events[34].second == 59);
  CHECK(events[35].kind == 'v' && events[35].second == 59);
  CHECK(events[36].kind == 'o' && events[36].second == 0x9000);
  CHECK(events[37].kind == 'd' && events[37].first == 0x4000);
  CHECK(events[38].kind == 'd' && events[38].first == 0x5000);
}

void test_resource_selection_and_one_time_initialization() {
  Object object{};
  reset(object);
  native::paint_action_row_background(
      &object, reinterpret_cast<void*>(0x7000U), 2, object.second_color);
  CHECK(state.initialized == 1U);
  CHECK(events[12].first == reinterpret_cast<std::intptr_t>(
      state.resources.data() + 0x10cU));
  const auto first_size = events.size();
  native::paint_action_row_background(
      &object, reinterpret_cast<void*>(0x7000U), 2, 0x010000aaU);
  CHECK(events.size() > first_size);
  CHECK(events[first_size].kind == 'l');
  CHECK(events[first_size + 7].kind == 't');
  CHECK(events[first_size + 7].first == reinterpret_cast<std::intptr_t>(
      state.resources.data() + 0x218U));

  const auto prior_size = events.size();
  native::paint_action_row_background(
      &object, reinterpret_cast<void*>(0x7000U), 2, 0x77777777U);
  CHECK(events[prior_size + 7].first == reinterpret_cast<std::intptr_t>(
      state.resources.data() + 0x324U));
  CHECK(events[prior_size + 15].kind == 'e');
  CHECK(events[prior_size + 15].third == 0xc0c0c0);

  const auto special_size = events.size();
  native::paint_action_row_background(
      &object, reinterpret_cast<void*>(0x7000U), 2, 0x01000015U);
  CHECK(events[special_size + 15].kind == 'e');
  CHECK(events[special_size + 15].third == 0xa4a0a0);
}

void test_laid_out_row_skips_tile_and_fill() {
  Object object{};
  reset(object);
  native::paint_action_row_background(
      &object, reinterpret_cast<void*>(0x7000U), 1, object.first_color);
  CHECK(events.size() == 32U);
  CHECK(events[10].kind == 'r');
  CHECK(events[11].kind == 'n');
  CHECK(events[12].kind == 'e');
  CHECK(events[12].third == 0xffffffU);
  for (const auto& event : events) {
    CHECK(event.kind != 't');
    CHECK(event.kind != 'b');
    CHECK(event.kind != 'f');
  }
}

}  // namespace

int main() {
  native::set_native_image_mapped(true);
  const bool mapped_storage_matches =
      &native::action_row_paint_initialized_storage() ==
          reinterpret_cast<std::uint32_t*>(0x004B6050U) &&
      native::action_row_paint_resources_storage() ==
          reinterpret_cast<std::uint8_t*>(0x004B6168U);
  native::set_native_image_mapped(false);
  if (!mapped_storage_matches) return 1;
  test_first_color();
  test_laid_out_row_skips_tile_and_fill();
  test_resource_selection_and_one_time_initialization();
  native::reset_action_row_paint_dependencies();
  return 0;
}
