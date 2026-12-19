#include <caocao/native/dialog_session.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <cstring>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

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

constexpr std::array<std::size_t, 4> kBufferOffsets = {
    0x38U, 0x4cU, 0x60U, 0x74U};
constexpr std::array<std::size_t, 4> kBufferSizes = {
    0x10e00U, 0x1a400U, 0x08700U, 0x0ec4U};
constexpr std::array<std::uintptr_t, 4> kBufferErrorMessages = {
    0x0048e3b8U, 0x0048e3e0U, 0x0048e408U, 0x0048e430U};
constexpr std::array<std::size_t, 8> kRenderBlockOffsets = {
    0x114U, 0x134U, 0x154U, 0x174U,
    0x194U, 0x1b4U, 0x1d4U, 0x1f4U};

void* __fastcall default_initialize_object(void* object) noexcept {
  return initialize_byte_10_42b520(object);
}

void* __fastcall default_initialize_render_block(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept {
  return initialize_render_block_4613f3(
      block, unused_edx, first, second, third, count);
}

std::uint32_t __fastcall default_allocate_holder(
    void* holder, void* unused_edx, std::uint32_t size,
    std::uint8_t flags) noexcept {
  return allocate_memory_holder_47f975(
      holder, unused_edx, size, flags);
}

void __fastcall default_release_holder(void* holder) noexcept {
  release_memory_holder_47f9b6(holder);
}

void __fastcall default_clear_images(void* object) noexcept {
  clear_command_images_45c01b(object);
}

void __cdecl default_free_block(std::uint32_t block) noexcept {
  free_heap_block_481020(block);
}

void __cdecl pending_allocation_error_42b540(
    const char* message) noexcept {
  static_cast<void>(message);
}

void __fastcall default_initialize(void*, void*, void*, std::uint32_t,
                                   std::int32_t) noexcept {}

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
    &construct_game_session_45be6d,
    &default_initialize,
    &default_read_indexed_byte,
    &default_resolve_indexed_value,
    &destroy_game_session_45f680,
    &default_message_box,
    reinterpret_cast<void**>(kObjectSlot4b5e84),
    reinterpret_cast<std::uint32_t*>(kValues4b5e08),
    reinterpret_cast<std::uint32_t*>(kSecondary4b5e44),
};

DialogSessionConstructorDependencies current_constructor_dependencies = {
    &default_initialize_object,
    &default_initialize_render_block,
    &default_allocate_holder,
    &pending_allocation_error_42b540,
};

DialogSessionClearDependencies current_clear_dependencies = {
    &default_release_holder,
};

DialogSessionDestroyDependencies current_destroy_dependencies = {
    &default_clear_images,
    &default_free_block,
};

}  // namespace

void* __fastcall initialize_render_block_4613f3(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  (void)initialize_three_461448(block, first, second, third);
  auto* const fields = static_cast<std::uint8_t*>(block);
  std::memcpy(fields + 0x0c, &count, sizeof(count));
  constexpr std::uint32_t constant_10 = 0x80U;
  constexpr std::uint32_t constant_14 = 0x02ff00ffU;
  constexpr std::uint32_t constant_18 = 0U;
  constexpr std::uint32_t constant_1c = 0x02ffff00U;
  std::memcpy(fields + 0x10, &constant_10, sizeof(constant_10));
  std::memcpy(fields + 0x14, &constant_14, sizeof(constant_14));
  std::memcpy(fields + 0x18, &constant_18, sizeof(constant_18));
  std::memcpy(fields + 0x1c, &constant_1c, sizeof(constant_1c));
  return block;
}

void* __fastcall construct_game_session_45be6d(void* object) noexcept {
  auto& dependencies = current_constructor_dependencies;
  auto* const base = static_cast<std::uint8_t*>(object);

  for (const auto offset : kBufferOffsets) {
    (void)dependencies.initialize_object(base + offset);
  }
  for (const auto offset : kRenderBlockOffsets) {
    (void)dependencies.initialize_render_block(
        base + offset, nullptr, 0U, 0U, 0U, 0x26U);
  }

  constexpr std::uint32_t zero = 0U;
  constexpr std::uint8_t ff = 0xffU;
  std::memcpy(base + 0x00, &zero, sizeof(zero));
  std::memcpy(base + 0x08, &ff, sizeof(ff));
  std::memcpy(base + 0x09, &ff, sizeof(ff));
  std::memcpy(base + 0x04, &zero, sizeof(zero));
  std::memcpy(base + 0x88, &zero, sizeof(zero));
  std::memcpy(base + 0x104, &ff, sizeof(ff));

  for (std::size_t index = 0; index < kBufferOffsets.size(); ++index) {
    const auto offset = kBufferOffsets[index];
    if (dependencies.allocate_holder(
            base + offset, nullptr, kBufferSizes[index], 1U) == 0U) {
      dependencies.report_allocation_error(
          reinterpret_cast<const char*>(kBufferErrorMessages[index]));
    }
  }
  return object;
}

void __fastcall clear_command_images_45c01b(void* object) noexcept {
  auto& dependencies = current_clear_dependencies;
  auto* const base = static_cast<std::uint8_t*>(object);
  constexpr std::array<std::size_t, 4> offsets = {
      0x38U, 0x4cU, 0x60U, 0x74U};
  for (const auto offset : offsets) {
    dependencies.release_holder(base + offset);
  }
}

void* __fastcall destroy_game_session_45f680(
    void* object, void*, std::uint32_t flags) noexcept {
  auto& dependencies = current_destroy_dependencies;
  dependencies.clear_images(object);
  if ((flags & 1U) != 0U) {
    dependencies.free_block(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object)));
  }
  return object;
}

DialogSessionDependencies& dialog_session_dependencies() noexcept {
  return current_dependencies;
}

void reset_dialog_session_dependencies() noexcept {
  current_dependencies = {
      &exchange_global_4bcc48,
      &allocate_heap_block_480fe0,
      &construct_game_session_45be6d,
      &default_initialize,
      &default_read_indexed_byte,
      &default_resolve_indexed_value,
      &destroy_game_session_45f680,
      &default_message_box,
      reinterpret_cast<void**>(kObjectSlot4b5e84),
      reinterpret_cast<std::uint32_t*>(kValues4b5e08),
      reinterpret_cast<std::uint32_t*>(kSecondary4b5e44),
  };
}

DialogSessionConstructorDependencies&
dialog_session_constructor_dependencies() noexcept {
  return current_constructor_dependencies;
}

void reset_dialog_session_constructor_dependencies() noexcept {
  current_constructor_dependencies = {
      &default_initialize_object,
      &default_initialize_render_block,
      &default_allocate_holder,
      &pending_allocation_error_42b540,
  };
}

DialogSessionClearDependencies& dialog_session_clear_dependencies() noexcept {
  return current_clear_dependencies;
}

void reset_dialog_session_clear_dependencies() noexcept {
  current_clear_dependencies = {
      &default_release_holder,
  };
}

DialogSessionDestroyDependencies& dialog_session_destroy_dependencies() noexcept {
  return current_destroy_dependencies;
}

void reset_dialog_session_destroy_dependencies() noexcept {
  current_destroy_dependencies = {
      &default_clear_images,
      &default_free_block,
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
