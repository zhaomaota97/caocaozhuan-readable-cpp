#include <caocao/native/dialog_owner_chain.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_object.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kDialogOwnerClassName = 0x00486A98U;
constexpr std::int32_t kWindowStyleIndex = -0x10;
constexpr std::uint32_t kParentWindowStyle = 0x40000000U;

std::uint32_t load_u32(const void* base, std::size_t offset) noexcept;
void* pointer(std::uint32_t value) noexcept;

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

std::uint32_t __fastcall system_lookup_tracker(
    void* map, void*, std::int32_t window,
    std::uint32_t* value) noexcept {
  return lookup_linked_list_value_462650(
      pointer(load_u32(map, 0)), static_cast<std::uint32_t>(window), value);
}

constexpr DialogOwnerChainDependencies kDefaultDependencies = {
    &system_get_window_long,
    &system_get_parent,
    &system_lookup_tracker,
    &find_dialog_owner_46e7e6,
};

DialogOwnerChainDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* base, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

}  // namespace

DialogOwnerChainDependencies& dialog_owner_chain_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_owner_chain_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl resolve_tracked_dialog_462904(
    std::int32_t window) noexcept {
  std::uint32_t value = 0;
  auto& hooks = dialog_owner_chain_dependencies();
  const auto map = pointer(native_window_tracker_map_4b68cc());
  const auto found = hooks.lookup_tracker(
      map, nullptr, window, &value);
  return found == 0U ? 0U : value;
}

void* __cdecl find_dialog_owner_46e7e6(std::int32_t window) noexcept {
  auto owner = pointer(resolve_tracked_dialog_462904(window));
  if (owner == nullptr) return nullptr;

  const auto vtable = pointer(load_u32(owner, 0));
  using ClassNameEntry = const void* (__fastcall*)(void*) noexcept;
  const auto class_name = reinterpret_cast<ClassNameEntry>(
      static_cast<std::uintptr_t>(load_u32(vtable, 0x0C)));
  if (class_name(owner) != pointer(kDialogOwnerClassName)) owner = nullptr;
  return owner;
}

std::uint32_t __cdecl is_not_dialog_owner_47774e(void* window) noexcept {
  auto& hooks = dependencies;
  void* current = window;
  auto style = hooks.get_window_long(current, kWindowStyleIndex);
  while ((static_cast<std::uint32_t>(style) & kParentWindowStyle) ==
         kParentWindowStyle) {
    current = hooks.get_parent(current);
    style = hooks.get_window_long(current, kWindowStyleIndex);
  }
  return dialog_owner_chain_dependencies().find_owner(
             static_cast<std::int32_t>(
                 reinterpret_cast<std::uintptr_t>(current))) == nullptr
             ? 1U
             : 0U;
}

}  // namespace caocao::native
