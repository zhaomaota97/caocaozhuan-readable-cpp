#include <caocao/native/battle_status_row_render.hpp>

#include <caocao/native/action_text_render.hpp>
#include <caocao/native/character_glyph.hpp>
#include <caocao/native/character_output.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/win32_image_wrappers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {

std::uint32_t __fastcall lookup_action_record(
    void* object, void*, std::int32_t action_index) noexcept;
using BattleStatusSendMessageEntry = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;
BattleStatusSendMessageEntry get_send_message_entry() noexcept;

namespace {

constexpr char kStringFormat[] = {'%', 's', '\0'};
constexpr char kUnsignedFormat[] = {'%', 'u', '\0'};

constexpr std::uint32_t kBattleStatusRecordBase = 0x004af4c0U;
constexpr std::uint32_t kBattleStatusRecordStride = 0x46U;
constexpr std::uint32_t kClassTextTable = 0x0048bd40U;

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

std::int32_t native_center_y(
    std::int32_t top, std::int32_t bottom) noexcept {
  const auto sum = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(top) +
      static_cast<std::uint32_t>(bottom) + 0xfffffff0U);
  return sum / 2;
}

std::uint32_t __fastcall default_resolve_record_index(
    void* object, void*, std::int32_t action_index) noexcept {
  return lookup_action_record(object, nullptr, action_index);
}

void __fastcall default_prepare_row(
    void* object, void*, void* status_row) noexcept {
  dispatch_vtable_18_pointer(object, status_row);
}

void* __fastcall default_unit_name(void* unit_record, void*) noexcept {
  return reinterpret_cast<void*>(pointer_self(unit_record));
}

std::uint8_t __fastcall default_icon_index(
    const void* unit_record, void*) noexcept {
  return field_u8_default_action_mode(unit_record);
}

std::uint8_t __fastcall default_class_index(
    const void* unit_record, void*) noexcept {
  return field_u8_default_state(unit_record);
}

const char* __cdecl default_class_text(std::uint32_t class_index) noexcept {
  std::uint32_t text_address = 0;
  std::memcpy(&text_address,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(kClassTextTable) +
                  (class_index & 0xffU) * sizeof(text_address)),
              sizeof(text_address));
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(text_address));
}

std::uint32_t __fastcall default_virtual_54(void* object, void*) noexcept {
  return dispatch_vtable_u32_noargs_return_at(object, 0x54U);
}

std::uint32_t __fastcall default_virtual_20(
    void* object, void*, std::uint32_t argument) noexcept {
  return dispatch_vtable_20_u32(object, argument);
}

std::uint8_t __fastcall default_status_value(
    const void* unit_record, void*) noexcept {
  return field_u8_default_unit_status(unit_record);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return get_set_text_color_entry()(device_context, color);
}

std::int32_t __stdcall default_image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  return get_image_list_draw_entry()(
      image_list, index, device_context, x, y, flags);
}

void __fastcall default_draw_text(
    void* object, void*, void* status_row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept {
  draw_action_text(object, nullptr, status_row, text, rectangle, flags);
}

void __cdecl default_format_name(char* output, const char* name) noexcept {
  format_into_buffer(output, kStringFormat, name);
}

void __cdecl default_format_class(
    char* output, const char* format) noexcept {
  format_into_buffer(output, format);
}

void __cdecl default_format_unsigned(
    char* output, std::uint32_t value) noexcept {
  format_into_buffer(output, kUnsignedFormat, value);
}

constexpr BattleStatusRowRenderDependencies kDefaultDependencies = {
    &default_resolve_record_index,
    &default_prepare_row,
    &default_unit_name,
    &default_icon_index,
    &default_class_index,
    &default_class_text,
    &default_virtual_54,
    &default_virtual_20,
    &default_status_value,
    &default_set_text_color,
    &default_image_list_draw,
    &default_draw_text,
    &default_format_name,
    &default_format_class,
    &default_format_unsigned,
};

BattleStatusRowRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

BattleStatusRowRenderDependencies&
battle_status_row_render_dependencies() noexcept {
  return dependencies;
}

void reset_battle_status_row_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_battle_status_row(
    void* object, void*, void* status_row) noexcept {
  auto& hooks = dependencies;
  NativeTextRectangle rectangle{
      read_field<std::int32_t>(status_row, 0x1cU),
      read_field<std::int32_t>(status_row, 0x20U),
      read_field<std::int32_t>(status_row, 0x24U),
      read_field<std::int32_t>(status_row, 0x28U)};

  const auto action_index = read_field<std::int32_t>(status_row, 0x08U);
  const auto record_index = hooks.resolve_record_index(
      object, nullptr, action_index);
  const auto record_address = kBattleStatusRecordBase +
      record_index * kBattleStatusRecordStride;
  auto* const unit_record = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(record_address));
  hooks.prepare_row(object, nullptr, status_row);

  auto* const window = read_field<void*>(object, 0x10U);
  const auto row_count = read_field<std::uint8_t>(object, 0x14U);
  auto* const entries = read_field<const std::int32_t*>(object, 0x18U);
  for (std::uint32_t row = 0; row < row_count; ++row) {
    std::array<std::uint32_t, 2> style_state{1U, 0U};
    (void)get_send_message_entry()(
        window, 0x1019U, row,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
            style_state.data())));

    auto style = 0x8024U;
    switch (style_state[1] & 3U) {
      case 1U:
        style |= 2U;
        break;
      case 2U:
        style |= 1U;
        break;
      default:
        break;
    }

    const auto width = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(get_send_message_entry()(
            window, 0x101dU, row, 0)));
    rectangle.right = wrapping_add(
        wrapping_add(rectangle.left, width), -5);
    rectangle.left = wrapping_add(rectangle.left, 5);

    const auto entry_kind = entries[row];
    const auto device_context = read_field<void*>(status_row, 0x18U);
    std::array<char, 32> text{};
    switch (entry_kind) {
      case 0: {
        rectangle.left = wrapping_add(rectangle.left, -5);
        const auto* const name = reinterpret_cast<const char*>(
            hooks.unit_name(unit_record, nullptr));
        hooks.format_name(text.data(), name);
        const auto y = native_center_y(rectangle.top, rectangle.bottom);
        const auto x = wrapping_add(rectangle.left, 1);
        const auto icon = hooks.icon_index(unit_record, nullptr);
        auto* const image_list = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(get_send_message_entry()(
                window, 0x1002U, 1U, 0)));
        (void)hooks.image_list_draw(
            image_list, static_cast<std::int32_t>(icon), device_context,
            x, y, 1U);
        rectangle.left = wrapping_add(rectangle.left, 0x11);
        break;
      }
      case 1: {
        const auto class_index = hooks.class_index(unit_record, nullptr);
        hooks.format_class(text.data(), hooks.class_text(class_index));
        break;
      }
      case 2: {
        if (hooks.virtual_54(object, nullptr) != 0U &&
            hooks.virtual_20(object, nullptr,
                             static_cast<std::uint32_t>(action_index)) ==
                0U) {
          (void)hooks.set_text_color(device_context, 0x80U);
        }
        const auto value = hooks.status_value(unit_record, nullptr);
        hooks.format_unsigned(text.data(), value);
        break;
      }
      default:
        break;
    }

    hooks.draw_text(object, nullptr, status_row, text.data(), &rectangle,
                    style);
    rectangle.left = wrapping_add(rectangle.right, 5);
  }
}

}  // namespace caocao::native
