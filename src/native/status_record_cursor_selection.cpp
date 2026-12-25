#include <caocao/native/status_record_cursor_selection.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/game_time.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_resource_refresh.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/status_records.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_read_time() noexcept {
  return tick_count_divided_by_50();
}

void __cdecl default_store_time(std::uint32_t value) noexcept {
  (void)write_global_main_slot_2(value);
}

std::uint16_t __fastcall default_read_cursor_x(
    const void* object, void*) noexcept {
  return static_cast<std::uint16_t>(field_u32_invoke_slot_6(object));
}

std::uint16_t __fastcall default_read_cursor_y(
    const void* object, void*) noexcept {
  return static_cast<std::uint16_t>(field_u32_invoke_slot_7(object));
}

std::uint32_t __cdecl default_scene_gate_is_zero() noexcept {
  return first_u32_is_zero(fixed_scene_state().data());
}

std::uint16_t __cdecl default_read_record_count() noexcept {
  return selected_status_object_count();
}

void* __cdecl default_resolve_selected_record(
    std::uint16_t index) noexcept {
  // The native pointer table is addressed as 0x0049EFBC + index * 4 for
  // indices 1..count. The readable helper exposes the same table zero-based.
  return index == 0U ? nullptr : selected_status_object(
      static_cast<std::uint16_t>(index - 1U));
}

std::uint16_t __fastcall default_read_record_flag(
    const void* record, void*) noexcept {
  return field_u16_select_status_objects(record);
}

std::uint16_t __fastcall default_read_record_status(
    const void* record, void*) noexcept {
  return field_u16_lookup_status_record(record);
}

std::uint32_t __cdecl default_classify_status(
    std::uint16_t value) noexcept {
  return high_nibble_status_world_transition_dependencies(value);
}

void __fastcall default_read_coordinates(
    const void* record, void*, std::uint16_t* x,
    std::uint16_t* y) noexcept {
  copy_word_pair_status_record_coordinates(record, x, y);
}

std::uint16_t __cdecl default_lookup_status_record(
    std::int16_t identifier) noexcept {
  return lookup_status_record(identifier);
}

std::uint32_t __cdecl default_release_status_source(
    std::uint16_t identifier) noexcept {
  return release_status_source(identifier);
}

void __cdecl default_store_cursor_record(
    std::uint16_t index) noexcept {
  set_status_record_cursor(index);
}

void __cdecl default_store_resource_source(
    std::uint32_t source) noexcept {
  set_scene_resource_source_pointer(
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(source)));
}

constexpr StatusRecordCursorSelectionDependencies kDefaultDependencies = {
    &default_read_time,
    &default_store_time,
    &default_read_cursor_x,
    &default_read_cursor_y,
    &default_scene_gate_is_zero,
    &default_read_record_count,
    &default_resolve_selected_record,
    &default_read_record_flag,
    &default_read_record_status,
    &default_classify_status,
    &default_read_coordinates,
    &default_lookup_status_record,
    &default_release_status_source,
    &default_store_cursor_record,
    &default_store_resource_source,
};

StatusRecordCursorSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusRecordCursorSelectionDependencies&
status_record_cursor_selection_dependencies() noexcept {
  return dependencies;
}

void reset_status_record_cursor_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl refresh_status_record_under_cursor() noexcept {
  auto& hooks = status_record_cursor_selection_dependencies();

  hooks.store_time(hooks.read_time());
  hooks.store_resource_source(0U);
  hooks.store_cursor_record(0xffffU);

  const auto cursor_x = hooks.read_cursor_x(
      fixed_scene_state().data(), nullptr);
  const auto cursor_y = hooks.read_cursor_y(
      fixed_scene_state().data(), nullptr);

  if (hooks.scene_gate_is_zero() != 0U) return;
  if (hooks.read_record_count() == 0U) return;

  auto index = hooks.read_record_count();
  for (;;) {
    if (index == 0U) return;

    void* const record = hooks.resolve_selected_record(index);
    (void)hooks.read_record_flag(record, nullptr);
    const auto status = hooks.read_record_status(record, nullptr);
    if ((hooks.classify_status(status) & 0xffffU) != 0x3000U) {
      std::uint16_t record_x = 0U;
      std::uint16_t record_y = 0U;
      hooks.read_coordinates(
          record, nullptr, &record_x, &record_y);

      if (!(record_x == 0xffffU && record_y == 0xffffU)) {
        const auto signed_cursor_x = static_cast<std::int16_t>(cursor_x);
        const auto signed_cursor_y = static_cast<std::int16_t>(cursor_y);
        const auto signed_record_x = static_cast<std::int16_t>(record_x);
        const auto signed_record_y = static_cast<std::int16_t>(record_y);
        const auto record_right = static_cast<std::int16_t>(
            static_cast<std::uint16_t>(record_x + 0x30U));
        const auto record_bottom = static_cast<std::int16_t>(
            static_cast<std::uint16_t>(record_y + 0x40U));

        if (signed_cursor_x >= signed_record_x &&
            signed_cursor_x <= record_right &&
            signed_cursor_y >= signed_record_y &&
            signed_cursor_y <= record_bottom) {
          const auto matched_status =
              hooks.read_record_status(record, nullptr);
          const auto cursor_record = hooks.lookup_status_record(
              static_cast<std::int16_t>(matched_status));
          if (cursor_record == 0xffffU) return;

          const auto source = hooks.release_status_source(matched_status);
          hooks.store_resource_source(source);
          hooks.store_cursor_record(cursor_record);
          return;
        }
      }
    }

    index = static_cast<std::uint16_t>(index - 1U);
  }
}

}  // namespace caocao::native
