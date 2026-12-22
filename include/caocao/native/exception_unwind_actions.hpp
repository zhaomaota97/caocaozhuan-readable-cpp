#pragma once

#include <cstdint>

namespace caocao::native {

enum class CallerFrameObjectSource : std::uint8_t {
  slot_address,
  stored_pointer,
  adjusted_pointer,
  conditional_adjusted_pointer,
};

enum class CallerFrameCleanupTarget : std::uint8_t {
  destroy_action_record,
  destroy_surface,
  destroy_text_window_components,
  cleanup_subobject_forwarder,
  destroy_text_window_object,
  destroy_subobject,
  cleanup_subobject,
  destroy_sequence_storage,
  release_owned_handle,
  destroy_window_control_subobject,
  empty_object_destructor,
  destroy_nested_records,
  destroy_composite_subobjects,
  destroy_base_object,
  destroy_layout_object,
  destroy_window_image_roots,
  destroy_windows_object_adapter,
  destroy_window_image_range_adapter,
  destroy_window_image_range,
  destroy_nested_windows,
  destroy_nested_subobjects,
  destroy_window_base,
  destroy_layout_windows,
  destroy_nested_text_layout,
  destroy_lambda,
  destroy_lambda_members,
  destroy_text_composite_object,
  destroy_layout_object_invoke,
  destroy_windows_object,
  destroy_vtable_object,
  destroy_surface_holder,
  destroy_small_surface_holder,
  free_heap_block,
};

using CallerFrameObjectCleanupEntry = std::uint32_t(__cdecl*)(
    CallerFrameCleanupTarget target, void* receiver) noexcept;
using CallerFrameValueCleanupEntry = std::uint32_t(__cdecl*)(
    CallerFrameCleanupTarget target, std::uint32_t value) noexcept;

struct CallerFrameCleanupDependencies {
  CallerFrameObjectCleanupEntry invoke_object_cleanup;
  CallerFrameValueCleanupEntry invoke_value_cleanup;
};

CallerFrameCleanupDependencies default_caller_frame_cleanup_dependencies() noexcept;

// Return the native target address represented by a readable cleanup target.
std::uint32_t caller_frame_cleanup_target_address(
    CallerFrameCleanupTarget target) noexcept;

// Execute the cleanup fragment selected by its native entry address. The
// caller frame is the EBP value seen by the fragment, so a slot at
// frame_offset resolves to frame_pointer - frame_offset.
std::uint32_t cleanup_component_from_exception_frame(
    std::uint32_t entry_address, std::uintptr_t frame_pointer,
    const CallerFrameCleanupDependencies* dependencies = nullptr) noexcept;

}  // namespace caocao::native
