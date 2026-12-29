#include <caocao/native/sequence_runtime.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_command_dispatch.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <ddeml.h>

namespace caocao::native {
namespace {

constexpr std::array<std::uint8_t, 4> kSequenceMagic = {'E', 'E', 'X', 0};
constexpr std::uint32_t kSequenceHeaderSize = 6U;
constexpr std::uint32_t kEmptySequenceSize = 0x10U;
constexpr std::uint32_t kDdeExecutionType = 0x4050U;
constexpr std::uintptr_t kNativeDdeConversation = 0x00492F88U;

void*& dde_conversation_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeDdeConversation);
  }
  static void* fallback = nullptr;
  return fallback;
}

std::uint16_t load_u16(const void* address) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u16(void* object, std::size_t offset, std::uint16_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_pointer(void* object, std::size_t offset,
                   const void* value) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(value);
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &address,
              sizeof(address));
}

void __cdecl default_free_block(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

std::uint32_t __fastcall default_virtual_8(void* object, void*) noexcept {
  return dispatch_sequence_command(object);
}

std::uint32_t __fastcall default_virtual_c(void* object, void*) noexcept {
  (void)object;
  return 0U;
}

std::uint32_t __fastcall default_virtual_10(void* object, void*) noexcept {
  // Both recovered sequence vtables (0x00486610 and 0x00486628) install the
  // same method at offset 0x10, native 0x00418C00. Dispatch it through the
  // recovered packed-word reader instead of entering the protected image.
  return read_first_packed_word(object, nullptr);
}

std::uint8_t __cdecl default_count_area(
    std::uint32_t selector, std::uint32_t filter,
    std::uint32_t x_begin, std::uint32_t y_begin,
    std::uint32_t x_end, std::uint32_t y_end) noexcept {
  return count_sequence_area(
      nullptr, nullptr, selector, filter, x_begin, y_begin, x_end, y_end);
}

std::uint32_t __cdecl default_dde_available() noexcept {
  return dde_conversation_storage() == nullptr ? 0U : 1U;
}

void __cdecl default_dde_send(const char* payload) noexcept {
  (void)DdeClientTransaction(
      reinterpret_cast<LPBYTE>(const_cast<char*>(payload)),
      static_cast<DWORD>(lstrlenA(payload) + 1),
      static_cast<HCONV>(dde_conversation_storage()), nullptr, 0,
      kDdeExecutionType, 0xffffffffU, nullptr);
}

SequenceRuntimeDependencies dependencies = {
    &default_free_block,
    &default_virtual_8,
    &default_virtual_10,
    &default_virtual_c,
    &default_count_area,
    &default_dde_available,
    &default_dde_send,
};

}  // namespace

SequenceRuntimeDependencies& sequence_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_runtime_dependencies() noexcept {
  dependencies = {
      &default_free_block,
      &default_virtual_8,
      &default_virtual_10,
      &default_virtual_c,
      &default_count_area,
      &default_dde_available,
      &default_dde_send,
  };
}

void set_sequence_dde_conversation(void* conversation) noexcept {
  dde_conversation_storage() = conversation;
}

void* sequence_dde_conversation() noexcept {
  return dde_conversation_storage();
}

