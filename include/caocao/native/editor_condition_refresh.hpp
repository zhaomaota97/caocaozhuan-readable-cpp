#pragma once

#include <cstdint>

namespace caocao::native {

using EditorModePredicateEntry = std::uint32_t(__cdecl*)() noexcept;
using EditorStateStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using EditorMapRefreshEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct EditorConditionRefreshDependencies {
  EditorModePredicateEntry mode_is_three;
  EditorStateStoreEntry store_state;
  EditorMapRefreshEntry refresh_map;
};

EditorConditionRefreshDependencies&
editor_condition_refresh_dependencies() noexcept;
void reset_editor_condition_refresh_dependencies() noexcept;

// Native function 0x00449CAE. When the global mode predicate is nonzero,
// store byte 6 in the byte after fixed receiver 0x004B3D08 and refresh the map
// receiver at 0x004B4250. A zero predicate performs no calls or writes.
void __cdecl refresh_editor_condition_449cae() noexcept;

}  // namespace caocao::native
