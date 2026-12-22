#include <caocao/native/session_dialog_paint.hpp>

#include <array>
#include <cstdint>

namespace native = caocao::native;

namespace {

struct Context {
  std::uintptr_t render_block{0};
  const char* text{nullptr};
  std::uint32_t mode{0};
  std::int32_t rectangle_calls{0};
  std::int32_t render_calls{0};
};

Context& context() {
  static Context value;
  return value;
}

std::int32_t __stdcall client_rect(
    void*, native::StyledTextRectangle* rectangle) noexcept {
  ++context().rectangle_calls;
  rectangle->left = 11;
  rectangle->top = 13;
  rectangle->right = 107;
  rectangle->bottom = 59;
  return 1;
}

std::int32_t __stdcall control_id(void* control) noexcept {
  return static_cast<std::int32_t>(
      reinterpret_cast<std::uintptr_t>(control) - 0x1000U);
}

void __fastcall render(
    void* block, void*, void*, native::StyledTextRectangle* rectangle,
    const char* text, std::uint32_t mode) noexcept {
  ++context().render_calls;
  context().render_block =
      reinterpret_cast<std::uintptr_t>(block);
  context().text = text;
  context().mode = mode;
  if (rectangle == nullptr) return;
  if (rectangle->left != 11 || rectangle->top != 13 ||
      rectangle->right != 107 || rectangle->bottom != 59) {
    context().render_calls = -1;
  }
}

void reset() noexcept {
  context() = {};
  native::session_dialog_paint_dependencies() = {
      &client_rect, &control_id, &render};
}

int run_case(std::int32_t id, std::size_t offset,
             std::uintptr_t text_address, std::uint32_t mode) noexcept {
  reset();
  std::array<std::uint8_t, 0x300> session{};
  auto* const control = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x1000U + id));
  native::paint_session_dialog_control(
      session.data(), nullptr, nullptr, control);
  if (context().rectangle_calls != 1) return 1;
  if (context().render_calls != 1) return 2;
  if (context().render_block !=
      reinterpret_cast<std::uintptr_t>(session.data()) + offset) return 3;
  if (context().mode != mode) return 4;
  if (reinterpret_cast<std::uintptr_t>(context().text) != text_address) return 5;
  return 0;
}

}  // namespace

int main() {
  constexpr std::array<std::int32_t, 8> ids = {
      0x560, 0x564, 0x565, 0x566, 0x567, 0x568, 0x569, 0x56A};
  constexpr std::array<std::size_t, 8> offsets = {
      0x114, 0x134, 0x154, 0x174, 0x194, 0x1B4, 0x1D4, 0x1F4};
  constexpr std::array<std::uintptr_t, 8> text_addresses = {
      0x004B5F5CU, 0x004B5F60U, 0x004B5F64U, 0x004B5F68U,
      0x004B5F6CU, 0x004B5F70U, 0x004B5F74U, 0x004B5F78U};
  constexpr std::array<std::uint32_t, 8> modes = {
      1, 3, 5, 6, 6, 6, 6, 6};
  for (std::size_t index = 0; index < ids.size(); ++index) {
    const auto result = run_case(
        ids[index], offsets[index], text_addresses[index], modes[index]);
    if (result != 0) return 10 + static_cast<int>(index) * 10 + result;
  }
  reset();
  std::array<std::uint8_t, 0x300> session{};
  native::paint_session_dialog_control(
      session.data(), nullptr, nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x1563U)));
  if (context().rectangle_calls != 1) return 101;
  if (context().render_calls != 0) return 102;
  native::reset_session_dialog_paint_dependencies();
  return 0;
}
