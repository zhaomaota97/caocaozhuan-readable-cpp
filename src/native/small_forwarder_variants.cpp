#include <caocao/native/small_forwarder_variants.hpp>

#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_stack.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/startup_transition.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/turn_ratio_bar.hpp>
#include <caocao/native/unit_coordinate_placement.hpp>
#include <caocao/native/unit_occupancy_marker.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __stdcall system_end_dialog(
    void* window, std::uint32_t result) noexcept {
  return static_cast<std::uint32_t>(::EndDialog(
      static_cast<HWND>(window), static_cast<INT_PTR>(result)));
}

std::uint32_t __cdecl system_open_row_dialog(
    void* parent, std::uint32_t index, std::uint32_t value_28,
    std::uint32_t value_29) noexcept {
  open_row_dialog(parent, index, value_28, value_29);
  return 0U;
}

std::uint32_t __stdcall system_delete_file(const char* path) noexcept {
  return static_cast<std::uint32_t>(::DeleteFileA(path));
}

std::uint32_t __stdcall system_get_file_size(std::uint32_t handle) noexcept {
  return static_cast<std::uint32_t>(::GetFileSize(
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(handle)), nullptr));
}

std::uint32_t __stdcall system_read_file(
    std::uint32_t handle, void* buffer, std::uint32_t bytes,
    std::uint32_t* bytes_read) noexcept {
  return static_cast<std::uint32_t>(::ReadFile(
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(handle)), buffer,
      bytes, reinterpret_cast<DWORD*>(bytes_read), nullptr));
}

std::uint32_t __stdcall system_set_file_pointer(
    std::uint32_t handle, std::int32_t distance, std::int32_t* high,
    std::uint32_t method) noexcept {
  return static_cast<std::uint32_t>(::SetFilePointer(
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(handle)), distance,
      reinterpret_cast<LONG*>(high), method));
}

std::uint32_t __stdcall system_write_file(
    std::uint32_t handle, const void* buffer, std::uint32_t bytes,
    std::uint32_t* bytes_written) noexcept {
  return static_cast<std::uint32_t>(::WriteFile(
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(handle)), buffer,
      bytes, reinterpret_cast<DWORD*>(bytes_written), nullptr));
}

std::uint32_t __fastcall default_read_file_slot(
    void* receiver, void*, std::uint32_t buffer,
    std::uint32_t bytes) noexcept {
  return read_file_default_read_file(
      receiver, nullptr, reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(buffer)), bytes);
}

std::uint32_t __fastcall default_seek_file_slot(
    void* receiver, void*, std::uint32_t distance,
    std::uint32_t method) noexcept {
  seek_file(receiver, nullptr, static_cast<std::int32_t>(distance), method);
  return 0U;
}

std::uint32_t __fastcall default_write_file_slot(
    void* receiver, void*, std::uint32_t buffer,
    std::uint32_t bytes) noexcept {
  return write_file_write_file_at(
      receiver, nullptr, reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(buffer)), bytes);
}

std::uint32_t __fastcall default_copy_method_buffer_slot(
    void* receiver, void*, std::uint32_t index,
    const std::uint32_t* arguments, std::uint32_t byte_count) noexcept {
  copy_to_indexed_table_value(
      receiver, nullptr, index, arguments, byte_count);
  return 0U;
}

std::uint32_t __fastcall default_close_owned_handle_slot(
    void* receiver, void*) noexcept {
  return close_owned_handle(reinterpret_cast<std::uint32_t*>(receiver));
}

std::uint32_t __fastcall default_select_map_interaction_slot(
    void* receiver, void*, std::uint32_t mode,
    std::uint32_t selected_index) noexcept {
  const auto* const result = select_map_interaction(
      receiver, nullptr, static_cast<std::uint8_t>(mode),
      static_cast<std::uint8_t>(selected_index));
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(result));
}

std::uint32_t __cdecl default_write_unit_occupancy_marker_slot(
    void* coordinate, std::uint32_t unit_index) noexcept {
  write_unit_occupancy_marker(
      static_cast<const std::uint8_t*>(coordinate),
      static_cast<std::uint8_t>(unit_index));
  return 0U;
}

std::uint32_t __fastcall default_initialize_composite_slot(
    void* receiver, void*) noexcept {
  (void)initialize_composite(receiver, nullptr);
  return 0U;
}

std::uint32_t __fastcall default_construct_render_table_slot(
    void* receiver, void*) noexcept {
  (void)construct_render_table(receiver, nullptr);
  return 0U;
}

std::uint32_t __fastcall default_open_fixed_dialog_slot(
    void* receiver, void*) noexcept {
  return static_cast<std::uint32_t>(open_dynamic_dialog(
      receiver, nullptr, 0x0117U,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          game_window_handle()))));
}

std::uint32_t __fastcall default_friendly_field_slot(
    void* receiver, void*) noexcept {
  return field_u8_default_unit_is_friendly(receiver);
}

