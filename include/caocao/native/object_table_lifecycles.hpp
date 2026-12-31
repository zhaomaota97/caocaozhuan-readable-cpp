#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

inline constexpr std::uint32_t kObjectTableStorageBase = 0x004A1140U;
inline constexpr std::size_t kObjectTableStorageSize = 0x0000F618U;

using ObjectTableStorage =
    std::array<std::uint8_t, kObjectTableStorageSize>;
using ObjectTableEventEntry = void (*)(std::uint32_t native_address,
                                       std::uint32_t object_offset) noexcept;
using ObjectTableInvoker = void (__cdecl*)() noexcept;

struct ObjectTableDescriptor {
  std::uint32_t native_base;
  std::uint32_t stride;
  std::int32_t count;
};

struct ObjectTableLifecycle {
  const char* sequence_address;
  ObjectTableDescriptor table;
  ObjectTableInvoker initialize;
  ObjectTableInvoker destroy;
  ObjectTableInvoker initialize_and_register;
};

ObjectTableStorage& object_table_storage() noexcept;
void* object_table_pointer(std::uintptr_t native_address) noexcept;
ObjectTableEventEntry& object_table_event_entry() noexcept;
void reset_object_table_event_entry() noexcept;

void seed_differential_object_table_storage(
    std::uint32_t function_address) noexcept;
std::uint32_t object_table_storage_hash() noexcept;

const std::array<ObjectTableLifecycle, 6>& object_table_lifecycles() noexcept;

void __cdecl initialize_action_records() noexcept;
void __cdecl destroy_action_records() noexcept;
void __cdecl initialize_and_register_action_records() noexcept;

void __cdecl initialize_condition_entries() noexcept;
void __cdecl destroy_condition_entries() noexcept;
void __cdecl initialize_and_register_condition_entries() noexcept;

void __cdecl initialize_action_states() noexcept;
void __cdecl destroy_action_states() noexcept;
void __cdecl initialize_and_register_action_states() noexcept;

void __cdecl initialize_class_entries() noexcept;
void __cdecl destroy_class_entries() noexcept;
void __cdecl initialize_and_register_class_entries() noexcept;

void __cdecl initialize_class_actions() noexcept;
void __cdecl destroy_class_actions() noexcept;
void __cdecl initialize_and_register_class_actions() noexcept;

void __cdecl initialize_secondary_class_entries() noexcept;
void __cdecl destroy_secondary_class_entries() noexcept;
void __cdecl initialize_and_register_secondary_class_entries() noexcept;

}  // namespace caocao::native
