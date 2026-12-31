#include <caocao/native/object_table_lifecycles.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::array<ObjectTableDescriptor, 6> tables = {{
    {0x004A1B68U, 0x48U, 0x200},
    {0x004A1140U, 0x19U, 0x68},
    {0x004AF4C0U, 0x46U, 0x44},
    {0x004ABFA0U, 0x1BU, 0x35},
    {0x004AE4E0U, 0x3CU, 0x1B},
    {0x004AEB68U, 0x28U, 0x3A},
}};

ObjectTableStorage storage{};
ObjectTableEventEntry event_entry = nullptr;

void record_event(std::uint32_t native_address, const void* object) noexcept {
  if (event_entry == nullptr) return;
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  event_entry(native_address,
              static_cast<std::uint32_t>(
                  address - reinterpret_cast<std::uintptr_t>(storage.data())));
}

void* object_pointer(ObjectTableDescriptor table) noexcept {
  return object_table_pointer(table.native_base);
}

void* __fastcall construct_initialize_actions(void* object) noexcept {
  record_event(0x0042B4B0U, object);
  return set_word_ffff_and_clear_byte(object);
}

void __fastcall empty_destructor_initialize_with_clear(void* object) noexcept {
  record_event(0x0042B510U, object);
}

void __fastcall empty_destructor_initialize_actions(void* object) noexcept {
  record_event(0x0042B4D0U, object);
  empty_destructor_initialize_with_clear(object);
}

void* __fastcall construct_initialize_with_clear(void* object) noexcept {
  record_event(0x0042B4F0U, object);
  return clear_byte(object);
}

void* __fastcall identity_construct(void* object) noexcept {
  record_event(0x0045F710U, object);
  return reinterpret_cast<void*>(pointer_self(object));
}

void initialize_table(ObjectTableDescriptor table,
                      ObjectConstructor constructor,
                      ObjectDestructor destructor) {
  construct_object_range_forward(
      object_pointer(table), table.stride, table.count,
      constructor, destructor);
}

void destroy_table(ObjectTableDescriptor table,
                   ObjectDestructor destructor) noexcept {
  destroy_object_range_reverse_default_destroy_action_objects(
      object_pointer(table), table.stride, table.count, destructor);
}

void initialize_actions() {
  initialize_table(tables[0], &construct_initialize_actions, &empty_destructor_initialize_actions);
}

void initialize_with_clear(std::size_t index) {
  initialize_table(
      tables[index], &construct_initialize_with_clear, &empty_destructor_initialize_with_clear);
}

void initialize_with_identity(std::size_t index) {
  initialize_table(
      tables[index], &identity_construct, &empty_destructor_initialize_with_clear);
}

}  // namespace

ObjectTableStorage& object_table_storage() noexcept { return storage; }

void* object_table_pointer(std::uintptr_t native_address) noexcept {
  if (native_address < kObjectTableStorageBase ||
      native_address - kObjectTableStorageBase >= storage.size()) {
    return nullptr;
  }
  if (native_image_is_mapped()) {
    return reinterpret_cast<void*>(native_address);
  }
  return storage.data() + (native_address - kObjectTableStorageBase);
}

ObjectTableEventEntry& object_table_event_entry() noexcept {
  return event_entry;
}

void reset_object_table_event_entry() noexcept { event_entry = nullptr; }

void seed_differential_object_table_storage(
    std::uint32_t function_address) noexcept {
  const auto function_low = static_cast<std::uint8_t>(function_address);
  const auto function_mix = static_cast<std::uint8_t>(function_address >> 8);
  for (std::size_t index = 0; index < storage.size(); ++index) {
    storage[index] = static_cast<std::uint8_t>(
        (index * 37U) ^ function_low ^ function_mix);
  }
}

std::uint32_t object_table_storage_hash() noexcept {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : storage) {
    hash ^= byte;
    hash *= 16777619U;
  }
  return hash;
}

void initialize_action_records() noexcept { initialize_actions(); }

void destroy_action_records() noexcept {
  destroy_table(tables[0], &empty_destructor_initialize_actions);
}

void initialize_and_register_action_records() noexcept {
  initialize_action_records();
  (void)register_fixed_exit_callback_slot_18();
}

void initialize_condition_entries() noexcept {
  initialize_with_clear(1);
}

void destroy_condition_entries() noexcept {
  destroy_table(tables[1], &empty_destructor_initialize_with_clear);
}

void initialize_and_register_condition_entries() noexcept {
  initialize_condition_entries();
  (void)register_fixed_exit_callback_slot_19();
}

void initialize_action_states() noexcept {
  initialize_with_clear(2);
}

void destroy_action_states() noexcept {
  destroy_table(tables[2], &empty_destructor_initialize_with_clear);
}

void initialize_and_register_action_states() noexcept {
  initialize_action_states();
  (void)register_fixed_exit_callback_slot_20();
}

void initialize_class_entries() noexcept {
  initialize_with_identity(3);
}

void destroy_class_entries() noexcept {
  destroy_table(tables[3], &empty_destructor_initialize_with_clear);
}

void initialize_and_register_class_entries() noexcept {
  initialize_class_entries();
  (void)register_fixed_exit_callback_slot_21();
}

void initialize_class_actions() noexcept {
  initialize_with_identity(4);
}

void destroy_class_actions() noexcept {
  destroy_table(tables[4], &empty_destructor_initialize_with_clear);
}

void initialize_and_register_class_actions() noexcept {
  initialize_class_actions();
  (void)register_fixed_exit_callback_slot_22();
}

void initialize_secondary_class_entries() noexcept {
  initialize_with_identity(5);
}

void destroy_secondary_class_entries() noexcept {
  destroy_table(tables[5], &empty_destructor_initialize_with_clear);
}

void initialize_and_register_secondary_class_entries() noexcept {
  initialize_secondary_class_entries();
  (void)register_fixed_exit_callback_slot_23();
}

const std::array<ObjectTableLifecycle, 6>&
object_table_lifecycles() noexcept {
  static constexpr std::array<ObjectTableLifecycle, 6> entries = {{
      {"0x0042B0AF", tables[0], &initialize_action_records,
       &destroy_action_records,
       &initialize_and_register_action_records},
      {"0x0042B10B", tables[1], &initialize_condition_entries,
       &destroy_condition_entries,
       &initialize_and_register_condition_entries},
      {"0x0042B161", tables[2], &initialize_action_states,
       &destroy_action_states,
       &initialize_and_register_action_states},
      {"0x0042B1B7", tables[3], &initialize_class_entries,
       &destroy_class_entries,
       &initialize_and_register_class_entries},
      {"0x0042B20D", tables[4], &initialize_class_actions,
       &destroy_class_actions,
       &initialize_and_register_class_actions},
      {"0x0042B263", tables[5], &initialize_secondary_class_entries,
       &destroy_secondary_class_entries,
       &initialize_and_register_secondary_class_entries},
  }};
  return entries;
}

}  // namespace caocao::native
