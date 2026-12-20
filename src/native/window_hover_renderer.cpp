#include <caocao/native/window_hover_renderer.hpp>

#include <caocao/native/dialog_session.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/styled_text_renderer.hpp>
#include <caocao/native/window_paint_forwarders.hpp>
#include <caocao/native/window_static_control.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>

namespace caocao::native {
namespace {

constexpr std::array<std::uint32_t, 3> kHoverControlIds = {
    0x056FU, 0x0572U, 0x0575U};
constexpr std::array<std::uint32_t, 2> kRecordControlIds = {
    0x058EU, 0x058FU};
constexpr std::uintptr_t kSelectedRecordIndex4b7504 = 0x004B7504U;
constexpr std::uintptr_t kRecordIndexTable4b6cf0 = 0x004B6CF0U;
constexpr std::uintptr_t kActionRecords4a1b68 = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::int32_t __stdcall system_get_control_id(void* window) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(window));
}

std::uint8_t __fastcall default_read_record_triple(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_30(static_cast<const std::uint8_t*>(record), index);
}

void* __fastcall default_initialize_block(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept {
  return initialize_render_block_4613f3(
      block, unused_edx, first, second, third, count);
}

std::uint32_t __fastcall default_initialize_fields(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return initialize_three_461448(block, first, second, third);
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, StyledTextRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetSysColor(index));
}

void __cdecl default_draw_styled_control(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_control_4715ba(
      device_context, window, primary_color, secondary_color, mode, rectangle);
}

void __cdecl default_draw_default_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default_47158b(
      device_context, window, mode, rectangle);
}

WindowHoverState current_state = {
    reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
    reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
    reinterpret_cast<std::uint8_t*>(kActionRecords4a1b68),
};

WindowHoverDependencies current_dependencies = {
    &system_get_control_id,
    &default_read_record_triple,
    &default_initialize_block,
    &default_initialize_fields,
    &system_get_client_rectangle,
    &system_get_system_color,
    &default_draw_styled_control,
    &default_draw_default_border,
    &render_styled_text_46146f,
};

}  // namespace

WindowHoverDependencies& window_hover_renderer_dependencies() noexcept {
  return current_dependencies;
}

WindowHoverState& window_hover_renderer_state() noexcept {
  return current_state;
}

void reset_window_hover_renderer_dependencies() noexcept {
  current_dependencies = {
      &system_get_control_id,
      &default_read_record_triple,
      &default_initialize_block,
      &default_initialize_fields,
      &system_get_client_rectangle,
      &system_get_system_color,
      &default_draw_styled_control,
      &default_draw_default_border,
      &render_styled_text_46146f,
  };
}

void reset_window_hover_renderer_state() noexcept {
  current_state = {
      reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
      reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
      reinterpret_cast<std::uint8_t*>(kActionRecords4a1b68),
  };
}

void __cdecl render_hover_record_477697(
    void* device_context, void* window, void* record) noexcept {
  auto& hooks = current_dependencies;
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  const std::array<std::uint32_t, 2> values = {
      hooks.read_record_triple(bytes, nullptr, 0U),
      hooks.read_record_triple(bytes, nullptr, 1U),
  };
  const auto control_id = hooks.get_control_id(window);

  for (std::uint32_t index = 0; index < kRecordControlIds.size(); ++index) {
    if (static_cast<std::uint32_t>(control_id) == kRecordControlIds[index]) {
      std::array<std::uint8_t, 0x26> block{};
      (void)hooks.initialize_block(
          block.data(), nullptr, 0U, 0U, 0U, 0x26U);
      StyledTextRectangle rectangle{};
      (void)hooks.get_client_rectangle(window, &rectangle);
      (void)hooks.initialize_fields(
          block.data(), nullptr, values[index], 100U, 100U);
      hooks.render_styled_text(
          block.data(), nullptr, device_context, &rectangle, nullptr, 5U);
      return;
    }
  }
}

void __cdecl render_window_hover_4775c6(
    void* unused_context, void* device_context, void* window,
    std::uint32_t hovered_index) noexcept {
  (void)unused_context;
  auto& hooks = current_dependencies;
  const auto control_id = hooks.get_control_id(window);

  std::uint32_t index = 0;
  while (index < kHoverControlIds.size() &&
         static_cast<std::uint32_t>(control_id) != kHoverControlIds[index]) {
    ++index;
  }

  if (index < kHoverControlIds.size() &&
      (hovered_index & 0xFFU) == index) {
    const auto secondary_color = hooks.get_system_color(0x0EU);
    const auto primary_color = hooks.get_system_color(0x0DU);
    hooks.draw_styled_control(
        device_context, window, primary_color, secondary_color, 0, nullptr);
    return;
  }

  hooks.draw_default_border(device_context, window, 1, nullptr);
  const auto selected = *current_state.selected_record_index;
  const auto record_index = current_state.record_index_table[selected];
  const auto byte_offset = record_index * kActionRecordStride;
  auto* const record = current_state.records + byte_offset;
  render_hover_record_477697(device_context, window, record);
}

}  // namespace caocao::native
