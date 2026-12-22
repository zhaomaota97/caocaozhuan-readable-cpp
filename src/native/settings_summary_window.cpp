#include <caocao/native/settings_summary_window.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_summary_panel.hpp>
#include <caocao/native/dialog_session.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/styled_text_renderer.hpp>
#include <caocao/native/window_paint_forwarders.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSelectedRecordIndex4b7504 = 0x004B7504U;
constexpr std::uintptr_t kRecordIndexTable4b6cf0 = 0x004B6CF0U;
constexpr std::uintptr_t kRecords4a1b68 = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

void __fastcall default_refresh_summary(
    void* record, void* unused_edx, void* window) noexcept {
  refresh_action_summary_panel(record, unused_edx, window);
}

void __cdecl default_draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_border_default(
      device_context, window, mode, rectangle);
}

void __cdecl default_draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default(
      device_context, window, mode, rectangle);
}

void __cdecl default_render_button(
    void* device_context, void* window, const void* record) noexcept {
  render_settings_summary_button(device_context, window, record);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* identifier, void* unused_edx) noexcept {
  return find_unit_index_by_action_identity(identifier, unused_edx);
}

std::uint32_t __fastcall default_action_value0(
    const void* object, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_1(object, unused_edx);
}
std::uint32_t __fastcall default_action_value1(
    const void* object, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_3(object, unused_edx);
}
std::uint32_t __fastcall default_action_value2(
    const void* object, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_2(object, unused_edx);
}
std::uint32_t __fastcall default_action_value3(
    const void* object, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_4(object, unused_edx);
}
std::uint32_t __fastcall default_action_value4(
    const void* object, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_5(object, unused_edx);
}

std::uint8_t __fastcall default_unit_field0(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_field_18(object);
}
std::uint8_t __fastcall default_unit_field1(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1a(object);
}
std::uint8_t __fastcall default_unit_field2(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_field_19(object);
}
std::uint8_t __fastcall default_unit_field3(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1b(object);
}
std::uint8_t __fastcall default_unit_field4(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1c(object);
}

std::uint32_t __fastcall default_unit_value0(
    const void* object, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_slot_1(object, unused_edx);
}
std::uint32_t __fastcall default_unit_value1(
    const void* object, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_2(object, unused_edx);
}
std::uint32_t __fastcall default_unit_value2(
    const void* object, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_slot_2(object, unused_edx);
}
std::uint32_t __fastcall default_unit_value3(
    const void* object, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_3(object, unused_edx);
}
std::uint32_t __fastcall default_unit_value4(
    const void* object, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_4(object, unused_edx);
}

std::int32_t __stdcall default_get_control_id(void* window) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(window));
}