std::uint32_t __fastcall default_place_unit_coordinate_slot(
    void* receiver, void*, std::uint32_t x, std::uint32_t y) noexcept {
  place_unit_coordinate_if_available(
      receiver, nullptr, static_cast<std::uint8_t>(x),
      static_cast<std::uint8_t>(y));
  return 0U;
}

std::uint32_t __cdecl default_render_turn_ratio_slot(
    std::uint32_t first, std::uint32_t second) noexcept {
  render_turn_ratio_bar(first, second);
  return 0U;
}

std::uint32_t __fastcall default_refresh_action_map_slot(
    void* receiver, void*) noexcept {
  refresh_action_map(receiver, nullptr);
  return 0U;
}

std::uint32_t __fastcall default_initialize_eight_records_slot(
    void* receiver, void*) noexcept {
  (void)initialize_eight_records(receiver);
  return 0U;
}

std::uint32_t __cdecl default_refresh_startup_display_slot() noexcept {
  refresh_startup_display();
  return 0U;
}

std::uint32_t __cdecl default_wait_for_startup_transition_slot() noexcept {
  wait_for_startup_transition();
  return 0U;
}

std::uint32_t __fastcall default_restored_unit_action_slot(
    void*, void*, std::uint32_t text, std::uint32_t action_index) noexcept {
  apply_restored_unit_action(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(text)),
      action_index);
  return 0U;
}

constexpr SmallForwarderVariantDependencies kDefaultDependencies = {
    &system_end_dialog,
    &default_read_file_slot,
    &default_seek_file_slot,
    &default_write_file_slot,
    &default_copy_method_buffer_slot,
    &reload_sequence_entries,
    &default_close_owned_handle_slot,
    &system_delete_file,
    &system_get_file_size,
    &system_read_file,
    &system_set_file_pointer,
    &system_write_file,
    &system_open_row_dialog,
    &default_select_map_interaction_slot,
    &default_write_unit_occupancy_marker_slot,
    &default_initialize_composite_slot,
    &default_construct_render_table_slot,
    &default_open_fixed_dialog_slot,
    &default_friendly_field_slot,
    &default_place_unit_coordinate_slot,
    &default_render_turn_ratio_slot,
    &default_refresh_action_map_slot,
    &default_initialize_eight_records_slot,
    &default_refresh_startup_display_slot,
    &default_wait_for_startup_transition_slot,
    &default_restored_unit_action_slot,
};

constexpr std::uintptr_t kFixedForwarderGlobal = 0x004b6a68U;

SmallForwarderVariantDependencies dependencies = kDefaultDependencies;
std::uint32_t forwarder_global_fallback = 0;

void* field_address(void* receiver, std::uintptr_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(receiver) + offset);
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* initialize_vtable(
    void* receiver, SmallForwarderMethodEntry initializer,
    std::uint32_t vtable) noexcept {
  (void)initializer(receiver, nullptr);
  store_u32(receiver, vtable);
  return receiver;
}

}  // namespace

SmallForwarderVariantDependencies&
small_forwarder_variant_dependencies() noexcept {
  return dependencies;
}

void reset_small_forwarder_variant_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t& fixed_forwarder_global() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kFixedForwarderGlobal);
  }
  return forwarder_global_fallback;
}

std::uint32_t __fastcall end_dialog_ff(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().end_dialog(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(field_address(receiver, 4U)))), 0xFFU);
}

std::uint32_t __fastcall end_dialog_zero(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().end_dialog(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(field_address(receiver, 4U)))), 0U);
}

