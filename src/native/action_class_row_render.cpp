#include <caocao/native/action_class_row_render.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_count.hpp>
#include <caocao/native/character_glyph.hpp>
#include <caocao/native/character_output.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_label.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/win32_image_wrappers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <bit>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {

using ActionClassRowSendMessageHook = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
ActionClassRowSendMessageHook get_send_message_entry() noexcept;

namespace {

constexpr std::uint32_t kConditionRecordBase = 0x004A1140U;
constexpr std::uint32_t kConditionRecordStride = 0x19U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kGlobalRecord = 0x004B0770U;
constexpr std::uint32_t kStatusMessage = 0x1019U;
constexpr std::uint32_t kWidthMessage = 0x101DU;
constexpr std::uint32_t kImageListMessage = 0x1002U;
constexpr std::uint32_t kSelectionMessage = 0x102CU;
constexpr std::uint32_t kBaseFlags = 0x8024U;
constexpr std::uint32_t kGrayText = 0x80U;

constexpr char kStringFormat[] = {'%', 's', '\0'};
constexpr char kUnsignedFormat[] = {'%', 'u', '\0'};
constexpr char kDashText[] = "--";
constexpr char kMaxText[] = "MAX";
constexpr char kTripleDashText[] = "---";
constexpr char kCrossText[] = "\xA1\xC1";
constexpr char kCircleText[] = "\xA1\xF0";
constexpr char kNoText[] = "\xCE\xDE";
constexpr char kYesText[] = "\xD3\xD0";
constexpr char kStorehouseText[] = "\xB2\xD6\xBF\xE2";

constexpr std::array<const char*, 11> kCategoryText = {
    "\xBD\xA3", "\xC7\xB9", "\xB9\xAD", "\xB9\xF7", "\xC5\xDA\xB3\xB5",
    "\xC9\xC8", "\xB1\xA6\xBD\xA3", "\xEE\xF8\xBC\xD7",
    "\xD2\xC2\xB7\xFE", "\xB8\xA8\xD6\xFA", "\xB5\xC0\xBE\xDF",
};

constexpr std::array<const char*, 16> kStateText = {
    "\xC3\xBF\xBB\xD8\xBA\xCF\xBB\xD6\xB8\xB4HP",
    "\xC3\xBF\xBB\xD8\xBA\xCF\xBB\xD6\xB8\xB4MP",
    "\xC3\xBF\xBB\xD8\xBA\xCF\xBB\xD6\xB8\xB4\xD7\xB4\xCC\xAC",
    "\xC3\xBF\xBB\xD8\xBA\xCF\xBB\xF1\xB5\xC3" "Exp",
    "\xC3\xBF\xBB\xD8\xBA\xCF\xBB\xF1\xB5\xC3\xCE\xE4\xC6\xF7" "Exp",
    "\xC3\xBF\xBB\xD8\xBA\xCF\xBB\xF1\xB5\xC3\xBB\xA4\xBE\xDF" "Exp",
    "\xB8\xA8\xD6\xFA\xB9\xA5\xBB\xF7\xC1\xA6",
    "\xB8\xA8\xD6\xFA\xBE\xAB\xC9\xF1\xC1\xA6",
    "\xB8\xA8\xD6\xFA\xB7\xC0\xD3\xF9\xC1\xA6",
    "\xB8\xA8\xD6\xFA\xB1\xAC\xB7\xA2\xC1\xA6",
    "\xB8\xA8\xD6\xFA\xCA\xBF\xC6\xF8",
    "\xB8\xA8\xD6\xFAHP", "\xB8\xA8\xD6\xFAMP",
    "\xB8\xA8\xD6\xFA\xBB\xF1\xB5\xC3" "Exp",
    "\xB8\xA8\xD6\xFA\xD2\xC6\xB6\xAF\xC1\xA6",
    "\xCD\xBB\xBB\xF7\xD2\xC6\xB6\xAF",
};

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

std::int32_t centered_row_y(
    std::int32_t top, std::int32_t bottom) noexcept {
  const auto sum = static_cast<std::uint32_t>(top) +
                   static_cast<std::uint32_t>(bottom) + 0xFFFFFFF0U;
  return std::bit_cast<std::int32_t>(sum) / 2;
}

std::uint32_t __fastcall default_resolve_record(
    void* object, void*, std::int32_t action_index) noexcept {
  return lookup_action_record(object, nullptr, action_index);
}

void __fastcall default_prepare_row(void* object, void*, void* row) noexcept {
  dispatch_vtable_18_pointer(object, row);
}

std::uint32_t __fastcall default_action_kind(
    void* object, void*, std::uint32_t action_index) noexcept {
  return dispatch_vtable_20_u32(object, action_index);
}

const void* __fastcall default_class_record(
    std::uint32_t identity, void*) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kConditionRecordBase + (identity & 0xFFU) * kConditionRecordStride));
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(
      window, message, wparam, lparam);
}

int __cdecl default_format(
    char* output, const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto result = ::wvsprintfA(output, format, arguments);
  va_end(arguments);
  return result;
}

