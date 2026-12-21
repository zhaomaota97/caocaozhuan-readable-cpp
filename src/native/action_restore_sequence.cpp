#include <caocao/native/action_restore_sequence.hpp>

#include <caocao/native/resource_record_loaders.hpp>

#include <array>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedReceiver = 0x004B5DF0U;
constexpr std::uint32_t kRecordLimit = 0x1AU;

std::uint32_t __fastcall unavailable_restore(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  return 0U;
}

constexpr ActionRestoreSequenceDependencies kDefaultDependencies = {
    &load_resource_records_28a_40c00d,
    &unavailable_restore,
};

ActionRestoreSequenceDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRestoreSequenceDependencies&
action_restore_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_action_restore_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl restore_disabled_action_44197b(
    std::uint32_t action_index) noexcept {
  std::array<std::uint8_t, 0xCCU> record{};
  if (action_index >= kRecordLimit) return;

  auto& hooks = action_restore_sequence_dependencies();
  hooks.load_record_40c00d(record.data(), action_index);
  (void)hooks.restore_45965d(
      reinterpret_cast<void*>(kFixedReceiver), nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          record.data())),
      action_index);
}

}  // namespace caocao::native
