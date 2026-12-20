#include <caocao/native/character_glyph.hpp>

#include <cstdint>
#include <cstdlib>
#include <sstream>
#include <string>

namespace {

int checks = 0;
std::string events;

void expect(bool condition) {
  ++checks;
  if (!condition) std::exit(checks);
}

std::int32_t __stdcall set_bk_mode(void*, std::int32_t mode) noexcept {
  events += "bk:" + std::to_string(mode) + '/';
  return 2;
}

std::uint32_t __stdcall get_text_color(void*) noexcept {
  events += "gc/";
  return 0x112233U;
}

std::uint32_t __stdcall set_text_color(
    void*, std::uint32_t color) noexcept {
  std::ostringstream stream;
  stream << std::hex << color;
  events += "sc:" + stream.str() + '/';
  return 0;
}

std::int32_t __stdcall draw_text(
    void*, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags, void*) noexcept {
  expect(std::string(text) == "ABC");
  expect(count == -1);
  expect(flags == 0x25U);
  events += "draw:" + std::to_string(rectangle->left) + ':' +
            std::to_string(rectangle->top) + ':' +
            std::to_string(rectangle->right) + ':' +
            std::to_string(rectangle->bottom) + '/';
  return 1;
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto old_bk = get_set_bk_mode_entry();
  const auto old_get = get_get_text_color_entry();
  const auto old_set = get_set_text_color_entry();
  const auto old_draw = get_draw_text_ex_entry();
  set_set_bk_mode_entry(&set_bk_mode);
  set_get_text_color_entry(&get_text_color);
  set_set_text_color_entry(&set_text_color);
  set_draw_text_ex_entry(&draw_text);

  NativeTextRectangle rectangle{1, 2, 3, 4};
  draw_native_text_47130c(
      reinterpret_cast<void*>(0x1000), "ABC", -1, &rectangle, 0x25U,
      0xffffffU, 0xff0000U, nullptr);
  expect(events ==
         "bk:1/gc/sc:ff0000/draw:2:3:4:5/sc:ffffff/draw:1:2:3:4/"
         "sc:112233/");
  expect(rectangle.left == 1 && rectangle.top == 2 &&
         rectangle.right == 3 && rectangle.bottom == 4);

  events.clear();
  draw_native_text_47130c(
      reinterpret_cast<void*>(0x1000), "ABC", -1, &rectangle, 0x25U,
      0xabcdefU, 0xffffffffU, nullptr);
  expect(events == "bk:1/gc/sc:abcdef/draw:1:2:3:4/sc:112233/");

  set_set_bk_mode_entry(old_bk);
  set_get_text_color_entry(old_get);
  set_set_text_color_entry(old_set);
  set_draw_text_ex_entry(old_draw);
  return 0;
}