std::uint32_t __fastcall reload_sequence_entries(
    void* object, void*) noexcept {
  static const bool sequence_entry_trace_requested = []() noexcept {
    char value[2]{};
    return ::GetEnvironmentVariableA(
               "CAOCAO_TRACE_SEQUENCE_ENTRIES", value,
               sizeof(value)) != 0U;
  }();
  const auto sequence_entry_trace_enabled = [&]() noexcept {
    return sequence_entry_trace_requested &&
        readable_runtime_trace_enabled();
  };

  if (static_cast<std::uint16_t>(load_u32(object, 0x10U)) != 0xffffU) {
    if (dependencies.invoke_virtual_c(object, nullptr) != 0U) return 0U;
    store_u16(object, 0x10U, 0xffffU);
    return 1U;
  }

  if (field_u32_reload_sequence_entries_slot_1(object) == 0U) return 0U;
  if (field_u32_reload_sequence_entries_slot_2(object) != 0U) return 0U;

  reset_nested_u32_cursor(object, nullptr);
  const auto count = static_cast<std::uint32_t>(
      consume_packed_word(object, nullptr));
  store_u32(object, 0x24U, count);
  if (readable_runtime_trace_enabled()) {
    static std::uint32_t previous_count = 0xffffffffU;
    static unsigned long reload_count = 0UL;
    if (count != previous_count) {
      std::fprintf(stderr, "sequence-entry-count count=%lu\n",
                   static_cast<unsigned long>(count));
      previous_count = count;
    }
    if (++reload_count % 64UL == 0UL) {
      std::fprintf(stderr, "sequence-entry-batch count=64\n");
    }
    if (sequence_entry_trace_enabled()) {
      std::fprintf(
          stderr,
          "sequence-entries-enter count=%lu entry=%lu cursor=%lu "
          "active=%lu stream=%08lx\n",
          static_cast<unsigned long>(count),
          static_cast<unsigned long>(load_u32(object, 0x04U)),
          static_cast<unsigned long>(load_u32(object, 0x08U)),
          static_cast<unsigned long>(load_u32(object, 0x28U)),
          static_cast<unsigned long>(load_u32(object, 0x0cU)));
      std::fflush(stderr);
    }
  }

  std::array<std::uint32_t, 5> result{};
  (void)initialize_fields_initialize_control_window(result.data());
  // FUN_004100a1 keeps this flag across every entry.  Resetting it per entry
  // accepts the whole sequence when only the final entry followed the
  // unambiguous path, which can leave object+0x04 pointing at the wrong entry.
  bool all_states_are_one = true;
  for (std::uint32_t index = 0; index < count; ++index) {
    read_sequence_words(object, nullptr,
                               static_cast<std::int32_t>(index));
    if (load_u32(object, 0x34U) != 0U) {
      (void)consume_packed_word(object, nullptr);
    }
    (void)consume_packed_word(object, nullptr);

    std::uint32_t state = 0;
    do {
      state = dependencies.invoke_virtual_8(object, nullptr);
      if (state == 0U || state == 1U) {
        all_states_are_one = all_states_are_one && state == 1U;
      }
    } while (state != 3U);

    if (all_states_are_one) {
      copy_u32_5_to(object, result.data());
    }
  }

  if (static_cast<std::int32_t>(result[0]) < 0 ||
      static_cast<std::int32_t>(result[1]) < 0) {
    if (sequence_entry_trace_enabled()) {
      std::fprintf(stderr,
                   "sequence-entries-leave result=0 entry=%lu cursor=%lu "
                   "active=%lu\n",
                   static_cast<unsigned long>(load_u32(object, 0x04U)),
                   static_cast<unsigned long>(load_u32(object, 0x08U)),
                   static_cast<unsigned long>(load_u32(object, 0x28U)));
      std::fflush(stderr);
    }
    return 0U;
  }
  copy_u32_5_from(object, result.data());
  if (sequence_entry_trace_enabled()) {
    std::fprintf(stderr,
                 "sequence-entries-leave result=1 entry=%lu cursor=%lu "
                 "active=%lu\n",
                 static_cast<unsigned long>(load_u32(object, 0x04U)),
                 static_cast<unsigned long>(load_u32(object, 0x08U)),
                 static_cast<unsigned long>(load_u32(object, 0x28U)));
    std::fflush(stderr);
  }
  return 1U;
}

