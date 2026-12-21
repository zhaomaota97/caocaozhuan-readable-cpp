#include <caocao/native/runtime_world_reset.hpp>

#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/map_resource_loading.hpp>

namespace caocao::native {
namespace {

void* __stdcall default_load_cursor(
    void* instance, const void* cursor_name) noexcept {
  const auto entry = get_load_cursor_entry();
  return entry == nullptr ? nullptr : entry(instance, cursor_name);
}

void* __stdcall default_set_cursor(void* cursor) noexcept {
  const auto entry = get_set_cursor_entry();
  return entry == nullptr ? nullptr : entry(cursor);
}

void __cdecl default_reset_map_grid_state() noexcept {
  reset_map_grid_state_4297ca();
}

void __cdecl default_generate_triangle_table() noexcept {
  initialize_triangle_table_427b5c();
}

void __cdecl default_load_map_resource() noexcept {
  load_map_resource_428857();
}

void __cdecl default_clear_initialization_globals() noexcept {
  clear_initialization_globals_4297a8();
}

void __cdecl default_finish_status_transition() noexcept {
  // Implemented by the following native dependency in the recovery chain.
  // The function under test still calls this boundary in its original slot.
}

constexpr RuntimeWorldResetDependencies kDefaultDependencies = {
    &default_load_cursor,
    &default_set_cursor,
    &default_reset_map_grid_state,
    &default_generate_triangle_table,
    &default_load_map_resource,
    &default_clear_initialization_globals,
    &default_finish_status_transition,
};

RuntimeWorldResetDependencies dependencies = kDefaultDependencies;

}  // namespace

RuntimeWorldResetDependencies& runtime_world_reset_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_world_reset_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl reset_runtime_world_429ff6() noexcept {
  auto& access = runtime_world_reset_dependencies();
  auto* const loaded_cursor = access.load_cursor_4863b0(
      nullptr, reinterpret_cast<const void*>(
                   static_cast<std::uintptr_t>(0x7f02U)));
  auto* const saved_cursor = access.set_cursor_486294(loaded_cursor);

  set_status_action_mask_498070(0U);
  set_selected_status_record_word_49cee4(0xffffU);
  set_status_mode_49cee0(0x00ffU);

  access.reset_map_grid_state_4297ca();
  access.generate_triangle_table_427b5c();
  access.load_map_resource_428857();
  access.clear_initialization_globals_4297a8();
  access.finish_status_transition_42a054();

  access.set_cursor_486294(saved_cursor);
}

}  // namespace caocao::native
