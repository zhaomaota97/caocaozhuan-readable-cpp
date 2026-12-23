#include <caocao/native/session_detail_background.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

namespace native = caocao::native;
namespace {

struct Call {
  std::uintptr_t render_block;
  std::uintptr_t device_context;
  native::SessionDetailRectangle rectangle;
  std::string text;
  std::uint32_t mode;
};

std::array<const char*, 8> texts = {{
    "text0", "text1", "text2", "text3",
    "text4", "text5", "text6", "text7"}};
std::vector<Call> calls;
std::int32_t identifier = 0;

std::int32_t __stdcall get_client_rectangle(
    void*, native::SessionDetailRectangle* rectangle) noexcept {
  *rectangle = {1, 2, 31, 42};
  return 1;
}

std::int32_t __stdcall get_control_identifier(void*) noexcept {
  return identifier;
}

void __fastcall render(
    void* render_block, void*, void* device_context,
    native::SessionDetailRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  calls.push_back({reinterpret_cast<std::uintptr_t>(render_block),
                   reinterpret_cast<std::uintptr_t>(device_context),
                   *rectangle, text, mode});
}

void check(bool value) {
  if (!value) std::abort();
}

void run(std::uint32_t control, std::size_t offset, std::uint32_t mode,
         std::size_t text_index) {
  calls.clear();
  identifier = static_cast<std::int32_t>(control);
  std::array<std::uint8_t, 0x214> object{};
  native::paint_session_detail_background(
      object.data(), nullptr, reinterpret_cast<void*>(0x1234U),
      reinterpret_cast<void*>(0x5678U));
  check(calls.size() == 1);
  check(calls[0].render_block ==
        reinterpret_cast<std::uintptr_t>(object.data()) + offset);
  check(calls[0].device_context == 0x1234U);
  check(calls[0].rectangle.left == 1 && calls[0].rectangle.top == 2);
  check(calls[0].rectangle.right == 31 && calls[0].rectangle.bottom == 42);
  check(calls[0].text == texts[text_index]);
  check(calls[0].mode == mode);
}

}  // namespace

int main() {
  native::session_detail_background_dependencies() = {
      &get_client_rectangle, &get_control_identifier, &render, texts.data()};

  run(0x560, 0x114, 1, 0);
  run(0x564, 0x134, 3, 1);
  run(0x565, 0x154, 5, 2);
  run(0x566, 0x174, 6, 3);
  run(0x567, 0x194, 6, 4);
  run(0x568, 0x1b4, 6, 5);
  run(0x569, 0x1d4, 6, 6);
  run(0x56a, 0x1f4, 6, 7);

  calls.clear();
  identifier = 0x561;
  std::array<std::uint8_t, 0x214> object{};
  native::paint_session_detail_background(object.data(), nullptr, nullptr, nullptr);
  check(calls.empty());

  native::reset_session_detail_background_dependencies();
  return 0;
}