std::uint32_t __fastcall load_sequence_record(
    void* object, void*, const std::uint8_t* record) noexcept {
  const auto old_store = load_u32(object, 0x20U);
  if (old_store != 0U) dependencies.free_block(old_store);
  store_u32(object, 0x34U, 0U);

  if (std::memcmp(record, kSequenceMagic.data(), kSequenceMagic.size()) != 0) {
    return 0U;
  }

  const auto version = static_cast<std::uint32_t>(record[4]);
  const auto mode = static_cast<std::uint32_t>(record[5]);
  if (version > 1U) return 0U;
  if (version == 1U && mode > 2U) return 0U;

  store_u32(object, 0x30U, kSequenceHeaderSize);
  if (version < 2U && mode == 0U) {
    store_u32(object, 0x30U, kEmptySequenceSize);
  } else {
    auto* cursor = const_cast<std::uint8_t*>(record + kSequenceHeaderSize);
    for (;;) {
      const auto notification = load_u16(cursor);
      auto* payload = cursor + 4U;
      cursor = payload + load_u16(cursor + 2U);
      if (notification == 0U) break;
      if (notification == 1U) {
        if (dependencies.dde_available() != 0U) {
          dependencies.dde_send(reinterpret_cast<const char*>(payload));
        }
        store_u32(object, 0x34U, 1U);
      }
    }
    store_u32(object, 0x30U,
              static_cast<std::uint32_t>(cursor - record));
  }

  store_pointer(object, 0x20U, record);
  const auto nested = nested_indexed_u32(object);
  store_pointer(object, 0x0cU,
                record + nested + load_u32(object, 0x08U));
  store_u32(object, 0x28U, 1U);
  return 1U;
}

std::uint32_t __fastcall advance_sequence_frame(
    void* object, void*, std::int32_t entry_index) noexcept {
  bool single_path = true;
  bool delayed_path = false;
  bool terminal_path = false;
  std::int32_t state = 1;
  bool read_first =
      static_cast<std::int32_t>(load_u32(object, 0x14U)) <= entry_index;
  bool decode_step = !read_first;
  if (read_first) store_u32(object, 0x14U, 0xffffffffU);

  for (;;) {
    if (read_first) {
      read_first = false;
      if (load_u32(object, 0x34U) != 0U) {
        (void)consume_packed_word(object, nullptr);
      }
      const auto virtual_word = static_cast<std::uint16_t>(
          dependencies.invoke_virtual_10(object, nullptr));
      state = static_cast<std::int32_t>(
          dependencies.invoke_virtual_8(object, nullptr));
      switch (static_cast<std::uint32_t>(state)) {
        case 0:
        case 1:
        case 3:
          break;
        case 2:
          store_u16(object, 0x10U, virtual_word);
          store_u32(object, 0x14U,
                    static_cast<std::uint32_t>(entry_index));
          return 2U;
        case 4: {
          const auto nested_state = static_cast<std::int32_t>(
              dependencies.invoke_virtual_8(object, nullptr));
          state = nested_state;
          if (nested_state == 0) {
            single_path = false;
          } else if (nested_state == 1) {
            single_path = true;
          } else if (nested_state == 5) {
            return 1U;
          }
          decode_step = true;
          break;
        }
        case 5:
          return 1U;
        case 7:
          delayed_path = true;
          break;
        case 8:
          return 5U;
        case 9:
          terminal_path = true;
          break;
        default:
          return 1U;
      }
    }

    if (decode_step) {
      decode_step = false;
      const auto terminal_scan =
          ((state == 6 && !single_path) || state == 1) ? 1U : 0U;
      const auto result = read_sequence_state(
          object, nullptr, terminal_scan, entry_index + 1);
      switch (result) {
        case 0: break;
        case 1: return 1U;
        case 2: return 2U;
        case 3: return 3U;
        case 4: return 4U;
        case 5: return 5U;
        default: return 1U;
      }
    } else if (state != 3) {
      read_first = true;
      continue;
    }

    if (state != 3) {
      read_first = true;
      continue;
    }
    if (delayed_path ||
        (entry_index == 0 && load_u32(object, 0x24U) == 1U)) {
      store_u32(object, 0x04U, load_u32(object, 0x04U) + 1U);
      store_u32(object, 0x08U, 0U);
      const auto count = nested_word_count(object);
      if (load_u32(object, 0x04U) >= count) {
        store_u32(object, 0x28U, 0U);
        return 4U;
      }
      return 3U;
    }

    const auto count = nested_word_count(object);
    if (load_u32(object, 0x04U) >= count) {
      store_u32(object, 0x28U, 0U);
      return 4U;
    }
    if (terminal_path) {
      store_u32(object, 0x28U, 0U);
      return 4U;
    }
    return 0U;
  }
}

