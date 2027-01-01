#include <caocao/native/dialog_session.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <cstring>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_procedure.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kObjectSlot = 0x004b5e84U;
constexpr std::uintptr_t kValues = 0x004b5e08U;
constexpr std::uintptr_t kSecondary = 0x004b5e44U;
constexpr std::uintptr_t kNativeActiveOrderMode = 0x0048E3A8U;
constexpr std::uintptr_t kErrorCaption = 0x0048e488U;
constexpr std::uintptr_t kErrorText = 0x0048e498U;
constexpr std::size_t kValueCount = 0x1fU;
constexpr std::size_t kCommandCount = 0x0fU;
constexpr std::array<std::uint8_t, 0x1b> kActionRankTable = {
    25U, 0U, 18U, 13U, 3U, 4U, 1U, 2U, 7U,
    15U, 14U, 6U, 12U, 16U, 17U, 5U, 11U, 8U,
    10U, 9U, 19U, 20U, 23U, 24U, 21U, 22U, 26U,
};

const std::uint8_t* session_context_record(
    std::uint32_t context, std::uint32_t index) noexcept {
  std::uint32_t pointer = 0;
  const auto offset = static_cast<std::uintptr_t>(context) +
      (index & 0xffU) * sizeof(pointer);
  std::memcpy(&pointer, reinterpret_cast<const void*>(offset), sizeof(pointer));
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(pointer));
}

