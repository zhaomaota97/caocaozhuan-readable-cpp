#include <caocao/native/action_cost.hpp>

#include <caocao/native/action_range.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassTableBase = 0x004AE4E0U;
constexpr std::uint32_t kClassTableStride = 0x3CU;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint8_t kUnavailable = 0xFFU;

std::uint32_t __fastcall default_action_class(
    const void* object, void*) noexcept {
  return action_class_default_action_class(object, nullptr);
}

std::uint8_t __fastcall default_class_byte(
    const void* class_row, void*, std::uint32_t index) noexcept {
  return indexed_byte_default_indexed_class_byte(class_row, index);
}

std::uint32_t __fastcall default_marker_present(
    void* record, void*, std::int32_t marker) noexcept {
  return record_has_marker(record, nullptr, marker);
}

constexpr ActionCostDependencies kDefaultDependencies = {
    &default_action_class,
    &default_class_byte,
    &default_marker_present,
};

ActionCostDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCostDependencies& action_cost_dependencies() noexcept {
  return dependencies;
}

void reset_action_cost_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall action_movement_cost(
    const void* object, void*, std::uint32_t action) noexcept {
  auto& hooks = action_cost_dependencies();
  const auto action_class =
      static_cast<std::uint8_t>(hooks.action_class(object, nullptr));
  if (action_class >= 0x1BU) return kUnavailable;

  const auto* const class_row = reinterpret_cast<const void*>(
      kClassTableBase + static_cast<std::uint32_t>(action_class) *
                            kClassTableStride);
  auto value = hooks.class_byte(class_row, nullptr, action & 0xFFU);

  const auto action_index =
      *static_cast<const std::uint32_t*>(object);
  auto* const action_record = reinterpret_cast<void*>(
      kActionRecordBase + action_index * kActionRecordStride);
  if (hooks.marker_present(action_record, nullptr, 0x22) != 0U &&
      value != kUnavailable) {
    value = 1;
  }
  return value;
}

}  // namespace caocao::native
