#include <caocao/native/cursor_field_refresh.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/window_scrollbar.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;

void __fastcall default_poll(void* tracker, void* unused_edx) noexcept {
  poll_scrollbar_cursor_425bc2(tracker, unused_edx);
}

std::uint32_t __fastcall default_x(
    const void* tracker, void*) noexcept {
  return field_u32_425c26(tracker);
}

std::uint32_t __fastcall default_y(
    const void* tracker, void*) noexcept {
  return field_u32_425c37(tracker);
}

constexpr CursorFieldRefreshDependencies kDefaultDependencies = {
    &default_poll,
    &default_x,
    &default_y,
};

CursorFieldRefreshDependencies dependencies = kDefaultDependencies;

}  // namespace

CursorFieldRefreshDependencies&
cursor_field_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_cursor_field_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_cursor_fields_453ea8(
    void* object, void* unused_edx) noexcept {
  auto& hooks = cursor_field_refresh_dependencies();
  auto* const tracker = reinterpret_cast<void*>(kCursorTracker);
  hooks.poll(tracker, unused_edx);
  const auto x = hooks.x(tracker, nullptr);
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x1B70,
              &x, sizeof(x));
  const auto y = hooks.y(tracker, nullptr);
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x1B74,
              &y, sizeof(y));
}

}  // namespace caocao::native
