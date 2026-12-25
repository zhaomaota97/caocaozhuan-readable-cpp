#pragma once

#include <cstdint>

namespace caocao::native {

using SceneStatusSelectionRecordEntry =
    void* (__cdecl*)(std::uint32_t) noexcept;
using SceneStatusSelectionQueryEntry = std::uint32_t (__cdecl*)() noexcept;
using SceneStatusSelectionResourceEntry = std::uint32_t (__cdecl*)() noexcept;
using SceneStatusSelectionMenuEntry = void (__cdecl*)() noexcept;
using SceneStatusSelectionRecordLookupEntry = void* (__cdecl*)() noexcept;
using SceneStatusSelectionPairEntry =
    std::uint16_t (__cdecl*)(void*, void*) noexcept;
using SceneStatusSelectionWordReadEntry =
    std::uint16_t (__fastcall*)(const void*, void*) noexcept;
using SceneStatusSelectionWordStoreEntry =
    void (__fastcall*)(void*, void*, std::uint32_t) noexcept;
using SceneStatusSelectionFrameEntry = void (__cdecl*)() noexcept;
using SceneStatusSelectionWindowEntry =
    void (__fastcall*)(void*, void*) noexcept;
using SceneStatusSelectionMaskEntry =
    std::uint16_t (__cdecl*)(std::uint16_t) noexcept;
using SceneStatusSelectionTransitionEntry =
    std::uint32_t (__cdecl*)(std::uint16_t, std::uint16_t) noexcept;

struct SceneStatusSelectionUpdateDependencies {
  SceneStatusSelectionRecordEntry resolve_record;
  SceneStatusSelectionQueryEntry query_scene_status;
  SceneStatusSelectionResourceEntry update_resource_selection;
  SceneStatusSelectionMenuEntry update_menu_state;
  SceneStatusSelectionRecordLookupEntry resolve_selected_record;
  SceneStatusSelectionPairEntry classify_pair;
  SceneStatusSelectionWordReadEntry read_pair_word;
  SceneStatusSelectionWordStoreEntry store_pair_word;
  SceneStatusSelectionFrameEntry render_map_frame;
  SceneStatusSelectionWordReadEntry read_status_word;
  SceneStatusSelectionMaskEntry mask_status_word;
  SceneStatusSelectionWindowEntry hide_main_window;
  SceneStatusSelectionTransitionEntry dispatch_transition;
  volatile std::uint32_t* scene_status;
  volatile std::uint32_t* previous_scene_status;
  volatile std::uint16_t* selection_trigger;
  volatile std::uint16_t* selected_index;
  volatile std::uint16_t* selected_record;
  std::uintptr_t main_window_object;
};

SceneStatusSelectionUpdateDependencies&
scene_status_selection_update_dependencies() noexcept;
void reset_scene_status_selection_update_dependencies() noexcept;
void* __cdecl resolve_native_selected_status_record() noexcept;

// Refresh the status selection for one scene frame. A non-zero scene-status
// query publishes a changed status word and may refresh the selected menu.
// When the trigger is clear and the selected index is below 0x80, classify the
// old and new records, save the old pair word, render and mask the new status
// word, hide the main window, dispatch mode one, restore and redraw the old pair
// word, refresh the menu and mark the trigger consumed with 0xFFFF.
void __cdecl refresh_scene_status_selection() noexcept;

}  // namespace caocao::native
