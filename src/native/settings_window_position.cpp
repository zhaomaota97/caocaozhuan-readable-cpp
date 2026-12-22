#include <caocao/native/settings_window_position.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x00U;
constexpr std::size_t kDesiredXOffset = 0x08U;
constexpr std::size_t kDesiredYOffset = 0x0CU;
constexpr std::uint32_t kHorizontalInset = 0x40U;
constexpr std::uint32_t kRightMargin = 0x10U;
constexpr std::uint32_t kVerticalInset = 0x30U;
constexpr std::uint32_t kPositionFlags = 0x0DU;
constexpr std::size_t kEmbeddedOffset = 0x24U;
constexpr std::size_t kFirstChoiceOffset = 0x34U;
constexpr std::size_t kFourthChoiceOffset = 0x40U;
constexpr std::array<std::int32_t, 4> kModeControlIdentifiers = {
    0x507, 0x508, 0x509, 0x50B};

std::uint32_t __fastcall default_read_viewport_width(
    void*, void*) noexcept {
  return field_u32_default_width(window_layout_object());
}

std::uint32_t __fastcall default_read_viewport_height(
    void*, void*) noexcept {
  return field_u32_default_height(window_layout_object());
}

std::int32_t __stdcall default_get_window_rectangle(
    void* window, SettingsWindowRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

void* __stdcall default_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

std::int32_t __stdcall default_client_to_screen(
    void* window, SettingsWindowPoint* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall default_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after), x, y,
      width, height, flags);
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return static_cast<void*>(
      ::GetDlgItem(static_cast<HWND>(dialog), identifier));
}

std::int32_t __stdcall default_enable_window(
    void* window, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

constexpr SettingsWindowPositionDependencies kDefaultDependencies = {
    &default_read_viewport_width,
    &default_read_viewport_height,
    &default_get_window_rectangle,
    &default_get_parent,
    &default_client_to_screen,
    &default_set_window_position,
};

SettingsWindowPositionDependencies dependencies = kDefaultDependencies;

constexpr SettingsModeSelectionDependencies kDefaultModeDependencies = {
    &default_get_dialog_item,
    &default_enable_window,
};

SettingsModeSelectionDependencies mode_dependencies =
    kDefaultModeDependencies;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(
    std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::int32_t divide_by_two(std::int32_t value) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::int64_t>(value) / 2);
}

}  // namespace

SettingsWindowPositionDependencies&
settings_window_position_dependencies() noexcept {
  return dependencies;
}

void reset_settings_window_position_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

SettingsModeSelectionDependencies&
settings_mode_selection_dependencies() noexcept {
  return mode_dependencies;
}

void reset_settings_mode_selection_dependencies() noexcept {
  mode_dependencies = kDefaultModeDependencies;
}

void __fastcall position_settings_window(void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  const auto window = reinterpret_cast<void*>(
      load_pointer(receiver, kWindowOffset));

  SettingsWindowRectangle rectangle{};
  (void)hooks.get_window_rectangle(window, &rectangle);

  auto x = static_cast<std::int32_t>(load_u32(receiver, kDesiredXOffset));
  auto y = static_cast<std::int32_t>(load_u32(receiver, kDesiredYOffset));
  const auto half_width = divide_by_two(static_cast<std::int32_t>(
      hooks.read_viewport_width(nullptr, nullptr)));

  if (x < half_width) {
    x = wrapping_add(x, static_cast<std::int32_t>(kHorizontalInset));
  } else {
    const auto framed_width = wrapping_subtract(
        wrapping_add(rectangle.right, static_cast<std::int32_t>(kRightMargin)),
        rectangle.left);
    x = wrapping_subtract(x, framed_width);
  }

  const auto window_height = wrapping_subtract(
      rectangle.bottom, rectangle.top);
  y = wrapping_subtract(
      y, divide_by_two(wrapping_subtract(
             window_height, static_cast<std::int32_t>(kVerticalInset))));

  const auto projected_bottom = wrapping_add(y, window_height);
  const auto screen_height = static_cast<std::int32_t>(
      hooks.read_viewport_height(nullptr, nullptr));
  if (screen_height < projected_bottom) {
    y = wrapping_subtract(
        static_cast<std::int32_t>(
            hooks.read_viewport_height(nullptr, nullptr)),
        window_height);
  }
  if (y < 0) y = 0;

  const auto parent = hooks.get_parent(window);
  SettingsWindowPoint point{x, y};
  (void)hooks.client_to_screen(parent, &point);
  (void)hooks.set_window_position(
      window, nullptr, point.x, point.y, 0, 0, kPositionFlags);
}

void __fastcall bind_settings_window_controls(
    void* receiver, void*, void* dialog_handle) noexcept {
  auto* const embedded =
      static_cast<std::uint8_t*>(receiver) + kEmbeddedOffset;
  store_u32_default_store_slot_4(
      embedded, static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(dialog_handle)));
  position_settings_window(embedded, nullptr);

  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  std::uint32_t enabled = 1;
  std::memcpy(bytes + kFourthChoiceOffset, &enabled, sizeof(enabled));
  for (std::size_t index = 0; index < kModeControlIdentifiers.size(); ++index) {
    std::memcpy(&enabled, bytes + kFirstChoiceOffset + index * 4U,
                sizeof(enabled));
    auto& hooks = mode_dependencies;
    void* const dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        field_u32_add_available_actions(embedded)));
    void* const control = hooks.get_dialog_item(
        dialog, kModeControlIdentifiers[index]);
    (void)hooks.enable_window(
        control, static_cast<std::int32_t>(enabled));
  }
}

void __fastcall position_embedded_settings_dialog(
    void* receiver, void*, std::uint32_t x, std::uint32_t y) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if ((x & 0xFFU) == 0xFFU) {
    const std::uint32_t inset = kVerticalInset;
    std::memcpy(bytes + 8U, &inset, sizeof(inset));
    std::memcpy(bytes + 12U, &inset, sizeof(inset));
    return;
  }

  const auto* const camera = window_layout_object();
  const auto camera_x = field_u32_default_camera_x_slot_1(camera);
  const auto viewport_x = field_u32_default_camera_x_slot_2(camera);
  const auto tile_x = static_cast<std::uint32_t>(x & 0xFFU) * 0x30U;
  const auto destination_x = camera_x + tile_x - viewport_x;
  std::memcpy(bytes + 8U, &destination_x, sizeof(destination_x));

  const auto camera_y = field_u32_default_camera_y_slot_1(camera);
  const auto viewport_y = field_u32_default_camera_y_slot_2(camera);
  const auto tile_y = static_cast<std::uint32_t>(y & 0xFFU) * 0x30U;
  const auto destination_y = camera_y + tile_y - viewport_y;
  std::memcpy(bytes + 12U, &destination_y, sizeof(destination_y));
}

void __fastcall reset_settings_mode_controls(
    void* receiver, void*, std::uint32_t x, std::uint32_t y) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const std::uint32_t zero = 0;
  std::memcpy(bytes + 0x34U, &zero, sizeof(zero));
  std::memcpy(bytes + 0x38U, &zero, sizeof(zero));
  std::memcpy(bytes + 0x3CU, &zero, sizeof(zero));
  std::memcpy(bytes + 0x40U, &zero, sizeof(zero));

  auto* const embedded = bytes + kEmbeddedOffset;
  store_u32_default_store_slot_4(embedded, 0);
  store_u8_reset_settings_mode_controls(embedded, 0xFFU);
  position_embedded_settings_dialog(embedded, nullptr, x, y);
}

}  // namespace caocao::native
