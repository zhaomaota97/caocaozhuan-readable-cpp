#include <caocao/native/selector_lifecycle.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::size_t kEntryStorageBytes = 14 * 8;
// 0x0042678F and 0x004267BE push 0xE before 0x8. The native range helper
// treats the first value as the byte advance and the second as the count.
constexpr std::size_t kEntryAdvance = 14;
constexpr std::size_t kEntryIterations = 8;

std::array<std::uint8_t, kEntryStorageBytes> entries_49cef8{};
std::array<std::uint8_t, 0x40> object_4a1100{};

ObjectDestructor trivial_destructor() noexcept {
  return reinterpret_cast<ObjectDestructor>(&empty_thiscall_42b510);
}

void* __fastcall selector_entry_constructor(void* object) noexcept {
  return clear_word_42a970(object);
}

}  // namespace

void initialize_selector_entries_42678f() noexcept {
  construct_object_range_forward_481440(
      entries_49cef8.data(), static_cast<std::uint32_t>(kEntryAdvance),
      static_cast<std::int32_t>(kEntryIterations), &selector_entry_constructor,
      trivial_destructor());
}

void destroy_selector_entries_4267be() noexcept {
  destroy_object_range_reverse_4814e0(
      entries_49cef8.data(), static_cast<std::uint32_t>(kEntryAdvance),
      static_cast<std::int32_t>(kEntryIterations), trivial_destructor());
}

void initialize_selector_entries_and_register_exit_426780() noexcept {
  initialize_selector_entries_42678f();
  (void)register_exit_callback_004267AC();
}

void initialize_default_selector_4267e5() noexcept {
  (void)initialize_selector_word_42aa80(object_4a1100.data());
}

void destroy_default_selector_426806() noexcept {
  empty_cdecl_42b4d0();
}

void initialize_default_selector_and_register_exit_4267d6() noexcept {
  initialize_default_selector_4267e5();
  (void)register_exit_callback_004267F4();
}

SelectorLifecycleSnapshot selector_lifecycle_snapshot() noexcept {
  return {entries_49cef8, object_4a1100};
}

std::uint8_t* selector_entries_49cef8() noexcept {
  return entries_49cef8.data();
}

void seed_differential_selector_lifecycle_state(
    std::uint32_t variant) noexcept {
  for (std::size_t index = 0; index < entries_49cef8.size(); ++index) {
    entries_49cef8[index] = static_cast<std::uint8_t>(
        index * 31U + 7U + variant * 29U);
  }
  for (std::size_t index = 0; index < object_4a1100.size(); ++index) {
    object_4a1100[index] = static_cast<std::uint8_t>(
        index * 43U + 19U + variant * 47U);
  }
}

}  // namespace caocao::native
