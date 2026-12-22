#include <caocao/native/action_unit_label.hpp>

#include <caocao/native/item_label.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitDefinitions = 0x004A1140U;
constexpr std::uint32_t kUnitDefinitionStride = 0x19U;

std::uint32_t __fastcall default_active(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return nested_early_state_flag_40c76e(record) ? 1U : 0U;
}

const ActionUnitLabelDependencies kDefaultDependencies = {
    &default_active,
    &format_item_label_461ef3,
};

ActionUnitLabelDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitLabelDependencies& action_unit_label_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_label_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl format_action_unit_label_462174(
    char* output, std::int32_t unit) noexcept {
  auto& hooks = action_unit_label_dependencies();
  if (unit != 0xFF) {
    const auto record = reinterpret_cast<const void*>(
        kUnitDefinitions +
        static_cast<std::uint32_t>(unit) * kUnitDefinitionStride);
    if (hooks.active_40c76e(record, nullptr) != 0U) {
      hooks.format_label_461ef3(output, unit);
      return;
    }
  }
  output[0] = '\0';
}

}  // namespace caocao::native
