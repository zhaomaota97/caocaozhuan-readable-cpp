#include <caocao/native/action_record_variant.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kClassTableBase = 0x004ABFA0U;
constexpr std::uint32_t kClassTableStride = 0x1BU;
constexpr std::int32_t kMarker = 0x2AU;

std::uint8_t __fastcall default_record_byte_2b(
    const void* action_record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(action_record));
}

std::uint32_t __fastcall default_marker_present(
    void* action_record, void*, std::int32_t marker) noexcept {
  return record_has_marker_407a09(action_record, nullptr, marker);
}

std::uint8_t __fastcall default_marker_value(
    void* action_record, void*, std::int32_t marker) noexcept {
  return record_marker_value_407af2(action_record, nullptr, marker);
}

std::uint8_t __fastcall default_class_table_byte(
    const void* class_record, void*) noexcept {
  return field_u8_44f9a0(class_record);
}

constexpr ActionRecordVariantDependencies kDefaultDependencies = {
    &default_record_byte_2b,
    &default_marker_present,
    &default_marker_value,
    &default_class_table_byte,
};

ActionRecordVariantDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordVariantDependencies&
action_record_variant_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_variant_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall action_record_class_41df70(
    const void* unit_record, void*) noexcept {
  auto& hooks = action_record_variant_dependencies();
  const auto index = *static_cast<const std::uint32_t*>(unit_record);
  const auto* const action_record = reinterpret_cast<const void*>(
      kActionRecordBase + index * kActionRecordStride);
  return hooks.record_byte_2b(action_record, nullptr);
}

std::uint8_t __fastcall action_record_variant_43f8be(
    const std::uint32_t* unit_record, void*) noexcept {
  auto& hooks = action_record_variant_dependencies();
  const auto index = *unit_record;
  auto* const action_record = reinterpret_cast<void*>(
      kActionRecordBase + index * kActionRecordStride);
  if (hooks.marker_present(action_record, nullptr, kMarker) != 0U) {
    return hooks.marker_value(action_record, nullptr, kMarker);
  }

  const auto class_code = action_record_class_41df70(unit_record, nullptr);
  const auto* const class_record = reinterpret_cast<const void*>(
      kClassTableBase + static_cast<std::uint32_t>(class_code) *
                            kClassTableStride);
  return hooks.class_table_byte(class_record, nullptr);
}

}  // namespace caocao::native
