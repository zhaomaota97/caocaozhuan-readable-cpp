#include <caocao/native/session_status_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

namespace native = caocao::native;
namespace {
struct BitmapCall {
  std::int32_t x, y, height;
  std::uint32_t width;
  std::uintptr_t bitmap;
};
struct Context {
  std::vector<std::int32_t> surfaces;
  std::vector<BitmapCall> draws, captures;
  std::vector<std::uint32_t> allocations, frees, moves, colors;
  std::vector<std::string> texts;
  std::uint32_t next = 0x1000U;
};
Context& state() { static Context value; return value; }
void select(std::int32_t v) noexcept { state().surfaces.push_back(v); }
void begin() noexcept {}
void end() noexcept {}
std::uint32_t __fastcall resolve(void* p, void*, std::uint32_t,
                                  std::uint32_t, std::uint32_t) noexcept {
  if (p == nullptr) std::abort();
  return 0x5000U;
}
void draw(std::int32_t x, std::int32_t y, std::uint32_t w,
          std::int32_t h, const std::uint8_t* p) noexcept {
  state().draws.push_back({x, y, h, w, reinterpret_cast<std::uintptr_t>(p)});
}
void capture(std::int32_t x, std::int32_t y, std::uint32_t w,
             std::int32_t h, std::uint8_t* p) noexcept {
  state().captures.push_back({x, y, h, w, reinterpret_cast<std::uintptr_t>(p)});
}
std::uint32_t swap_retry(std::uint32_t) noexcept { return 0x17U; }
std::uint32_t allocate(std::uint32_t size) noexcept {
  if (size != 0x580U) std::abort();
  const auto value = state().next;
  state().next += 0x1000U;
  state().allocations.push_back(value);
  return value;
}
void free_block(std::uint32_t value) noexcept { state().frees.push_back(value); }
void configure(std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}
void text_state(std::uint32_t) noexcept {}
void shadow(std::uint32_t) noexcept {}
void set_color(std::uint32_t value) noexcept { state().colors.push_back(value); }
void tail(std::uint32_t) noexcept {}
void move(std::uint32_t x, std::uint32_t y) noexcept {
  state().moves.push_back(x);
  state().moves.push_back(y);
}
void text(const void*, const char* value) noexcept {
  state().texts.push_back(value);
}
std::uint32_t active() noexcept { return 1U; }
constexpr std::array<native::SessionStatusRectangle, 2> rectangles = {{
    {300, 244}, {388, 260}}};
constexpr std::array<std::uint32_t, 2> indices = {1U, 2U};
constexpr std::array<const char*, 4> labels = {{
    "\xB5\xC8\xBC\xB6", "\xB9\xA5\xBB\xF7\xC1\xA6",
    "\xBE\xAB\xC9\xF1\xC1\xA6", "\xB7\xC0\xD3\xF9\xC1\xA6"}};
void reset_context() {
  state() = {};
  native::session_status_panel_dependencies() = {
      &select, &begin, &end, &resolve, &draw, &capture, &swap_retry,
      &allocate, &free_block, &configure, &text_state, &shadow,
      &set_color, &tail, &move, &text, rectangles.data(), nullptr,
      "\xB2\xBF\xB6\xD3\xCA\xF4\xD0\xD4", "\xCB\xB3",
      labels.data(), indices.data(), &active};
}
void check(bool value) { if (!value) std::abort(); }

void test_row() {
  reset_context();
  native::draw_session_status_row(nullptr, 0U, "row", 0x12U, 1U);
  check(state().allocations == std::vector<std::uint32_t>({0x1000U, 0x2000U}));
  check(state().captures.size() == 3U);
  check(state().captures[0].x == 300 && state().captures[0].y == 244);
  check(state().captures[0].width == 0x58U && state().captures[0].height == 16);
  check(state().captures[0].bitmap == 0x1000U);
  check(state().captures[1].x == 302 && state().captures[1].y == 248);
  check(state().captures[1].bitmap == 0x2000U);
  check(state().captures[2].x == 300 && state().captures[2].y == 244);
  check(state().draws.size() == 3U);
  check(state().draws[0].bitmap == 0x2000U);
  check(state().draws[1].bitmap == 0x1000U);
  check(state().draws[2].x == 302 && state().draws[2].y == 248);
  check(state().texts.size() == 1U && state().texts[0] == "row");
  check(state().moves == std::vector<std::uint32_t>({38U, 244U}));
  check(state().frees == std::vector<std::uint32_t>({0x1000U, 0x2000U}));
}

void test_panel() {
  reset_context();
  std::array<std::uint8_t, 0x108> object{};
  object[0x104] = 1U;
  native::paint_session_status_panel(object.data());
  check(state().surfaces == std::vector<std::int32_t>({7, 0}));
  check(state().draws.size() == 8U);
  check(state().draws[0].x == 300 && state().draws[0].y == 244);
  check(state().draws[0].width == 90U && state().draws[0].height == 42);
  check(state().draws[0].bitmap == 0x5000U);
  check(state().texts.size() == 3U);
  check(state().texts[0] == "\xB2\xBF\xB6\xD3\xCA\xF4\xD0\xD4\xCB\xB3");
  check(state().texts[1] == state().texts[0]);
  check(state().texts[2] == "< \xB5\xC8\xBC\xB6 >\xCB\xB3");
  check(state().colors ==
        std::vector<std::uint32_t>({0x1fU, 0x12U, 0x12U, 0x12U, 0x18U, 0x12U}));
}
}

int main() {
  test_row();
  test_panel();
  native::reset_session_status_panel_dependencies();
  return 0;
}