std::uint32_t __fastcall forward_default_read_file(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return small_forwarder_variant_dependencies().call_forward_slot_1(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall forward_default_read_at(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_forward_slot_2(receiver, nullptr, first, 0U);
  return hooks.call_forward_slot_1(receiver, nullptr, second, third);
}

std::uint32_t __fastcall forward_run_slot_5(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return small_forwarder_variant_dependencies().call_forward_slot_2(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall forward_default_write_file(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_1(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall forward_run_slot_6(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  const std::array<std::uint32_t, 3> arguments{first, second, third};
  return small_forwarder_variant_dependencies().call_forward_slot_3(
      receiver, nullptr, 3U, arguments.data(), 0x0CU);
}

std::uint32_t __fastcall forward_run_slot_7(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().call_forward_slot_4(
             receiver, nullptr) == 0U
      ? 0U
      : 1U;
}

void __fastcall forward_run_slot_8(
    void* receiver, void*, std::uint32_t first) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  const std::array<std::uint32_t, 1> arguments{first};
  (void)hooks.call_forward_slot_3(
      receiver, nullptr, 0U, arguments.data(), sizeof(first));
  (void)hooks.call_forward_slot_4(receiver, nullptr);
}

std::uint32_t __fastcall remove_file(
    void* receiver, void*, const char* path) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_small_forwarder_variant_dependencies_slot_2(receiver, nullptr);
  return hooks.delete_file(path);
}

std::uint32_t __fastcall file_size(
    void* receiver, void*) noexcept {
  const auto handle = load_u32(receiver);
  if (handle == 0U) return 0U;
  const auto size = small_forwarder_variant_dependencies().get_file_size(handle);
  return size == 0xffffffffU ? 0U : size;
}

std::uint32_t __fastcall read_file_default_read_file(
    void* receiver, void*, void* buffer, std::uint32_t bytes) noexcept {
  const auto handle = load_u32(receiver);
  if (handle == 0U) return 0U;
  std::uint32_t retries = 0U;
  std::uint32_t bytes_read = 0U;
  for (;;) {
    if (small_forwarder_variant_dependencies().read_file(
            handle, buffer, bytes, &bytes_read) != 0U) {
      return bytes_read;
    }
    if (retries > 5U) return 0U;
    ++retries;
  }
}

void __fastcall seek_file(
    void* receiver, void*, std::int32_t distance,
    std::uint32_t method) noexcept {
  const auto normalized = method <= 2U ? method : 0U;
  const auto handle = load_u32(receiver);
  if (handle == 0U) return;
  (void)small_forwarder_variant_dependencies().set_file_pointer(
      handle, distance, nullptr, normalized);
}

std::uint32_t __fastcall write_file_write_file_at(
    void* receiver, void*, const void* buffer, std::uint32_t bytes) noexcept {
  std::uint32_t bytes_written = 0U;
  const auto handle = load_u32(receiver);
  if (handle != 0U &&
      small_forwarder_variant_dependencies().write_file(
          handle, buffer, bytes, &bytes_written) == 0U) {
    bytes_written = 0U;
  }
  return bytes_written;
}

std::uint32_t __fastcall write_file_at(
    void* receiver, void*, std::int32_t distance,
    const void* buffer, std::uint32_t bytes) noexcept {
  seek_file(receiver, nullptr, distance, 0U);
  return write_file_write_file_at(receiver, nullptr, buffer, bytes);
}

std::uint32_t __cdecl forward_run_slot_9(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_3(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          fixed_forwarder_global())),
      first, second, third);
}

std::uint32_t __fastcall forward_run_slot_10(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_4(
      receiver, nullptr, 0U, 0xFFU);
}

std::uint32_t __fastcall forward_default_refresh_map(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_5(
      field_address(receiver, 6U), 0xFFU);
}

void* __fastcall initialize_vtable_default_initialize_object(
    void* receiver, void*) noexcept {
  return initialize_vtable(
      receiver,
      small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_6,
      0x004871F0U);
}

void* __fastcall initialize_vtable_initialize(
    void* receiver, void*) noexcept {
  return initialize_vtable(
      receiver,
      small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_7,
      0x00487400U);
}

std::uint32_t __cdecl open_fixed_dialog() noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  const auto action_result = hooks.call_small_forwarder_variant_dependencies_slot_8(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B5E98U)),
      nullptr);
  const auto input = hooks.call_small_forwarder_variant_dependencies_slot_9(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B5EBCU)),
      nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "fixed-action-dialog action-result=%08x input=%08x "
                 "secondary-byte=%02x\n",
                 action_result, input,
                 static_cast<unsigned int>(
                     field_u8_default_unit_is_friendly(
                         reinterpret_cast<const void*>(
                             static_cast<std::uintptr_t>(0x004B5EBCU)))));
    std::fflush(stderr);
  }
  return input;
}

std::uint32_t __fastcall forward_packed_pair(
    void* receiver, void*, const std::uint8_t* input) noexcept {
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto input_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(input));
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_10(
      receiver, nullptr,
      (input_value & 0xFFFFFF00U) | input[0],
      (receiver_value & 0xFFFFFF00U) | input[1]);
}

std::uint32_t __fastcall forward_receiver_pair(
    void* receiver, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(receiver);
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_11(
      static_cast<std::uint32_t>(bytes[2]) + 1U,
      (receiver_value & 0xFFFFFF00U) | bytes[3]);
}

std::uint32_t __fastcall refresh_forwarded_record(
    void* receiver, void*) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  const auto value = static_cast<const std::uint8_t*>(receiver)[4];
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  (void)hooks.call_small_forwarder_variant_dependencies_slot_5(
      field_address(receiver, 6U),
      (receiver_value & 0xFFFFFF00U) | value);
  return hooks.call_small_forwarder_variant_dependencies_slot_12(receiver, nullptr);
}

std::uint32_t __fastcall refresh_startup_state(
    void* receiver, void*) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_small_forwarder_variant_dependencies_slot_13(receiver, nullptr);
  (void)hooks.refresh_small_forwarder_variant_dependencies();
  (void)hooks.wait_small_forwarder_variant_dependencies();
  return attract_transition_state();
}

std::uint32_t __cdecl load_fixed_text_pairs() noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  auto* const receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x004B5DF0U));
  (void)hooks.call_load_fixed_text_pairs(
      receiver, nullptr,
      static_cast<std::uint32_t>(0x0048CC24U), 0U);
  return hooks.call_load_fixed_text_pairs(
      receiver, nullptr,
      static_cast<std::uint32_t>(0x0048CC50U), 0x9DU);
}

}  // namespace caocao::native
