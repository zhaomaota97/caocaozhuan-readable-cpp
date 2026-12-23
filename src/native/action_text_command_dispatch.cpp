#include <caocao/native/action_text_command_dispatch.hpp>

#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/dialog_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/startup_ui_callbacks.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedActionReceiver = 0x004b5df0U;
constexpr std::uintptr_t kUnitRecordBase = 0x004b2c50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kUnresolvedIdentity = 0xffffU;
constexpr std::uint32_t kDialogFlags = 0x20U;

std::uint32_t __fastcall default_read_selector(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_mode_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_validate_identity(
    const void* identity_holder, void* unused_edx) noexcept {
  (void)unused_edx;
  return validate_unit_identity_in_first_field(
      identity_holder, unused_edx);
}

std::uint32_t __cdecl default_parse_number(const char* text) noexcept {
  return parse_integer(text);
}

std::uint8_t __fastcall default_record_class(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_record_identity(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

std::uint32_t __cdecl default_find_action_name(
    const std::uint8_t* text) noexcept {
  return find_action_record_by_name(text);
}

std::uint8_t* __fastcall default_copy_text(
    const void* receiver, void* unused_edx, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_text_until_line_marker(receiver, output, source);
}

std::uint32_t __cdecl default_display_text(
    const std::uint8_t* text, std::uint32_t identity,
    std::uint32_t flags) noexcept {
  return display_dialog_text(text, identity, flags);
}

void __fastcall default_apply_action(
    void* receiver, void* unused_edx, const std::uint8_t* text,
    std::uint32_t identity) noexcept {
  (void)receiver;
  (void)unused_edx;
  apply_restored_unit_action(text, identity);
}

constexpr ActionTextCommandDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_three,
    &default_validate_identity,
    &default_parse_number,
    &default_record_class,
    &default_record_identity,
    &default_find_action_name,
    &default_copy_text,
    &default_display_text,
    &default_apply_action,
};

ActionTextCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTextCommandDependencies&
action_text_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_text_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_text_commands(
    void* command) noexcept {
  auto& hooks = dependencies;
  const auto source_value = hooks.read_selector(command, nullptr, 5U);
  if (source_value == kDwordSentinel) return 5U;

  auto* cursor = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(source_value));
  auto identity = static_cast<std::uint32_t>(kUnresolvedIdentity);
  std::array<std::uint8_t, 0x402> text{};
  std::array<char, 4> number{};

  while (true) {
    std::uint32_t length = 0U;
    if (*cursor == 0x26U) {
      ++cursor;
      if (hooks.mode_is_three() != 0U && *cursor == 0x0aU) {
        identity = hooks.validate_identity(
            reinterpret_cast<const void*>(kFixedActionReceiver), nullptr) &
            0xffffU;
        ++cursor;
      } else if (hooks.mode_is_three() != 0U &&
                 *cursor >= 0x30U && *cursor <= 0x39U) {
        std::uint32_t index = 0U;
        for (; index < 2U && *cursor != 0x0aU; ++index) {
          number[index] = static_cast<char>(*cursor);
          number[index + 1U] = '\0';
          ++cursor;
        }
        const auto record_index = static_cast<std::uint8_t>(
            hooks.parse_number(number.data()));
        const auto* const record = reinterpret_cast<const void*>(
            kUnitRecordBase + static_cast<std::uintptr_t>(record_index) *
                                  kUnitRecordStride);
        if (hooks.record_class(record, nullptr) != 2U) return 1U;
        identity = hooks.record_identity(record, nullptr) & 0xffffU;
        ++cursor;
      } else {
        while (*cursor != 0x0aU) {
          text[length++] = *cursor;
          if (length > 0x400U) break;
          ++cursor;
        }
        ++cursor;
        text[length] = 0U;
        identity = hooks.find_action_name(text.data()) & 0xffffU;
      }
    }

    hooks.copy_text(nullptr, nullptr, text.data(), cursor);
    if (hooks.mode_is_three() == 0U ||
        identity == kUnresolvedIdentity) {
      (void)hooks.display_text(text.data(), identity, kDialogFlags);
    } else {
      hooks.apply_action(
          reinterpret_cast<void*>(kFixedActionReceiver), nullptr,
          text.data(), identity);
    }

    while (*cursor != 0U) {
      if (*cursor == 0x0aU && cursor[1] == 0x26U) {
        ++cursor;
        break;
      }
      ++cursor;
    }
    if (*cursor != 0x26U) return 1U;
  }
}

}  // namespace caocao::native
