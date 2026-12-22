#include <caocao/native/selector_lifecycle.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::size_t kEntryStorageBytes = 14 * 8;
// initialize_selector_entries and destroy_selector_entries push 0xE before 0x8. The native range helper
// treats the first value as the byte advance and the second as the count.
constexpr std::size_t kEntryAdvance = 14;
constexpr std::size_t kEntryIterations = 8;

std::array<std::uint8_t, kEntryStorageBytes> entries{};
std::array<std::uint8_t, 0x40> object_selector_lifecycle_snapshot{};

ObjectDestructor trivial_destructor() noexcept {
  return reinterpret_cast<ObjectDestructor>(&empty_thiscall_trivial_object_destructor);
}

void* __fastcall selector_entry_constructor(void* object) noexcept {
  return clear_word_selector_entry_constructor(object);
}

}  // namespace

void initialize_selector_entries() noexcept {
  construct_object_range_forward(
      entries.data(), static_cast<std::uint32_t>(kEntryAdvance),
      static_cast<std::int32_t>(kEntryIterations), &selector_entry_constructor,
      trivial_destructor());
}

void destroy_selector_entries() noexcept {
  destroy_object_range_reverse_default_destroy_action_objects(
      entries.data(), static_cast<std::uint32_t>(kEntryAdvance),
      static_cast<std::int32_t>(kEntryIterations), trivial_destructor());
}

void initialize_selector_entries_and_register_exit() noexcept {
  initialize_selector_entries();
  (void)register_fixed_exit_callback_slot_14();
}

void initialize_default_selector() noexcept {
  (void)initialize_selector_word(object_selector_lifecycle_snapshot.data());
}

void destroy_default_selector() noexcept {
  empty_cdecl_destroy_default_selector();
}

void initialize_default_selector_and_register_exit() noexcept {
  initialize_default_selector();
  (void)register_fixed_exit_callback_slot_15();
}

SelectorLifecycleSnapshot selector_lifecycle_snapshot() noexcept {
  return {entries, object_selector_lifecycle_snapshot};
}

std::uint8_t* selector_entries() noexcept {
  return entries.data();
}

void seed_differential_selector_lifecycle_state(
    std::uint32_t variant) noexcept {
  for (std::size_t index = 0; index < entries.size(); ++index) {
    entries[index] = static_cast<std::uint8_t>(
        index * 31U + 7U + variant * 29U);
  }
  for (std::size_t index = 0; index < object_selector_lifecycle_snapshot.size(); ++index) {
    object_selector_lifecycle_snapshot[index] = static_cast<std::uint8_t>(
        index * 43U + 19U + variant * 47U);
  }
}

}  // namespace caocao::native
