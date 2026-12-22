#include <caocao/native/exception_unwind_actions.hpp>

#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/sequence_object_lifecycle.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/text_window_lifecycle.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <cstring>

namespace caocao::native {
namespace {

struct ObjectCleanupAction {
  std::uint32_t entry_address;
  CallerFrameObjectSource source;
  std::uint32_t frame_offset;
  std::uint32_t pointer_adjustment;
  CallerFrameCleanupTarget target;
};

struct ValueCleanupAction {
  std::uint32_t entry_address;
  std::uint32_t frame_offset;
  CallerFrameCleanupTarget target;
};

struct TargetAddressEntry {
  CallerFrameCleanupTarget target;
  std::uint32_t address;
};

constexpr ObjectCleanupAction object_cleanup_actions[] = {
#include "exception_unwind_object_actions.inc"
};

constexpr ValueCleanupAction value_cleanup_actions[] = {
#include "exception_unwind_value_actions.inc"
};

constexpr TargetAddressEntry target_addresses[] = {
#include "exception_unwind_target_addresses.inc"
};

std::uint32_t load_frame_dword(
    std::uintptr_t frame_pointer, std::uint32_t offset) noexcept {
  const auto address = static_cast<std::uint32_t>(frame_pointer - offset);
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(
                         static_cast<std::uintptr_t>(address)),
              sizeof(value));
  return value;
}

const ObjectCleanupAction* find_object_action(
    std::uint32_t entry_address) noexcept {
  for (const auto& action : object_cleanup_actions) {
    if (action.entry_address == entry_address) return &action;
  }
  return nullptr;
}

const ValueCleanupAction* find_value_action(
    std::uint32_t entry_address) noexcept {
  for (const auto& action : value_cleanup_actions) {
    if (action.entry_address == entry_address) return &action;
  }
  return nullptr;
}

std::uint32_t invoke_default_object_cleanup(
    CallerFrameCleanupTarget target, void* receiver) noexcept {
  switch (target) {
    case CallerFrameCleanupTarget::destroy_action_record:
      return destroy_action_record(static_cast<std::uint32_t*>(receiver));
    case CallerFrameCleanupTarget::destroy_surface:
      destroy_surface_default_destroy_surface_slot_2(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_text_window_components:
      return destroy_text_window(receiver, nullptr);
    case CallerFrameCleanupTarget::cleanup_subobject_forwarder:
      return cleanup_subobject(receiver, nullptr);
    case CallerFrameCleanupTarget::destroy_text_window_object:
      destroy_text_window_object(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_subobject:
      destroy_subobject(receiver);
      return 0;
    case CallerFrameCleanupTarget::cleanup_subobject:
      return cleanup_subobject(receiver, nullptr);
    case CallerFrameCleanupTarget::destroy_sequence_storage:
      destroy_sequence_storage(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::release_owned_handle:
      return release_owned_handle(static_cast<std::uint32_t*>(receiver));
    case CallerFrameCleanupTarget::destroy_window_control_subobject:
      destroy_window_control_subobject(receiver);
      return 0;
    case CallerFrameCleanupTarget::empty_object_destructor:
      empty_thiscall_trivial_object_destructor(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_nested_records:
      destroy_nested_records(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_composite_subobjects:
      destroy_composite_subobjects(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_base_object:
      destroy_base_object(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_layout_object:
      destroy_layout_object_native_object_lifecycle_dependencies(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_window_image_roots:
      destroy_window_image_roots(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_windows_object_adapter:
      return destroy_run_slot_2(receiver, nullptr);
    case CallerFrameCleanupTarget::destroy_window_image_range_adapter:
      return destroy_run_slot_3(receiver, nullptr);
    case CallerFrameCleanupTarget::destroy_window_image_range:
      destroy_window_image_range(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_nested_windows:
      destroy_nested_windows(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_nested_subobjects:
      destroy_nested_subobjects(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_window_base:
      destroy_window_base(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_layout_windows:
      destroy_layout_windows(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_nested_text_layout:
      destroy_nested_text_layout(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_lambda:
      destroy_lambda(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_lambda_members:
      destroy_lambda_members(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_text_composite_object:
      destroy_text_composite_object(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_layout_object_invoke:
      destroy_layout_object_invoke(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_windows_object:
      destroy_windows_object(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_vtable_object:
      destroy_vtable_object(receiver);
      return 0;
    case CallerFrameCleanupTarget::destroy_surface_holder:
      destroy_surface_holder(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::destroy_small_surface_holder:
      destroy_small_surface_holder(receiver, nullptr);
      return 0;
    case CallerFrameCleanupTarget::free_heap_block:
      return 0;
  }
  return 0;
}

std::uint32_t invoke_default_value_cleanup(
    CallerFrameCleanupTarget target, std::uint32_t value) noexcept {
  if (target == CallerFrameCleanupTarget::free_heap_block) {
    free_heap_block_default_free_heap_block(value);
  }
  return 0;
}

}  // namespace

CallerFrameCleanupDependencies
default_caller_frame_cleanup_dependencies() noexcept {
  return {
      &invoke_default_object_cleanup,
      &invoke_default_value_cleanup,
  };
}

std::uint32_t caller_frame_cleanup_target_address(
    CallerFrameCleanupTarget target) noexcept {
  for (const auto& entry : target_addresses) {
    if (entry.target == target) return entry.address;
  }
  return 0;
}

std::uint32_t cleanup_component_from_exception_frame(
    std::uint32_t entry_address, std::uintptr_t frame_pointer,
    const CallerFrameCleanupDependencies* dependencies) noexcept {
  const CallerFrameCleanupDependencies defaults =
      default_caller_frame_cleanup_dependencies();
  const auto& hooks = dependencies == nullptr ? defaults : *dependencies;

  if (const auto* action = find_object_action(entry_address)) {
    const std::uint32_t slot = load_frame_dword(
        frame_pointer, action->frame_offset);
    std::uint32_t receiver = 0;
    switch (action->source) {
      case CallerFrameObjectSource::slot_address:
        receiver = static_cast<std::uint32_t>(
            frame_pointer - action->frame_offset);
        break;
      case CallerFrameObjectSource::stored_pointer:
        receiver = slot;
        break;
      case CallerFrameObjectSource::adjusted_pointer:
        receiver = slot + action->pointer_adjustment;
        break;
      case CallerFrameObjectSource::conditional_adjusted_pointer:
        receiver = slot == 0 ? 0 : slot + action->pointer_adjustment;
        break;
    }
    if (hooks.invoke_object_cleanup == nullptr) return 0;
    return hooks.invoke_object_cleanup(
        action->target, reinterpret_cast<void*>(
                            static_cast<std::uintptr_t>(receiver)));
  }

  if (const auto* action = find_value_action(entry_address)) {
    const auto value = load_frame_dword(frame_pointer, action->frame_offset);
    if (hooks.invoke_value_cleanup == nullptr) return 0;
    return hooks.invoke_value_cleanup(action->target, value);
  }
  return 0;
}

}  // namespace caocao::native