std::uint32_t __fastcall read_sequence_state(
    void* object, void*, std::uint32_t terminal_scan,
    std::int32_t entry_index) noexcept {
  if (load_u32(object, 0x28U) == 0U) return 4U;

  if (static_cast<std::int32_t>(load_u32(object, 0x14U)) < 0) {
    if (entry_index == 0) store_u32(object, 0x2cU, 1U);
    const auto word = consume_packed_word(object, nullptr);
    if (terminal_scan == 0U) {
      add_to_u32_pair(object, word);
      if (entry_index == 0) store_u32(object, 0x2cU, 0U);
      return 0U;
    }
  }

  const auto result = advance_sequence_frame(object, nullptr,
                                                     entry_index);
  if (result != 2U && entry_index == 0) store_u32(object, 0x2cU, 0U);
  return result;
}

std::uint32_t __cdecl compare_sequence_dword(
    void* const packed_command) noexcept {
  const auto right = select_packed_value(
      packed_command, nullptr, 4U);
  if (right == 0x80000000U) return 5U;

  const auto comparison = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 0x24U));
  if (comparison == 0x8000U) return 5U;

  const auto left = static_cast<std::uint32_t>(
      fixed_condition_state()[0x02]) + 1U;
  if (comparison == 0U) {
    return static_cast<std::int32_t>(left) >=
                   static_cast<std::int32_t>(right)
               ? 1U
               : 0U;
  }
  if (comparison == 1U) {
    return static_cast<std::int32_t>(left) <
                   static_cast<std::int32_t>(right)
               ? 1U
               : 0U;
  }
  return left == right ? 1U : 0U;
}

std::uint32_t __cdecl compare_sequence_unit_attribute(
    void* const packed_command) noexcept {
  auto index = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 2U));
  if (index == 0x8000U) return 5U;

  const auto attribute = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 0x23U));
  if (attribute == 0x8000U) return 5U;

  const auto right = select_packed_value(
      packed_command, nullptr, 4U);
  if (right == 0x80000000U) return 5U;

  const auto comparison = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 0x24U));
  if (comparison == 0x8000U) return 5U;

  if (configuration_byte_is_three() && index >= 0x400U &&
      index <= 0x402U) {
    std::size_t global_size = 0;
    auto* const identity_holder = differential_global_object_dispatch_action_command(
        global_size);
    if (identity_holder != nullptr && global_size >= sizeof(std::uint32_t)) {
      index = static_cast<std::uint16_t>(
          validate_unit_identity_in_first_field(
              identity_holder, nullptr));
    }
  }

  if (index == 0xffffU || index > 0x200U) return 0U;

  std::uint32_t value = 0;
  if (attribute <= 6U) {
    auto* const record = differential_action_record(index);
    if (record == nullptr) return 0U;
    value = selector_byte_or_word(record, attribute);
  } else {
    auto* const action = differential_action_record(index);
    if (action == nullptr) return 0U;
    const auto unit = find_unit_index_by_action_identity(
        reinterpret_cast<const std::uint16_t*>(action), nullptr);
    if (unit == 0xffU) return 0U;
    const auto* const record = differential_unit_record(unit);
    if (record == nullptr) return 0U;
    value = field_u32_default_attack_value(record);
  }

  if (comparison == 0U) return value >= right ? 1U : 0U;
  if (comparison == 1U) return value < right ? 1U : 0U;
  return value == right ? 1U : 0U;
}

