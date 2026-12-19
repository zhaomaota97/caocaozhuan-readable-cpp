#include <caocao/native/dialog_session.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kObjectSlot4b5e84 = 0x004b5e84U;
constexpr std::uintptr_t kValues4b5e08 = 0x004b5e08U;
constexpr std::uintptr_t kSecondary4b5e44 = 0x004b5e44U;
constexpr std::uintptr_t kDialogProcedure45e87d = 0x0045e87dU;
constexpr std::uintptr_t kErrorCaption48e488 = 0x0048e488U;
constexpr std::uintptr_t kErrorText48e498 = 0x0048e498U;
constexpr std::size_t kValueCount = 0x1fU;
constexpr std::size_t kCommandCount = 0x0fU;

void* __fastcall default_construct(void* object) noexcept {
  return object;
}

void __fastcall default_initialize(void*, void*, void*, std::uint32_t,
                                   std::int32_t) noexcept {}

void* __fastcall default_destroy(void* object, void*, std::uint32_t) noexcept {
  return object;
}

int __stdcall default_message_box(void* parent, const char* text,
                                  const char* caption,
                                  std::uint32_t type) noexcept {
  return ::MessageBoxA(static_cast<HWND>(parent), text, caption, type);
}

std::uint8_t __fastcall default_read_indexed_byte(
    const void* object, void*, std::uint32_t index) noexcept {
  return indexed_byte_45f790(object, index);
}

std::uint32_t __fastcall default_resolve_indexed_value(
    const void* object, void*, std::uint32_t index) noexcept {
  return u32_from_object_pointer_45f830(object, index);
}

DialogSessionDependencies current_dependencies = {
    &exchange_global_4bcc48,
    &allocate_heap_block_480fe0,
    &default_construct,
    &default_initialize,
    &default_read_indexed_byte,
    &default_resolve_indexed_value,
    &default_destroy,
    &default_message_box,
    reinterpret_cast<void**>(kObjectSlot4b5e84),
    reinterpret_cast<std::uint32_t*>(kValues4b5e08),
    reinterpret_cast<std::uint32_t*>(kSecondary4b5e44),
};

}  // namespace

DialogSessionDependencies& dialog_session_dependencies() noexcept {
  return current_dependencies;
}

void reset_dialog_session_dependencies() noexcept {
  current_dependencies = {
      &exchange_global_4bcc48,
      &allocate_heap_block_480fe0,
      &default_construct,
      &default_initialize,
      &default_read_indexed_byte,
      &default_resolve_indexed_value,
      &default_destroy,
      &default_message_box,
      reinterpret_cast<void**>(kObjectSlot4b5e84),
      reinterpret_cast<std::uint32_t*>(kValues4b5e08),
      reinterpret_cast<std::uint32_t*>(kSecondary4b5e44),
  };
}

void* __cdecl run_game_session_dialog_45e6b3(
    void* units, std::uint32_t active_count, std::int32_t limit) noexcept {
  auto& dependencies = current_dependencies;

  const auto previous_global = dependencies.exchange_global(0);
  const auto allocation = dependencies.allocate(0x214U);
  void* object = nullptr;
  if (allocation != 0) {
    object = dependencies.construct(reinterpret_cast<void*>(allocation));
  }
  *dependencies.object_slot = object;
  dependencies.exchange_global(previous_global);

  if (object == nullptr) {
    dependencies.message_box(
        dialog_parent(),
        reinterpret_cast<const char*>(kErrorText48e498),
        reinterpret_cast<const char*>(kErrorCaption48e488), 0x30U);
    return nullptr;
  }

  std::fill_n(dependencies.values, kValueCount, 0U);
  dependencies.initialize(object, nullptr, units, active_count, limit);

  const auto dialog_entry = dialog_box_param_a_entry();
  if (dialog_entry != nullptr) {
    dialog_entry(dialog_instance(), reinterpret_cast<const char*>(0xecU),
                 dialog_parent(),
                 reinterpret_cast<void*>(kDialogProcedure45e87d), 0);
  }

  for (std::uint32_t index = 0; index < kCommandCount; ++index) {
    const auto selected = dependencies.read_indexed_byte(object, nullptr, index);
    if (selected == 0xffU) {
      dependencies.values[index] = 0;
    } else {
      dependencies.values[index] =
          dependencies.resolve_indexed_value(object, nullptr, selected);
    }
  }
  *dependencies.secondary_state = 0;
  static_cast<void>(dependencies.destroy(object, nullptr, 1U));
  return dependencies.values;
}

}  // namespace caocao::native
