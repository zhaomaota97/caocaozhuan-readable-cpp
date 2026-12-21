#include <caocao/native/inactive_unit_cleanup.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

namespace caocao::native {
namespace {

void __fastcall default_reset_inactive_unit_441744(
    void* unit_record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00441744U))(
      unit_record, nullptr, first, second);
}

constexpr InactiveUnitCleanupDependencies kDefaultDependencies = {
    &default_reset_inactive_unit_441744,
};

InactiveUnitCleanupDependencies dependencies = kDefaultDependencies;

}  // namespace

InactiveUnitCleanupDependencies&
inactive_unit_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_inactive_unit_cleanup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl cleanup_inactive_units_44cc03() noexcept {
  auto& hooks = inactive_unit_cleanup_dependencies();
  for (std::uint8_t index = 0U; index < 0x73U; ++index) {
    auto* const record = differential_unit_record_4b2c50(index);
    if (record == nullptr || configuration_byte_0c(record) != 2U ||
        field_u32_472c90(record) != 0U) {
      continue;
    }
    hooks.reset_inactive_unit_441744(record, nullptr, 0U, 0U);
  }
}

}  // namespace caocao::native
