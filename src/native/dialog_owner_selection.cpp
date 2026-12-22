#include <caocao/native/dialog_owner_selection.hpp>

#include <caocao/native/dialog_owner_chain.hpp>
#include <caocao/native/dialog_window_activation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/window_state.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kSelectionOffset = 0x10U;
constexpr std::size_t kChildOffset = 0x0CU;
constexpr std::size_t kWindowOffset = 0x10U;
constexpr std::uint32_t kOwnerNodeSize = 0x18U;
constexpr std::uint32_t kPopupStyleMask = 0x80000000U;
constexpr std::int32_t kWindowStyleIndex = -0x10;

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

std::int32_t __stdcall default_get_window_long(
    void* window, std::int32_t index) noexcept {
  return get_get_window_long_entry()(window, index);
}

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

std::uint32_t __stdcall default_get_thread_process_id(
    void* window, std::uint32_t* process_id) noexcept {
  return get_get_window_thread_process_id_entry()(window, process_id);
}

int __stdcall system_enumerate_thread_windows(
    std::uint32_t thread, DialogOwnerEnumerationCallback callback,
    void* parameter) noexcept {
  return ::EnumThreadWindows(
      static_cast<DWORD>(thread),
      reinterpret_cast<WNDENUMPROC>(callback), reinterpret_cast<LPARAM>(parameter));
}

void* __cdecl default_find_owner(std::int32_t window) noexcept {
  return find_dialog_owner(window);
}

std::uint32_t __cdecl default_probe_tracked(void* window) noexcept {
  return probe_tracked_window(window);
}

void __fastcall default_attach_window(
    void* receiver, void* unused_edx, void* window) noexcept {
  prepare_embedded_window(receiver, unused_edx, window);
}

std::uint32_t __fastcall default_node_window(
    const void* node, void*) noexcept {
  return field_u32_default_attack_value(node);
}

std::uint32_t __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_default_allocate(size);
}

void* __cdecl default_construct_node(void* object) noexcept {
  return initialize_text_subobject(object);
}

constexpr DialogOwnerSelectionDependencies kDefaultDependencies = {
    &default_find_owner,
    &default_probe_tracked,
    &default_attach_window,
    &default_node_window,
    &system_get_parent,
    &default_get_window_long,
    &default_is_window_visible,
    &default_get_thread_process_id,
    &system_enumerate_thread_windows,
    &default_allocate,
    &default_construct_node,
};

DialogOwnerSelectionDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::uint32_t pointer_value(const void* value) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

}  // namespace

DialogOwnerSelectionDependencies& dialog_owner_selection_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_owner_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

int __stdcall enumerate_dialog_owner_window(
    void* window, void* cursor_parameter) noexcept {
  auto& hooks = dependencies;
  const auto style = static_cast<std::uint32_t>(hooks.get_window_long(
      window, kWindowStyleIndex));
  if ((style & kPopupStyleMask) != kPopupStyleMask) return 1;
  if (hooks.is_window_visible(window) == 0) return 1;
  if (hooks.find_owner(static_cast<std::int32_t>(pointer_value(window))) !=
      nullptr) {
    return 1;
  }
  if (hooks.probe_tracked(window) != 0U) return 1;

  auto* const cursor = pointer(load_u32(cursor_parameter, 0U));
  if (window == pointer(load_u32(cursor, kWindowOffset))) return 1;
  hooks.attach_window_select_dialog_owner(cursor, nullptr, window);

  const auto allocated = hooks.allocate_dialog_owner_selection_dependencies(kOwnerNodeSize);
  auto* const child = allocated == 0U ? nullptr : hooks.construct_node(
      pointer(allocated));
  store_u32(cursor, kChildOffset, pointer_value(child));
  store_u32(child, kWindowOffset, load_u32(cursor, kWindowOffset));
  store_u32(cursor_parameter, 0U, pointer_value(child));
  return 1;
}

void __fastcall select_dialog_owner(
    void* receiver, void* unused_edx, void* selection, void* window) noexcept {
  (void)unused_edx;
  if (selection == nullptr) return;
  auto& hooks = dependencies;
  store_u32(receiver, kSelectionOffset, pointer_value(selection));

  auto* owner = hooks.find_owner(
      static_cast<std::int32_t>(pointer_value(window)));
  if (owner != nullptr) {
    do {
      window = pointer(hooks.node_window(owner, nullptr));
      owner = hooks.find_owner(
          static_cast<std::int32_t>(pointer_value(window)));
    } while (owner != nullptr);
    hooks.attach_window_select_dialog_owner(receiver, nullptr, window);
    return;
  }

  if (hooks.probe_tracked(window) != 0U) {
    hooks.attach_window_select_dialog_owner(receiver, nullptr, window);
    return;
  }

  void* cursor = receiver;
  const auto thread = hooks.get_thread_process_id(window, nullptr);
  (void)hooks.enumerate_thread_windows(
      thread, &enumerate_dialog_owner_window, &cursor);

  void* top_level = window;
  while (hooks.get_parent(top_level) != nullptr) {
    top_level = hooks.get_parent(top_level);
  }
  hooks.attach_window_select_dialog_owner(cursor, nullptr, top_level);
}

}  // namespace caocao::native
