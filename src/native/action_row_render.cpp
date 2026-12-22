#include <caocao/native/action_row_render.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/character_glyph.hpp>
#include <caocao/native/character_output.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kClassTextTable = 0x0048bea8U;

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

const void* __cdecl default_unit_record(std::uint32_t index) noexcept {
  return differential_unit_record(index & 0xffU);
}

std::uint32_t __fastcall default_query_identity(
    void* object, void*, std::int32_t action_index) noexcept {
  return lookup_action_record(object, nullptr, action_index);
}

std::uint8_t __fastcall default_find_unit(
    const void* action_record, void*) noexcept {
  return find_unit_index_by_action_identity(
      static_cast<const std::uint16_t*>(action_record), nullptr);
}

void __fastcall default_prepare_row(
    void* object, void*, void* action_row) noexcept {
  dispatch_vtable_18_pointer(object, action_row);
}

std::uint8_t __fastcall default_record_byte(
    const void* record, void*, std::uint32_t field) noexcept {
  return static_cast<const std::uint8_t*>(record)[field];
}

std::uint8_t __fastcall default_record_flag(
    const void* record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(record), mask);
}

std::uint16_t __fastcall default_record_identity(
    const void* record, void*) noexcept {
  return record_word_mask_0fff(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_unit_value(
    const void* unit_record, void*, std::uint32_t field) noexcept {
  return field == 4U ? field_u32_default_attack_value(unit_record)
                     : field_u32_default_movement_value(unit_record);
}

std::uint32_t __fastcall default_action_score(
    const void* action_record, void*, std::uint32_t column) noexcept {
  switch (column) {
    case 4: return action_score_limit_500(action_record, nullptr);
    case 5: return action_score_limit_250(action_record, nullptr);
    case 6: return action_stat_default_action_score_slot_1(action_record, nullptr);
    case 7: return action_stat_default_action_score_slot_3(action_record, nullptr);
    case 8: return action_stat_default_action_score_slot_2(action_record, nullptr);
    case 9: return action_stat_default_action_score_slot_4(action_record, nullptr);
    default: return action_stat_default_action_score_slot_5(action_record, nullptr);
  }
}

std::uint8_t __fastcall default_unit_attribute(
    const void* unit_record, void*, std::uint32_t column) noexcept {
  switch (column) {
    case 6: return field_u8_default_field_18(unit_record);
    case 7: return field_u8_default_byte_1a(unit_record);
    case 8: return field_u8_default_field_19(unit_record);
    case 9: return field_u8_default_byte_1b(unit_record);
    default: return field_u8_default_byte_1c(unit_record);
  }
}

std::uint32_t __fastcall default_unit_stat(
    const void* unit_record, void*, std::uint32_t column) noexcept {
  switch (column) {
    case 6: return unit_stat_default_unit_stat_slot_1(unit_record, nullptr);
    case 7: return unit_stat_default_unit_stat_2(unit_record, nullptr);
    case 8: return unit_stat_default_unit_stat_slot_2(unit_record, nullptr);
    case 9: return unit_stat_default_unit_stat_3(unit_record, nullptr);
    default: return unit_stat_default_unit_stat_4(unit_record, nullptr);
  }
}

std::uint32_t __fastcall default_action_stat(
    const void* action_record, void*, std::uint32_t column) noexcept {
  return default_action_score(action_record, nullptr, column);
}

std::uint8_t* __fastcall default_copy_nondigit_name(
    void* action_record, void*) noexcept {
  return copy_nondigits(action_record);
}

const char* __cdecl default_class_text(std::uint32_t class_index) noexcept {
  std::uint32_t text_address = 0;
  std::memcpy(&text_address,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(kClassTextTable) +
                  class_index * 4U),
              sizeof(text_address));
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(text_address));
}

std::uint32_t __cdecl default_threshold(
    std::uint32_t value, std::uint32_t threshold) noexcept {
  return threshold_from_remainder(value, threshold);
}

char* __cdecl default_copy_string(
    char* output, const char* source) noexcept {
  return string_copy(output, source);
}

std::uint8_t* __cdecl default_copy_fixed_string(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  return copy_c_string(output, source);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return get_set_text_color_entry()(device_context, color);
}

constexpr ActionRowRenderDependencies kDefaultDependencies = {
    &default_query_identity,
    &default_find_unit,
    &default_prepare_row,
    &default_record_byte,
    &default_record_flag,
    &default_record_identity,
    &default_unit_record,
    &default_unit_value,
    &default_action_score,
    &default_unit_attribute,
    &default_unit_stat,
    &default_action_stat,
    &default_copy_nondigit_name,
    &default_class_text,
    &default_threshold,
    &default_copy_string,
    &default_copy_fixed_string,
    &default_set_text_color,
};

ActionRowRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRowRenderDependencies& action_row_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_row_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_row(
    void* object, void*, void* action_row) noexcept {
  auto& hooks = dependencies;
  const auto action_index = read_field<std::int32_t>(action_row, 0x08U);
  const auto identity = hooks.query_identity(
      object, nullptr, action_index);
  const auto* const action_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(identity));

  NativeTextRectangle rectangle{
      read_field<std::int32_t>(action_row, 0x1cU),
      read_field<std::int32_t>(action_row, 0x20U),
      read_field<std::int32_t>(action_row, 0x24U),
      read_field<std::int32_t>(action_row, 0x28U)};
  const auto unit_index = hooks.find_unit(action_record, nullptr);
  const void* const unit_record = unit_index == 0xffU
      ? nullptr
      : hooks.unit_record(unit_index);
  hooks.prepare_row(object, nullptr, action_row);

  const auto window = read_field<void*>(object, 0x10U);
  const auto selection_result = get_send_message_entry()(
      window, 0x102cU, static_cast<std::uintptr_t>(action_index), 2);
  const bool selected = selection_result == 2;
  std::uint32_t saved_color = 0xffffffffU;

  const auto column_count =
      static_cast<std::uint32_t>(read_field<std::uint8_t>(object, 0x14U));
  const auto* const columns = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(
          read_field<std::uint32_t>(object, 0x18U)));
  for (std::uint32_t column = 0; column < column_count; ++column) {
    struct StyleBlock {
      std::uint32_t sentinel;
      std::uint32_t style;
    } style{1U, 0U};
    (void)get_send_message_entry()(
        window, 0x1019U, column,
        static_cast<std::intptr_t>(
            reinterpret_cast<std::uintptr_t>(&style)));

    std::uint32_t flags = 0x8024U;
    switch (style.style & 3U) {
      case 1: flags = 0x8026U; break;
      case 2: flags = 0x8025U; break;
      default: break;
    }

    const auto width = static_cast<std::uint32_t>(
        get_send_message_entry()(window, 0x101dU, column, 0));
    rectangle.right = std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(wrapping_add(rectangle.left, -5)) + width);
    rectangle.left = wrapping_add(rectangle.left, 5);

    std::array<std::uint8_t, 16> text{};
    const auto action_type = columns[column];
    switch (action_type) {
      case 0: {
        const auto* const source = hooks.copy_nondigit_name(
            const_cast<void*>(action_record), nullptr);
        (void)hooks.copy_string(
            reinterpret_cast<char*>(text.data()),
            reinterpret_cast<const char*>(source));
        break;
      }
      case 1:
        if (!selected) {
          (void)hooks.record_byte(action_record, nullptr, 0x2bU);
          const auto level_value = hooks.record_byte(
              action_record, nullptr, 0x2cU);
          const auto repeated_class = hooks.record_byte(
              action_record, nullptr, 0x2bU);
          if (hooks.threshold(repeated_class, level_value) != 0U &&
              hooks.record_identity(action_record, nullptr) < 0xaeU) {
            saved_color = 0x80U;
          }
        }
        (void)hooks.copy_string(
            reinterpret_cast<char*>(text.data()),
            hooks.class_text(hooks.record_byte(
                action_record, nullptr, 0x2bU)));
        break;
      case 2:
        format_into_buffer(
            reinterpret_cast<char*>(text.data()), "%u",
            static_cast<std::uint32_t>(hooks.record_byte(
                action_record, nullptr, 0x2cU)));
        break;
      case 3: {
        const auto experience = hooks.record_byte(
            action_record, nullptr, 0x2dU);
        if (experience == 0xffU) {
          (void)hooks.copy_fixed_string(
              text.data(), reinterpret_cast<const std::uint8_t*>("MAX"));
        } else {
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%u",
              static_cast<std::uint32_t>(hooks.record_byte(
                  action_record, nullptr, 0x2dU)));
        }
        break;
      }
      case 4:
        if (unit_index == 0xffU) {
          const auto maximum = hooks.action_score(
              action_record, nullptr, column);
          const auto repeated = hooks.action_score(
              action_record, nullptr, column);
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%3u/%3u",
              repeated, maximum);
        } else {
          if (!selected && hooks.record_flag(
                  unit_record, nullptr, 0x10U) != 0U) {
            saved_color = 0x80U;
          }
          const auto maximum = hooks.action_score(
              action_record, nullptr, column);
          const auto current = hooks.unit_value(
              unit_record, nullptr, column);
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%3u/%3u",
              current, maximum);
        }
        break;
      case 5:
        if (unit_index == 0xffU) {
          const auto maximum = hooks.action_score(
              action_record, nullptr, column);
          const auto repeated = hooks.action_score(
              action_record, nullptr, column);
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%3u/%3u",
              repeated, maximum);
        } else {
          if (!selected && hooks.record_flag(
                  unit_record, nullptr, 0x04U) != 0U) {
            saved_color = 0x80U;
          }
          const auto maximum = hooks.action_score(
              action_record, nullptr, column);
          const auto current = hooks.unit_value(
              unit_record, nullptr, column);
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%3u/%3u",
              current, maximum);
        }
        break;
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
        if (unit_index == 0xffU) {
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%u",
              hooks.action_stat(action_record, nullptr, column));
        } else {
          if (!selected) {
            const auto first_attribute = hooks.unit_attribute(
                unit_record, nullptr, column);
            if (first_attribute < 3U) {
              saved_color = 0x80U;
            } else {
              const auto repeated_attribute = hooks.unit_attribute(
                  unit_record, nullptr, column);
              if (repeated_attribute >= 4U) saved_color = 0xff0000U;
            }
          }
          format_into_buffer(
              reinterpret_cast<char*>(text.data()), "%u",
              hooks.unit_stat(unit_record, nullptr, column));
        }
        break;
      default:
        break;
    }

    const auto device_context = read_field<void*>(action_row, 0x18U);
    if (saved_color != 0xffffffffU) {
      saved_color = hooks.set_text_color(device_context, saved_color);
    }
    draw_action_text(
        object, nullptr, action_row, reinterpret_cast<char*>(text.data()),
        &rectangle, flags);
    rectangle.left = wrapping_add(rectangle.right, 5);
    if (saved_color != 0xffffffffU) {
      (void)hooks.set_text_color(device_context, saved_color);
      saved_color = 0xffffffffU;
    }
  }
}

}  // namespace caocao::native
