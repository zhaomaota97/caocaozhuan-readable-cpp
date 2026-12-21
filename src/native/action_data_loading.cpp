#include <caocao/native/action_data_loading.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kConditionRecordBase = 0x004A1140U;
constexpr std::uint32_t kConditionRecordStride = 0x19U;
constexpr std::uint32_t kClassRecordBase = 0x004ABFA0U;
constexpr std::uint32_t kClassRecordStride = 0x1BU;
constexpr std::uint32_t kConditionRecordCount = 0x68U;
constexpr std::uint32_t kClassRecordCount = 0x35U;
constexpr std::uint32_t kResourceNameAddress = 0x0048BB60U;
constexpr std::uint32_t kLoadedBufferAddress = 0x00496F60U;

std::uint8_t* default_decode_unit(
    std::uint8_t* record, std::uint16_t selector, const std::uint8_t* source,
    std::int32_t variant) noexcept {
  return decode_unit_record_408be3(record, selector, source, variant);
}

const void* default_load_resource(
    const void* resource_name, std::int32_t mode) noexcept {
  using RawLoad = std::uint32_t(__cdecl*)(
      const void*, std::int32_t, void*);
  const auto loaded_holder = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(kLoadedBufferAddress));
  const auto result = reinterpret_cast<RawLoad>(
      static_cast<std::uintptr_t>(0x0041B51EU))(
          resource_name, mode, loaded_holder);
  if (result == 0U) return nullptr;
  return *reinterpret_cast<const void* const*>(loaded_holder);
}

const std::uint8_t* default_parse_header(
    void* record, const std::uint8_t* source) noexcept {
  return parse_record_header_40c537(record, nullptr, source);
}

const std::uint8_t* default_copy_prefix(
    void* record, const std::uint8_t* source) noexcept {
  return copy_record_prefix_4093ef(record, source);
}

constexpr ActionDataLoadingDependencies kDefaultDependencies = {
    &default_decode_unit,
    &default_load_resource,
    &default_parse_header,
    &default_copy_prefix,
};

ActionDataLoadingDependencies dependencies = kDefaultDependencies;

void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

const void* const_address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

ActionDataLoadingDependencies& action_data_loading_dependencies() noexcept {
  return dependencies;
}

void reset_action_data_loading_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl load_action_record_41b606(
    void* source_rows, std::int32_t index, std::int32_t variant) noexcept {
  load_action_record_41b606_with_dependencies(
      source_rows, index, variant, dependencies);
}

void __cdecl load_condition_records_41b6cf() noexcept {
  load_condition_records_41b6cf_with_dependencies(dependencies);
}

void __cdecl load_class_records_41b72f() noexcept {
  load_class_records_41b72f_with_dependencies(dependencies);
}

void __cdecl load_action_record_41b606_with_dependencies(
    void* source_rows, std::int32_t index, std::int32_t variant,
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto index_bits = static_cast<std::uint32_t>(index);
  const auto record_address = kActionRecordBase + index_bits *
      kActionRecordStride;
  const auto source_offset = index_bits << 5U;
  (void)hooks.decode_unit(
      static_cast<std::uint8_t*>(address_pointer(record_address)),
      static_cast<std::uint16_t>(index_bits),
      static_cast<const std::uint8_t*>(source_rows) + source_offset, variant);
}

void __cdecl load_condition_records_41b6cf_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(
      hooks.load_resource(
          const_address_pointer(kResourceNameAddress), 1));
  if (source == nullptr) return;
  for (std::uint32_t index = 0; index < kConditionRecordCount; ++index) {
    source = hooks.parse_header(
        address_pointer(kConditionRecordBase + index * kConditionRecordStride),
        source);
  }
}

void __cdecl load_class_records_41b72f_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(
      hooks.load_resource(
          const_address_pointer(kResourceNameAddress), 3));
  if (source == nullptr) return;
  for (std::uint32_t index = 0; index < kClassRecordCount; ++index) {
    source = hooks.copy_prefix(
        address_pointer(kClassRecordBase + index * kClassRecordStride),
        source);
  }
}

}  // namespace caocao::native
