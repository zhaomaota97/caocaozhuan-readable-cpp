#include <caocao/native/status_window_command.hpp>

#include <caocao/native/dialog_display.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_candidate_selection.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::array<std::uint8_t, 15> kSellFormat{
    '%', 's', 0xa3, 0xac, 0xc2, 0xf4, 0xb5, 0xf4,
    0xce, 0xef, 0xd7, 0xca, 0xa3, 0xa1, 0x00};
constexpr std::array<std::uint8_t, 15> kBuyFormat{
    '%', 's', 0xa3, 0xac, 0xc2, 0xf2, 0xbd, 0xf8,
    0xce, 0xef, 0xd7, 0xca, 0xa3, 0xa1, 0x00};
constexpr std::array<std::uint8_t, 15> kWarehouseFormat{
    '%', 's', 0xa3, 0xac, 0xb4, 0xf2, 0xbf, 0xaa,
    0xb2, 0xd6, 0xbf, 0xe2, 0xa3, 0xa1, 0x00};
constexpr std::array<std::uint8_t, 5> kConfirmation{
    0xca, 0xc7, 0xa3, 0xa1, 0x00};

constexpr std::uintptr_t kStatusWindowReceiver = 0x00496F38U;

std::uint32_t load_u32(const void* receiver, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(receiver) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* receiver, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(receiver) + offset, &value,
              sizeof(value));
}

std::uint32_t __cdecl default_selected_record_is_active() noexcept {
  return selected_status_record_is_active_426af3();
}

void* __cdecl default_status_receiver() noexcept {
  return status_window_receiver();
}

void __cdecl default_enable_menu(std::uint32_t value) noexcept {
  enable_game_menu_4759bc(value);
}

void __fastcall default_set_low_control_bits(
    void* object, void* unused_edx) noexcept {
  set_low_four_bits_41a0c0(object, unused_edx);
}

void __cdecl default_release_frame() noexcept {
  release_render_frame_41e5f6();
}

std::uint32_t __fastcall default_action_selector(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return unsigned_byte_half_40d28f(object);
}

void* __cdecl default_action_table_entry(std::uint8_t selector) noexcept {
  constexpr std::uint32_t table_base = 0x004aeb68U;
  constexpr std::uint32_t table_stride = 0x28U;
  auto& storage = object_table_storage();
  const auto offset = static_cast<std::size_t>(
      table_base - kObjectTableStorageBase) +
      static_cast<std::size_t>(selector) * table_stride;
  return offset < storage.size() ? storage.data() + offset : nullptr;
}

std::uint32_t __cdecl default_action_field_zero(
    const void* record) noexcept {
  return field_u32_45f670(record);
}

std::uint32_t __cdecl default_action_field_four(
    const void* record) noexcept {
  return field_u32_41a170(record);
}

std::uint8_t* __cdecl default_resolve_action_identity(
    std::uint32_t action) noexcept {
  return copy_record_nondigits_below_512_406760(action);
}

std::uint32_t __cdecl default_display_dialog(
    const std::uint8_t* text, std::uint32_t action,
    std::uint32_t flags) noexcept {
  return display_dialog_text_42d5f1(text, action, flags);
}

void __cdecl default_run_sell_dialog(std::uint32_t mode) noexcept {
  using RawEntry = void(__cdecl*)(std::uint32_t) noexcept;
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00461d18U))(mode);
}

void __cdecl default_run_buy_dialog(std::uint32_t mode) noexcept {
  default_run_sell_dialog(mode);
}

void __cdecl default_run_warehouse_dialog() noexcept {
  using RawEntry = void(__cdecl*)() noexcept;
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00461cb0U))();
}

bool __fastcall default_collect_candidates(void* object, void*) noexcept {
  return collect_sequence_candidates_41856a(object, nullptr);
}

std::uintptr_t __cdecl default_secondary_window() noexcept {
  return auxiliary_window_snapshot().secondary_window_4b7508;
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  const auto entry = get_show_window_entry();
  return entry != nullptr ? entry(window, command) : 0;
}

std::uint32_t __cdecl default_set_dialog_word(std::uint16_t word) noexcept {
  return set_dialog_action_word_42c858(word);
}

void __cdecl default_set_main_window_start_state(std::uint32_t value) noexcept {
  set_main_window_start_state(value);
}

std::uint16_t __cdecl default_discard_dialog_word() noexcept {
  return discard_word_4b0772_42c88d();
}

