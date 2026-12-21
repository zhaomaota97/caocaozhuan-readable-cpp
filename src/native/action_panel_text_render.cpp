#include <caocao/native/action_panel_text_render.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionTextTable = 0x0048BD40U;
constexpr std::uint32_t kWeatherTextTable = 0x0048BC08U;
constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uint32_t kItemRecordBase = 0x004A1140U;
constexpr std::uint32_t kItemRecordStride = 0x19U;

constexpr std::uint32_t kDamageLabel = 0x0048E088U;
constexpr std::uint32_t kValueFormat = 0x0048E090U;
constexpr std::uint32_t kHitLabel = 0x0048E094U;
constexpr std::uint32_t kPercentFormat = 0x0048E09CU;
constexpr std::uint32_t kCombatDamageLabel = 0x0048E0A4U;
constexpr std::uint32_t kCombatValueFormat = 0x0048E0ACU;
constexpr std::uint32_t kCombatHitLabel = 0x0048E0B0U;
constexpr std::uint32_t kCombatPercentFormat = 0x0048E0B8U;
constexpr std::uint32_t kPlainValueFormat = 0x0048E0C0U;
constexpr std::uint32_t kEffectLabel = 0x0048E0C4U;
constexpr std::uint32_t kPlainPercentFormat = 0x0048E0CCU;
constexpr std::uint32_t kWeatherValueFormat = 0x0048E0D4U;
constexpr std::uint32_t kWeatherOneHundredthFormat = 0x0048E0D8U;
constexpr std::uint32_t kInvalidWeather = 0x0048E0DCU;
constexpr std::uint32_t kValidWeather = 0x0048E0E4U;

void* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

const void* native_const_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address));
}

const std::uint8_t* native_text(std::uint32_t address) noexcept {
  return static_cast<const std::uint8_t*>(native_const_pointer(address));
}

std::uint32_t load_u32(std::uint32_t address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, native_const_pointer(address), sizeof(value));
  return value;
}

const std::uint8_t* action_name(std::uint32_t index) noexcept {
  return static_cast<const std::uint8_t*>(native_const_pointer(load_u32(
      kActionTextTable + (index & 0xffU) * 4U)));
}

const std::uint8_t* weather_name(std::uint32_t index) noexcept {
  return static_cast<const std::uint8_t*>(native_const_pointer(load_u32(
      kWeatherTextTable + (index & 0xffU) * 4U)));
}

std::uint32_t __cdecl default_class_set(std::uint32_t value) noexcept {
  return third_range_is_enabled_449bac(value);
}

std::uint32_t __cdecl default_class_16(std::uint32_t value) noexcept {
  return byte_equals_16_449c36(value);
}

std::uint8_t __fastcall default_class_state(
    const void* record, void*) noexcept {
  return field_u8_43e320(record);
}

std::uint8_t __fastcall default_item_condition(
    const void* record, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __cdecl default_length(const char* text) noexcept {
  return string_length_47fc5a(text);
}

void* fixed_surface() noexcept {
  return &fixed_text_layout_cursor_492f38();
}

void __fastcall default_move_text(
    void* surface, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(surface), x, y);
}

void __fastcall default_set_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __cdecl default_draw_text(
    const void* ignored, const std::uint8_t* format) noexcept {
  draw_formatted_text_40faa0(ignored, format);
}

void __cdecl default_draw_value(
    const void* ignored, const std::uint8_t* format,
    std::uint32_t value) noexcept {
  draw_formatted_text_40faa0(ignored, format, value);
}

constexpr ActionPanelTextRenderDependencies kDefaultDependencies = {
    &default_class_set,
    &default_class_16,
    &default_class_state,
    &default_item_condition,
    &action_name,
    &weather_name,
    &default_length,
    &default_move_text,
    &default_set_color,
    &default_draw_text,
    &default_draw_value,
};

ActionPanelTextRenderDependencies dependencies = kDefaultDependencies;

void move_text(ActionPanelTextRenderDependencies& hooks,
               std::int32_t x, std::int32_t y) noexcept {
  hooks.move_text_40ebd7(
      fixed_surface(), nullptr, static_cast<std::uint32_t>(x),
      static_cast<std::uint32_t>(y));
}

void set_color(ActionPanelTextRenderDependencies& hooks,
               std::uint32_t color) noexcept {
  hooks.set_color_40ec84(fixed_surface(), nullptr, color);
}

void draw_text(ActionPanelTextRenderDependencies& hooks,
               std::uint32_t text) noexcept {
  hooks.draw_text_40faa0(fixed_surface(), native_text(text));
}

void draw_value(ActionPanelTextRenderDependencies& hooks,
                std::uint32_t format, std::uint32_t value) noexcept {
  hooks.draw_value_40faa0(fixed_surface(), native_text(format), value);
}

void draw_variable_text(ActionPanelTextRenderDependencies& hooks,
                        const std::uint8_t* text) noexcept {
  hooks.draw_text_40faa0(fixed_surface(), text);
}

void draw_variable_value(ActionPanelTextRenderDependencies& hooks,
                         const std::uint8_t* format,
                         std::uint32_t value) noexcept {
  hooks.draw_value_40faa0(fixed_surface(), format, value);
}

}  // namespace