const char* __cdecl default_category_text(std::uint32_t index) noexcept {
  return index < kCategoryText.size() ? kCategoryText[index] : "";
}

const char* __cdecl default_state_text(std::uint32_t index) noexcept {
  return index < kStateText.size() ? kStateText[index] : "";
}

void __cdecl default_format_effect(
    char* output, std::int32_t identity, std::uint8_t state) noexcept {
  format_item_effect_label(output, identity, state);
}

const void* __cdecl default_global_record() noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(kGlobalRecord));
}

std::uint8_t __fastcall default_binding(
    const void* global_record, void*, std::uint32_t identity) noexcept {
  return record_key_binding(
      static_cast<const std::uint8_t*>(global_record), identity);
}

std::uint8_t __fastcall default_matching(
    const void* global_record, void*, std::uint32_t identity) noexcept {
  return count_matching_entries(global_record, identity);
}

const char* __fastcall default_action_name(
    void* action_record, void*) noexcept {
  return reinterpret_cast<const char*>(copy_nondigits(action_record));
}

std::uint8_t __cdecl default_count_actions(
    std::uint32_t selection) noexcept {
  return count_action_records(selection);
}

std::int32_t __stdcall default_image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  return get_image_list_draw_entry()(
      image_list, index, device_context, x, y, flags);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return get_set_text_color_entry()(device_context, color);
}