int signed_dword(std::uint32_t value) noexcept {
  int result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

constexpr std::array<std::uint32_t, 4> kBufferOffsets = {
    0x38U, 0x4cU, 0x60U, 0x74U};
constexpr std::array<std::uint32_t, 4> kBufferSizes = {
    0x10e00U, 0x1a400U, 0x08700U, 0x0ec4U};
constexpr std::array<std::uintptr_t, 4> kBufferErrorMessages = {
    0x0048e3b8U, 0x0048e3e0U, 0x0048e408U, 0x0048e430U};
constexpr std::array<std::size_t, 8> kRenderBlockOffsets = {
    0x114U, 0x134U, 0x154U, 0x174U,
    0x194U, 0x1b4U, 0x1d4U, 0x1f4U};

void* __fastcall default_initialize_object(void* object) noexcept {
  return initialize_byte_10(object);
}

void* __fastcall default_initialize_render_block(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept {
  return initialize_render_block_default_initialize_block(
      block, unused_edx, first, second, third, count);
}

std::uint32_t __fastcall default_allocate_holder(
    void* holder, void* unused_edx, std::uint32_t size,
    std::uint8_t flags) noexcept {
  return allocate_memory_holder(
      holder, unused_edx, size, flags);
}

void __fastcall default_release_holder(void* holder) noexcept {
  release_memory_holder(holder);
}

void __fastcall default_clear_images(void* object) noexcept {
  clear_command_images(object);
}

void __cdecl default_free_block(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

void __cdecl pending_sort_bytes(
    void* bytes, std::uint32_t count,
    DialogSessionByteComparatorEntry compare, std::uint32_t direction,
    std::uint32_t context) noexcept {
  static_cast<void>(bytes);
  static_cast<void>(count);
  static_cast<void>(compare);
  static_cast<void>(direction);
  static_cast<void>(context);
}

void __cdecl pending_allocation_error(
    const char* message) noexcept {
  static_cast<void>(message);
}

void __fastcall default_initialize(
    void* object, void*, void* units,
    std::uint32_t active_count, std::int32_t limit) noexcept {
  initialize_session_images(
      object, nullptr, static_cast<const void* const*>(units), active_count,
      limit);
}

int __stdcall default_message_box(void* parent, const char* text,
                                  const char* caption,
                                  std::uint32_t type) noexcept {
  return ::MessageBoxA(static_cast<HWND>(parent), text, caption, type);
}

std::uint8_t __fastcall default_read_indexed_byte(
    const void* object, void*, std::uint32_t index) noexcept {
  return indexed_byte_default_read_indexed_byte(object, index);
}

std::uint32_t __fastcall default_resolve_indexed_value(
    const void* object, void*, std::uint32_t index) noexcept {
  return u32_from_object_pointer(object, index);
}

DialogSessionDependencies current_dependencies = {
    &exchange_global,
    &allocate_heap_block_default_allocate,
    &construct_game_session,
    &default_initialize,
    &default_read_indexed_byte,
    &default_resolve_indexed_value,
    &destroy_game_session,
    &default_message_box,
    reinterpret_cast<void**>(kObjectSlot),
    reinterpret_cast<std::uint32_t*>(kValues),
    reinterpret_cast<std::uint32_t*>(kSecondary),
};

DialogSessionConstructorDependencies current_constructor_dependencies = {
    &default_initialize_object,
    &default_initialize_render_block,
    &default_allocate_holder,
    &pending_allocation_error,
};

DialogSessionClearDependencies current_clear_dependencies = {
    &default_release_holder,
};

DialogSessionDestroyDependencies current_destroy_dependencies = {
    &default_clear_images,
    &default_free_block,
};

DialogSessionOrderDependencies current_order_dependencies = {
    &pending_sort_bytes,
    &action_stat_default_action_score_slot_1,
    &action_stat_default_action_score_slot_3,
    &action_stat_default_action_score_slot_2,
};
DialogSessionOrderState current_order_state;

}  // namespace

void* __fastcall initialize_render_block_default_initialize_block(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  (void)initialize_three_default_configure_block(block, first, second, third);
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

void* __fastcall construct_game_session(void* object) noexcept {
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

  for (std::uint32_t index = 0; index < kBufferOffsets.size(); ++index) {
    const auto offset = kBufferOffsets[index];
    if (dependencies.allocate_holder(
            base + offset, nullptr, kBufferSizes[index], 1U) == 0U) {
      dependencies.report_allocation_error(
          reinterpret_cast<const char*>(kBufferErrorMessages[index]));
    }
  }
  return object;
}

void __fastcall clear_command_images(void* object) noexcept {
  auto& dependencies = current_clear_dependencies;
  auto* const base = static_cast<std::uint8_t*>(object);
  constexpr std::array<std::size_t, 4> offsets = {
      0x38U, 0x4cU, 0x60U, 0x74U};
  for (const auto offset : offsets) {
    dependencies.release_holder(base + offset);
  }
}

void* __fastcall destroy_game_session(
    void* object, void*, std::uint32_t flags) noexcept {
  auto& dependencies = current_destroy_dependencies;
  dependencies.clear_images(object);
  if ((flags & 1U) != 0U) {
    dependencies.free_block(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object)));
  }
  return object;
}

void __cdecl sort_session_bytes(
    void* bytes, std::uint32_t count,
    DialogSessionByteComparatorEntry compare, std::uint32_t direction,
    std::uint32_t context) noexcept {
  auto* const values = static_cast<std::uint8_t*>(bytes);
  for (std::uint32_t outer = 1; outer < count; ++outer) {
    auto inner = outer;
    while (inner > 0U) {
      const auto result = compare(
          values[inner - 1U], values[inner], context);
      const bool should_swap =
          direction != 0U ? result < 0 : result > 0;
      if (!should_swap) break;
      std::swap(values[inner - 1U], values[inner]);
      --inner;
    }
  }
}

std::uint32_t __fastcall action_rank(
    const void* record, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  const auto rank = static_cast<std::uint8_t>(
      class_from_state(record));
  std::uint8_t index = 0;
  while (index < kActionRankTable.size() && rank != kActionRankTable[index]) {
    ++index;
  }
  const auto product = static_cast<std::uint32_t>(0x1bU - index) * 3U;
  std::uint8_t result = static_cast<std::uint8_t>(product);
  if (bytes[0x2bU] < 0x27U) {
    result = static_cast<std::uint8_t>(result + bytes[0x2bU] % 3U);
  }
  return result;
}

int __cdecl compare_session_mode0(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept {
  const auto left_value = field_u16_compare_session_mode0(
      session_context_record(context, left));
  const auto right_value = field_u16_compare_session_mode0(
      session_context_record(context, right));
  return signed_dword(static_cast<std::uint32_t>(left_value) - right_value);
}

int __cdecl compare_session_mode1(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept {
  const auto left_value = action_rank(
      session_context_record(context, left), nullptr);
  const auto right_value = action_rank(
      session_context_record(context, right), nullptr);
  return signed_dword(right_value - left_value);
}

int __cdecl compare_session_mode2(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept {
  const auto left_value = record_byte_2c(
      session_context_record(context, left));
  const auto right_value = record_byte_2c(
      session_context_record(context, right));
  return signed_dword(static_cast<std::uint32_t>(right_value) - left_value);
}

int __cdecl compare_session_mode3(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept {
  const auto right_value = current_order_dependencies.action_stat_mode3(
      session_context_record(context, right), nullptr);
  const auto left_stat = current_order_dependencies.action_stat_mode3(
      session_context_record(context, left), nullptr);
  return signed_dword(right_value - left_stat);
}

int __cdecl compare_session_mode4(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept {
  const auto right_value = current_order_dependencies.action_stat_mode4(
      session_context_record(context, right), nullptr);
  const auto left_value = current_order_dependencies.action_stat_mode4(
      session_context_record(context, left), nullptr);
  return signed_dword(right_value - left_value);
}

int __cdecl compare_session_mode5(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept {
  const auto right_value = current_order_dependencies.action_stat_mode5(
      session_context_record(context, right), nullptr);
  const auto left_value = current_order_dependencies.action_stat_mode5(
      session_context_record(context, left), nullptr);
  return signed_dword(right_value - left_value);
}

void __fastcall order_session(
    void* object, void*, std::uint32_t mode) noexcept {
  DialogSessionByteComparatorEntry compare = nullptr;
  switch (mode) {
    case 0U:
      compare = &compare_session_mode0;
      break;
    case 1U:
      compare = &compare_session_mode1;
      break;
    case 2U:
      compare = &compare_session_mode2;
      break;
    case 3U:
      compare = &compare_session_mode3;
      break;
    case 4U:
      compare = &compare_session_mode4;
      break;
    case 5U:
      compare = &compare_session_mode5;
      break;
    default:
      break;
  }
  if (compare == nullptr) return;

  const auto* const base = static_cast<const std::uint8_t*>(object);
  std::uint32_t count = 0;
  std::uint32_t context = 0;
  std::memcpy(&count, base + 0x04, sizeof(count));
  std::memcpy(&context, base + 0x00, sizeof(context));
  current_order_dependencies.sort_bytes(
      const_cast<std::uint8_t*>(base + 0x0a), count, compare, 0U, context);
}

void __fastcall refresh_session_order(void* object) noexcept {
  order_session(object, nullptr, dialog_session_active_order_mode());
}

DialogSessionDependencies& dialog_session_dependencies() noexcept {
  return current_dependencies;
}

void reset_dialog_session_dependencies() noexcept {
  current_dependencies = {
      &exchange_global,
      &allocate_heap_block_default_allocate,
      &construct_game_session,
      &default_initialize,
      &default_read_indexed_byte,
      &default_resolve_indexed_value,
      &destroy_game_session,
      &default_message_box,
      reinterpret_cast<void**>(kObjectSlot),
      reinterpret_cast<std::uint32_t*>(kValues),
      reinterpret_cast<std::uint32_t*>(kSecondary),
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
      &pending_allocation_error,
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

DialogSessionOrderDependencies& dialog_session_order_dependencies() noexcept {
  return current_order_dependencies;
}

void reset_dialog_session_order_dependencies() noexcept {
  current_order_dependencies = {
      &pending_sort_bytes,
      &action_stat_default_action_score_slot_1,
      &action_stat_default_action_score_slot_3,
      &action_stat_default_action_score_slot_2,
  };
}

DialogSessionOrderState& dialog_session_order_state() noexcept {
  return current_order_state;
}

std::uint32_t& dialog_session_active_order_mode() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeActiveOrderMode);
  }
  return current_order_state.active_mode;
}

void reset_dialog_session_order_state() noexcept {
  current_order_state = {};
}

void* __cdecl run_game_session_dialog(
    void* units, std::uint32_t active_count, std::int32_t limit) noexcept {
  auto& dependencies = current_dependencies;

  const auto previous_global = dependencies.exchange_global(0);
  const auto allocation = dependencies.allocate(0x214U);
  void* object = nullptr;
  if (allocation != 0) {
    object = dependencies.construct(reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(allocation)));
  }
  *dependencies.object_slot = object;
  dependencies.exchange_global(previous_global);

  if (object == nullptr) {
    dependencies.message_box(
        dialog_parent(),
        reinterpret_cast<const char*>(kErrorText),
        reinterpret_cast<const char*>(kErrorCaption), 0x30U);
    return nullptr;
  }

  std::fill_n(dependencies.values, kValueCount, 0U);
  dependencies.initialize(object, nullptr, units, active_count, limit);

  const auto dialog_entry = dialog_box_param_a_entry();
  if (dialog_entry != nullptr) {
    dialog_entry(dialog_instance(), reinterpret_cast<const char*>(0xecU),
                 dialog_parent(),
                 reinterpret_cast<void*>(&session_dialog_procedure), 0);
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