constexpr StatusWindowCommandDependencies kDefaultDependencies = {
    &default_selected_record_is_active,
    &default_status_receiver,
    &default_enable_menu,
    &default_set_low_control_bits,
    &default_release_frame,
    &default_action_selector,
    &default_action_table_entry,
    &default_action_field_zero,
    &default_action_field_four,
    &default_resolve_action_identity,
    &default_display_dialog,
    &default_run_sell_dialog,
    &default_run_buy_dialog,
    &default_run_warehouse_dialog,
    &default_collect_candidates,
    &default_secondary_window,
    &default_show_window,
    &default_set_dialog_word,
    &default_set_main_window_start_state,
    &default_discard_dialog_word,
};

StatusWindowCommandDependencies dependencies = kDefaultDependencies;

std::uint32_t action_value(std::uint32_t slot) noexcept {
  auto& hooks = status_window_command_dependencies();
  const auto selector = static_cast<std::uint8_t>(hooks.action_selector(
      global_state_4b0770(), nullptr));
  const auto record = hooks.action_table_entry(selector);
  return slot == 2U ? hooks.action_field_zero(record)
                    : hooks.action_field_four(record);
}

void format_and_display(
    const std::uint8_t* format, const std::uint8_t* identity,
    std::uint32_t value) noexcept {
  std::array<std::uint16_t, 50> buffer{};
  (void)::wsprintfA(
      reinterpret_cast<LPSTR>(buffer.data()),
      reinterpret_cast<LPCSTR>(format),
      reinterpret_cast<LPCSTR>(identity));
  auto& hooks = status_window_command_dependencies();
  (void)hooks.display_dialog(
      reinterpret_cast<const std::uint8_t*>(buffer.data()), 0U, 0U);
  (void)hooks.display_dialog(kConfirmation.data(), value, 0U);
}

}  // namespace

StatusWindowCommandDependencies& status_window_command_dependencies() noexcept {
  return dependencies;
}

void reset_status_window_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* status_window_receiver() noexcept {
  return reinterpret_cast<void*>(kStatusWindowReceiver);
}

void __cdecl status_window_draw_content(
    std::uint32_t slot, void* bitmap,
    std::uint32_t command) noexcept {
  (void)bitmap;
  auto& hooks = status_window_command_dependencies();
  const auto selected_is_active = hooks.selected_record_is_active();
  if ((command & 0xffffU) != 0x056bU || (command >> 16U) != 0U) return;
  auto* receiver = hooks.status_receiver();
  if (object_bit_is_clear_41a028(receiver, slot) == 0U) return;

  hooks.enable_menu(0U);
  hooks.set_low_control_bits(receiver, nullptr);
  hooks.release_frame();

  std::uint32_t candidate_result = 0;
  switch (slot) {
    case 0:
      if (load_u32(receiver, 0x1cU) != 0U && selected_is_active != 0U) {
        const auto value = action_value(0U);
        const auto identity = hooks.resolve_action_identity(value);
        format_and_display(kSellFormat.data(), identity, value);
        store_u32(receiver, 0x1cU, 0U);
      }
      hooks.run_sell_dialog(1U);
      break;
    case 1:
      if (load_u32(receiver, 0x18U) != 0U && selected_is_active != 0U) {
        const auto value = action_value(1U);
        const auto identity = hooks.resolve_action_identity(value);
        format_and_display(kBuyFormat.data(), identity, value);
        store_u32(receiver, 0x18U, 0U);
      }
      hooks.run_buy_dialog(0U);
      break;
    case 2:
      if (load_u32(receiver, 0x14U) != 0U && selected_is_active != 0U) {
        const auto value = action_value(2U);
        const auto identity = hooks.resolve_action_identity(value);
        format_and_display(kWarehouseFormat.data(), identity, value);
        store_u32(receiver, 0x14U, 0U);
      }
      hooks.run_warehouse_dialog();
      break;
    case 3:
      candidate_result = hooks.collect_candidates(
          fixed_scene_state_492f90().data(), nullptr) ? 1U : 0U;
      if (candidate_result != 0U) {
        hooks.show_window(reinterpret_cast<void*>(hooks.secondary_window()), 0);
        (void)hooks.set_dialog_word(0U);
        hooks.set_main_window_start_state(1U);
      }
      break;
    default:
      break;
  }

  if (candidate_result == 0U) {
    static_cast<std::uint8_t*>(receiver)[0x10U] = 0U;
    hooks.enable_menu(hooks.discard_dialog_word());
  }
}

}  // namespace caocao::native