std::uint8_t __fastcall count_sequence_area(
    void*, void*, std::uint32_t selector, std::uint32_t filter,
    std::uint32_t x_begin, std::uint32_t y_begin,
    std::uint32_t x_end, std::uint32_t y_end) noexcept {
  const auto is_match = [selector](std::uint8_t unit_class) noexcept {
    switch (selector & 0xffU) {
      case 0:
      case 1:
      case 2:
      case 3:
        return static_cast<std::uint8_t>(selector & 0xffU) == unit_class;
      case 4: return unit_class == 0U || unit_class == 1U;
      case 5: return unit_class == 2U || unit_class == 3U;
      case 6: return true;
      default: return false;
    }
  };
  const auto count_unit = [&is_match](std::uint8_t unit) noexcept {
    if (unit == 0xffU) return std::uint8_t{0};
    const auto* const record = differential_unit_record(unit);
    if (record == nullptr || configuration_byte_0c(record) != 2U) {
      return std::uint8_t{0};
    }
    return static_cast<std::uint8_t>(
        is_match(byte_if_at_most_three(record)));
  };

  std::uint8_t count = 0;
  if ((filter & 0xffU) == 1U) {
    auto y = static_cast<std::uint8_t>(y_begin);
    for (;;) {
      auto x = static_cast<std::uint8_t>(x_begin);
      for (;;) {
        const std::uint8_t coordinates[2] = {x, y};
        count = static_cast<std::uint8_t>(
            count + count_unit(action_occupant_at_tile(coordinates)));
        if (x == static_cast<std::uint8_t>(x_end)) break;
        ++x;
      }
      if (y == static_cast<std::uint8_t>(y_end)) break;
      ++y;
    }
  } else {
    for (std::uint8_t unit = 0; unit < 0x73U; ++unit) {
      count = static_cast<std::uint8_t>(count + count_unit(unit));
    }
  }
  return count;
}

std::uint16_t* __fastcall select_configured_unit_name(
    void*, void*, std::uint16_t* output,
    std::uint32_t zero_uses_third_team_first) noexcept {
  output[0] = 0;
  output[1] = 0;

  const auto find_in_range = [output](std::uint32_t begin,
                                      std::uint32_t end) noexcept {
    for (std::uint32_t index = begin; index < end; ++index) {
      const auto* const record = differential_unit_record(index);
      if (record == nullptr || configuration_byte_0c(record) != 2U) continue;
      std::memcpy(output, record + 6U, sizeof(*output));
      return true;
    }
    return false;
  };

  if (!find_in_range(0U, 0x0fU)) {
    if (zero_uses_third_team_first == 0U) {
      if (find_in_range(0x23U, 0x73U)) return output;
      (void)find_in_range(0x0fU, 0x23U);
    } else {
      if (find_in_range(0x0fU, 0x23U)) return output;
      (void)find_in_range(0x23U, 0x73U);
    }
  }
  return output;
}

std::uint32_t __cdecl compare_sequence_area_count(
    void* const packed_command) noexcept {
  auto selector = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 3U));
  if (selector == 0x8000U) return 5U;

  const auto right = select_packed_value(
      packed_command, nullptr, 4U);
  if (right == 0x80000000U) return 5U;

  const auto comparison = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 0x24U));
  if (comparison == 0x8000U) return 5U;

  auto filter = static_cast<std::uint16_t>(
      select_packed_value(packed_command, nullptr, 0x3fU));
  if (filter == 0x8000U) return 5U;

  const auto x_begin = select_packed_value(
      packed_command, nullptr, 4U);
  if (x_begin == 0x80000000U) return 5U;
  const auto y_begin = select_packed_value(
      packed_command, nullptr, 4U);
  if (y_begin == 0x80000000U) return 5U;
  const auto x_end = select_packed_value(
      packed_command, nullptr, 4U);
  if (x_end == 0x80000000U) return 5U;
  const auto y_end = select_packed_value(
      packed_command, nullptr, 4U);
  if (y_end == 0x80000000U) return 5U;

  if (selector == 0xffffU) selector = 6U;
  if (filter == 0xffffU) filter = 0U;
  const auto count = dependencies.count_area(
      selector, filter, x_begin, y_begin, x_end, y_end);

  if (comparison == 0U) return count >= right ? 1U : 0U;
  if (comparison == 1U) return count < right ? 1U : 0U;
  return count == right ? 1U : 0U;
}

}  // namespace caocao::native