std::int32_t __stdcall default_get_client_rectangle(
    void* window, std::int32_t* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

void* __fastcall default_initialize_block(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept {
  return initialize_render_block_default_initialize_block(
      block, unused_edx, first, second, third, count);
}

std::uint32_t __cdecl default_configure_block(
    void* block, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return initialize_three_default_configure_block(block, first, second, third);
}

void __fastcall default_render_text(
    void* block, void* unused_edx, void* device_context,
    std::int32_t* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  render_styled_text(
      block, unused_edx, device_context,
      reinterpret_cast<StyledTextRectangle*>(rectangle), text, mode);
}

SettingsSummaryWindowState current_state = {
    reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
    reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
    reinterpret_cast<std::uint8_t*>(kRecords4a1b68),
};

SettingsSummaryWindowDependencies current_window_dependencies = {
    &default_refresh_summary,
    &default_draw_border,
    &default_draw_styled_border,
    &default_render_button,
};

SettingsSummaryButtonDependencies current_button_dependencies = {
    &default_find_unit,
    {
        &default_action_value0,
        &default_action_value1,
        &default_action_value2,
        &default_action_value3,
        &default_action_value4,
    },
    {
        &default_unit_field0,
        &default_unit_field1,
        &default_unit_field2,
        &default_unit_field3,
        &default_unit_field4,
    },
    {
        &default_unit_value0,
        &default_unit_value1,
        &default_unit_value2,
        &default_unit_value3,
        &default_unit_value4,
    },
    &default_get_control_id,
    &default_initialize_block,
    &default_get_client_rectangle,
    &default_configure_block,
    &default_render_text,
};

const void* selected_record(const SettingsSummaryWindowState& state) noexcept {
  const auto selected = *state.selected_record_index;
  const auto index = state.record_index_table[selected];
  return state.records + index * kActionRecordStride;
}

}  // namespace

SettingsSummaryWindowState& settings_summary_window_state() noexcept {
  return current_state;
}

SettingsSummaryWindowDependencies&
settings_summary_window_dependencies() noexcept {
  return current_window_dependencies;
}

SettingsSummaryButtonDependencies&
settings_summary_button_dependencies() noexcept {
  return current_button_dependencies;
}

void reset_settings_summary_window_state() noexcept {
  current_state = {
      reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
      reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
      reinterpret_cast<std::uint8_t*>(kRecords4a1b68),
  };
}

void reset_settings_summary_window_dependencies() noexcept {
  current_window_dependencies = {
      &default_refresh_summary,
      &default_draw_border,
      &default_draw_styled_border,
      &default_render_button,
  };
}

void reset_settings_summary_button_dependencies() noexcept {
  current_button_dependencies = {
      &default_find_unit,
      {
          &default_action_value0,
          &default_action_value1,
          &default_action_value2,
          &default_action_value3,
          &default_action_value4,
      },
      {
          &default_unit_field0,
          &default_unit_field1,
          &default_unit_field2,
          &default_unit_field3,
          &default_unit_field4,
      },
      {
          &default_unit_value0,
          &default_unit_value1,
          &default_unit_value2,
          &default_unit_value3,
          &default_unit_value4,
      },
      &default_get_control_id,
      &default_initialize_block,
      &default_get_client_rectangle,
      &default_configure_block,
      &default_render_text,
  };
}

std::uint32_t __stdcall dispatch_settings_summary_window(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_window_dependencies;
  auto& state = current_state;
  switch (message) {
    case 0x110U:
      hooks.refresh_summary(
          const_cast<void*>(selected_record(state)), nullptr, window);
      break;
    case 0x136U:
      hooks.draw_default_border(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), 1, nullptr);
      break;
    case 0x138U:
      hooks.draw_styled_border(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), 1, nullptr);
      hooks.render_button(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), selected_record(state));
      break;
    default:
      break;
  }
  return 0;
}

void __cdecl render_settings_summary_button(
    void* device_context, void* window, const void* record) noexcept {
  auto& hooks = current_button_dependencies;
  constexpr std::array<std::uint32_t, 5> kControlIds = {
      0x566U, 0x567U, 0x568U, 0x569U, 0x56AU,
  };

  const auto unit_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(record), nullptr);
  std::array<std::uint32_t, 5> action_values = {
      hooks.action_values[0](record, nullptr),
      hooks.action_values[1](record, nullptr),
      hooks.action_values[2](record, nullptr),
      hooks.action_values[3](record, nullptr),
      hooks.action_values[4](record, nullptr),
  };
  std::array<std::uint8_t, 5> statuses = {3U, 3U, 3U, 3U, 3U};
  std::array<std::uint32_t, 5> unit_values{};

  if (unit_index != 0xFFU) {
    const auto* const unit_record =
        differential_unit_record(unit_index & 0xFFU);
    for (std::size_t index = 0; index < statuses.size(); ++index) {
      statuses[index] = hooks.unit_fields[index](unit_record, nullptr);
    }
    for (std::size_t index = 0; index < unit_values.size(); ++index) {
      unit_values[index] = hooks.unit_values[index](unit_record, nullptr);
    }
  }

  const auto control_id = hooks.get_control_id(window);
  std::size_t selected = 0;
  while (selected < kControlIds.size() &&
         static_cast<std::int32_t>(kControlIds[selected]) != control_id) {
    ++selected;
  }
  if (selected == kControlIds.size()) return;

  std::uint32_t render_mode = 0;
  if (statuses[selected] >= 4U) {
    render_mode = 8U;
  } else if (statuses[selected] > 2U) {
    render_mode = 6U;
    unit_values[selected] = 0U;
  } else {
    const auto temporary = unit_values[selected];
    unit_values[selected] = action_values[selected];
    action_values[selected] = temporary;
    render_mode = 7U;
  }

  std::array<std::uint32_t, 0x26U / sizeof(std::uint32_t)> block{};
  (void)hooks.initialize_block(
      block.data(), nullptr, 0U, 0U, 0U, 0x26U);
  std::array<std::int32_t, 4> rectangle{};
  (void)hooks.get_client_rectangle(window, rectangle.data());
  (void)hooks.configure_block(
      block.data(), action_values[selected], unit_values[selected], 400U);
  hooks.render_text(
      block.data(), nullptr, device_context, rectangle.data(), nullptr,
      render_mode);
}

}  // namespace caocao::native