void __fastcall default_draw_text(
    void* object, void*, void* row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept {
  draw_action_text(object, nullptr, row, text, rectangle, flags);
}

constexpr ActionClassRowRenderDependencies kDefaultDependencies = {
    &default_resolve_record,
    &default_prepare_row,
    &default_action_kind,
    &default_class_record,
    &default_send_message,
    &default_format,
    &default_category_text,
    &default_state_text,
    &default_format_effect,
    &default_global_record,
    &default_binding,
    &default_matching,
    &default_action_name,
    &default_count_actions,
    &default_image_list_draw,
    &default_set_text_color,
    &default_draw_text,
};

ActionClassRowRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionClassRowRenderDependencies&
action_class_row_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_class_row_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_class_row(
    void* object, void*, void* row) noexcept {
  auto& hooks = dependencies;
  const auto identity_record = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.resolve_record(
          object, nullptr, read_field<std::int32_t>(row, 0x08U))));
  const auto identity = *identity_record;
  const auto* const class_record = static_cast<const std::uint8_t*>(
      hooks.class_record(identity, nullptr));

  NativeTextRectangle rectangle{
      read_field<std::int32_t>(row, 0x1CU),
      read_field<std::int32_t>(row, 0x20U),
      read_field<std::int32_t>(row, 0x24U),
      read_field<std::int32_t>(row, 0x28U)};
  hooks.prepare_row(object, nullptr, row);

  const auto* const window = read_field<void*>(object, 0x10U);
  const auto action_index = read_field<std::uint32_t>(row, 0x08U);
  const auto selected = hooks.send_message(
      const_cast<void*>(window), kSelectionMessage, action_index, 2) == 2;
  auto saved_color = 0xFFFFFFFFU;
  std::array<std::uint32_t, 2> style_state{1U, 0U};
  char text[32]{};

  const auto column_count = read_field<std::uint8_t>(object, 0x14U);
  const auto* const column_kinds =
      read_field<const std::uint32_t*>(object, 0x18U);
  for (std::uint32_t column = 0; column < column_count; ++column) {
    (void)hooks.send_message(
        const_cast<void*>(window), kStatusMessage, column,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
            style_state.data())));

    auto flags = kBaseFlags;
    switch (style_state[1] & 3U) {
      case 1U: flags = 0x8026U; break;
      case 2U: flags = 0x8025U; break;
      default: break;
    }

    const auto width = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(hooks.send_message(
            const_cast<void*>(window), kWidthMessage, column, 0)));
    rectangle.right = wrapping_add(
        wrapping_add(rectangle.left, -5), width);
    auto text_left = wrapping_add(rectangle.left, 5);

    switch (column_kinds[column]) {
      case 0: {
        hooks.format(text, kStringFormat, class_record);
        const auto y = centered_row_y(rectangle.top, rectangle.bottom);
        const auto x = wrapping_add(rectangle.left, 1);
        auto* const image_list = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(hooks.send_message(
                const_cast<void*>(window), kImageListMessage, 1U, 0)));
        (void)hooks.image_list_draw(
            image_list, class_record[0x13], read_field<void*>(row, 0x18U),
            x, y, 1U);
        text_left = wrapping_add(rectangle.left, 0x11);
        break;
      }
      case 1:
        text_left = wrapping_add(rectangle.left, 5);
        if (nested_state_band(class_record) == 2U) {
          hooks.format(text, kDashText);
        } else {
          hooks.format(text, kUnsignedFormat,
                       static_cast<std::uint32_t>(class_record[2]));
        }
        break;
      case 2:
        text_left = wrapping_add(rectangle.left, 5);
        if (nested_state_band(class_record) == 2U) {
          hooks.format(text, kDashText);
        } else if (identity_record[3] == 0xFFU) {
          hooks.format(text, kMaxText);
        } else {
          hooks.format(text, kUnsignedFormat,
                       static_cast<std::uint32_t>(identity_record[3]));
        }
        break;
      case 3:
        text_left = wrapping_add(rectangle.left, 5);
        hooks.format(text, kStringFormat,
                     hooks.category_text(nested_state_class(class_record)));
        break;
      case 4:
        text_left = wrapping_add(rectangle.left, 5);
        hooks.format(text, kStringFormat,
                     hooks.state_text(static_cast<std::uint8_t>(
                         state_value_minus_18(
                             const_cast<std::uint8_t*>(class_record),
                             nullptr))));
        break;
      case 5:
        text_left = wrapping_add(rectangle.left, 5);
        hooks.format_effect(text, identity,
                            identity_record[2]);
        break;
      case 6: {
        text_left = wrapping_add(rectangle.left, 5);
        if (hooks.action_kind(object, nullptr, action_index) == 0U &&
            read_field<std::uint32_t>(hooks.global_record(), 0x0CU) <
                static_cast<std::uint32_t>(class_record[0x12]) * 100U) {
          saved_color = hooks.set_text_color(
              read_field<void*>(row, 0x18U), kGrayText);
        }
        hooks.format(text, kUnsignedFormat,
                     static_cast<std::uint32_t>(class_record[0x12]) * 100U);
        break;
      }
      case 7:
        text_left = wrapping_add(rectangle.left, 5);
        if (!nested_state_band_is_not_three(class_record)) {
          hooks.format(text, kUnsignedFormat,
                       static_cast<std::uint32_t>(hooks.binding(
                           hooks.global_record(), nullptr, identity)));
        } else {
          const auto matches = hooks.matching(
              hooks.global_record(), nullptr, identity);
          const auto actions = hooks.count_actions(identity);
          hooks.format(text, kUnsignedFormat,
                       static_cast<std::uint32_t>(matches) + actions);
        }
        break;
      case 8:
        text_left = wrapping_add(rectangle.left, 5);
        if (read_field<std::uint32_t>(identity_record, 4U) == 0U) {
          if (hooks.action_kind(object, nullptr, action_index) == 0U) {
            saved_color = hooks.set_text_color(
                read_field<void*>(row, 0x18U), kGrayText);
          }
          hooks.format(text, kCrossText);
        } else {
          hooks.format(text, kCircleText);
        }
        break;
      case 9: {
        text_left = wrapping_add(rectangle.left, 5);
        const auto condition = unit_condition_value(
            class_record, class_record[2]);
        if (condition == 0xFFFFU) {
          if (hooks.action_kind(object, nullptr, action_index) == 0U) {
            saved_color = hooks.set_text_color(
                read_field<void*>(row, 0x18U), kGrayText);
          }
          hooks.format(text, kStringFormat, kTripleDashText);
        } else {
          hooks.format(text, kUnsignedFormat,
                       unit_condition_value(class_record, class_record[2]));
        }
        break;
      }
      case 10:
        text_left = wrapping_add(rectangle.left, 5);
        if (nested_early_state_flag(class_record)) {
          if (!selected) {
            saved_color = hooks.set_text_color(
                read_field<void*>(row, 0x18U), kGrayText);
          }
          hooks.format(text, kYesText);
        } else {
          hooks.format(text, kNoText);
        }
        break;
      case 11:
        text_left = wrapping_add(rectangle.left, 5);
        if (!nested_state_band_is_not_three(class_record)) {
          hooks.format(text, kUnsignedFormat,
                       static_cast<std::uint32_t>(hooks.binding(
                           hooks.global_record(), nullptr, identity)));
        } else {
          hooks.format(text, kUnsignedFormat,
                       static_cast<std::uint32_t>(hooks.matching(
                           hooks.global_record(), nullptr, identity)));
        }
        break;
      case 12: {
        text_left = wrapping_add(rectangle.left, 5);
        const auto action_record_index =
            read_field<std::int32_t>(identity_record, 8U);
        if (action_record_index == -1) {
          if (!selected) {
            saved_color = hooks.set_text_color(
                read_field<void*>(row, 0x18U), kGrayText);
          }
          hooks.format(text, kStorehouseText);
        } else {
          auto* const action_record = reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(
                  kActionRecordBase +
                  static_cast<std::uint32_t>(action_record_index) *
                      kActionRecordStride));
          hooks.format(
              text, hooks.action_name(action_record, nullptr));
        }
        break;
      }
      default:
        break;
    }

    rectangle.left = text_left;
    hooks.draw_text(object, nullptr, row, text, &rectangle, flags);
    rectangle.left = wrapping_add(rectangle.right, 5);
    if (saved_color != 0xFFFFFFFFU) {
      (void)hooks.set_text_color(
          read_field<void*>(row, 0x18U), saved_color);
      saved_color = 0xFFFFFFFFU;
    }
  }
}

}  // namespace caocao::native