ActionPanelTextRenderDependencies&
action_panel_text_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_text_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_action_panel_secondary_text_440e89(
    std::int32_t x, std::int32_t y, std::uint32_t display_value,
    std::uint32_t result_value, std::uint32_t mode,
    std::uint32_t item_or_class) noexcept {
  auto& hooks = action_panel_text_render_dependencies();
  const auto mode_byte = static_cast<std::uint8_t>(mode);
  const auto index_byte = static_cast<std::uint8_t>(item_or_class);

  if (mode_byte == 1U) {
    move_text(hooks, x += 1, y);
    set_color(hooks, 0x24U);
    draw_text(hooks, kDamageLabel);
    move_text(hooks, x += 5, y);
    set_color(hooks, 0x12U);
    draw_value(hooks, kValueFormat, display_value);
    move_text(hooks, x += 6, y);
    set_color(hooks, 0x43U);
    draw_text(hooks, kHitLabel);
    move_text(hooks, x += 5, y);
    set_color(hooks, 0x12U);
    draw_value(hooks, kPercentFormat, result_value);
    return;
  }

  if (mode_byte == 2U) {
    move_text(hooks, x += 1, y);
    set_color(hooks, 0x24U);
    const auto in_detail_set = hooks.class_is_in_detail_set_449bac(index_byte);
    const auto is_class_16 = in_detail_set == 0U
                                 ? hooks.class_is_16_449c36(index_byte)
                                 : 0U;
    if (in_detail_set != 0U || is_class_16 != 0U) {
      draw_text(hooks, kCombatDamageLabel);
      move_text(hooks, x + 5, y);
      set_color(hooks, 0x12U);
      draw_value(hooks, kCombatValueFormat, display_value);
    } else {
      const auto* const state_record = native_const_pointer(
          kActionStateBase +
          static_cast<std::uint32_t>(index_byte) * kActionStateStride);
      const auto state_class = hooks.class_state_43e320(
          state_record, nullptr);
      draw_variable_text(hooks, hooks.action_name(state_class));
    }
    move_text(hooks, x += 11, y);
    set_color(hooks, 0x43U);
    draw_text(hooks, kCombatHitLabel);
    move_text(hooks, x += 5, y);
    set_color(hooks, 0x12U);
    draw_value(hooks, kCombatPercentFormat, result_value);
    return;
  }

  if (mode_byte == 3U) {
    const auto* const state_record = native_const_pointer(
        kActionStateBase +
        static_cast<std::uint32_t>(index_byte) * kActionStateStride);
    const auto state_class = hooks.class_state_43e320(state_record, nullptr);
    move_text(hooks, x += 1, y);
    set_color(hooks, 0x35U);
    const auto* const name = hooks.action_name(state_class);
    draw_variable_text(hooks, name);
    if (state_class == 0x13U || state_class == 0x14U) {
      const auto length = hooks.string_length_47fc5a(
          reinterpret_cast<const char*>(name));
      move_text(hooks, x + static_cast<std::int32_t>(length) + 1, y);
      set_color(hooks, 0x12U);
      draw_value(hooks, kPlainValueFormat, display_value);
    }
    move_text(hooks, x += 11, y);
    set_color(hooks, 0x43U);
    draw_text(hooks, kEffectLabel);
    move_text(hooks, x += 5, y);
    set_color(hooks, 0x12U);
    draw_value(hooks, kPlainPercentFormat, result_value);
    return;
  }

  if (mode_byte != 4U) return;

  const auto* const item_record = native_const_pointer(
      kItemRecordBase +
      static_cast<std::uint32_t>(index_byte) * kItemRecordStride);
  const auto condition = hooks.item_condition_409540(item_record, nullptr);
  move_text(hooks, x += 1, y);
  set_color(hooks, 0x35U);
  const auto* const name = hooks.weather_name(condition);
  draw_variable_text(hooks, name);

  switch (condition) {
    case 0x3f:
    case 0x40:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a: {
      const auto length = hooks.string_length_47fc5a(
          reinterpret_cast<const char*>(name));
      move_text(hooks, x += static_cast<std::int32_t>(length) + 1, y);
      set_color(hooks, 0x12U);
      draw_value(hooks, kWeatherValueFormat, display_value);
      return;
    }
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x4c: {
      const auto length = hooks.string_length_47fc5a(
          reinterpret_cast<const char*>(name));
      move_text(hooks, x += static_cast<std::int32_t>(length) + 1, y);
      set_color(hooks, 0x12U);
      draw_text(hooks, result_value == 0U ? kInvalidWeather : kValidWeather);
      return;
    }
    case 0x4b: {
      const auto length = hooks.string_length_47fc5a(
          reinterpret_cast<const char*>(name));
      move_text(hooks, x += static_cast<std::int32_t>(length) + 1, y);
      set_color(hooks, 0x12U);
      draw_value(hooks, kWeatherOneHundredthFormat, display_value / 100U);
      return;
    }
    default:
      return;
  }
}

}  // namespace caocao::native
