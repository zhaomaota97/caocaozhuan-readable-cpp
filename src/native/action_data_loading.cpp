#include <caocao/native/action_data_loading.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/resource_bridge_wrappers.hpp>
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
constexpr std::uint32_t kBlockRecordBase = 0x004AE4E0U;
constexpr std::uint32_t kBlockRecordStride = 0x3CU;
constexpr std::uint32_t kHeaderRecordBase = 0x004AEB68U;
constexpr std::uint32_t kHeaderRecordStride = 0x28U;
constexpr std::uint32_t kBodyRecordBase = 0x004AF4C0U;
constexpr std::uint32_t kBodyRecordStride = 0x46U;
constexpr std::uint32_t kResourceStateAddress = 0x00492E20U;
constexpr std::uint32_t kConditionRecordCount = 0x68U;
constexpr std::uint32_t kClassRecordCount = 0x35U;
constexpr std::uint32_t kUnitRecordCount = 0x200U;
constexpr std::uint32_t kBlockRecordCount = 0x1BU;
constexpr std::uint32_t kHeaderRecordCount = 0x3AU;
constexpr std::uint32_t kBodyRecordCount = 0x44U;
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

std::uint8_t* default_copy_blocks(
    void* record, const std::uint8_t* source) noexcept {
  return copy_two_blocks_40948a(record, source);
}

std::uint8_t* default_decode_header(
    void* record, const std::uint8_t* source) noexcept {
  return decode_binary_record_header_40dcce(
      static_cast<std::uint8_t*>(record), source);
}

std::uint8_t* default_decode_body(
    void* record, const std::uint8_t* source) noexcept {
  return decode_binary_record_body_40ddaf(
      static_cast<std::uint8_t*>(record), source);
}

std::uint32_t __fastcall default_initialize_resource(
    void* receiver, void* unused_edx) noexcept {
  return initialize_resource_state_40b088(receiver, unused_edx);
}

constexpr ActionDataLoadingDependencies kDefaultDependencies = {
    &default_decode_unit,
    &default_load_resource,
    &default_parse_header,
    &default_copy_prefix,
    &default_copy_blocks,
    &default_decode_header,
    &default_decode_body,
    &default_initialize_resource,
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

void __cdecl load_unit_records_41b666() noexcept {
  load_unit_records_41b666_with_dependencies(dependencies);
}

void __cdecl load_block_records_41b78f() noexcept {
  load_block_records_41b78f_with_dependencies(dependencies);
}

void __cdecl load_header_records_41b7ef() noexcept {
  load_header_records_41b7ef_with_dependencies(dependencies);
}

void __cdecl load_body_records_41b84f() noexcept {
  load_body_records_41b84f_with_dependencies(dependencies);
}

void __cdecl load_action_tables_41b639() noexcept {
  load_action_tables_41b639_with_dependencies(dependencies);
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

void __cdecl load_unit_records_41b666_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(
      hooks.load_resource(const_address_pointer(kResourceNameAddress), 0));
  if (source == nullptr) return;
  for (std::uint32_t index = 0; index < kUnitRecordCount; ++index) {
    source = hooks.decode_unit(
        static_cast<std::uint8_t*>(address_pointer(
            kActionRecordBase + index * kActionRecordStride)),
        static_cast<std::uint16_t>(index), source, 0);
  }
}

void __cdecl load_block_records_41b78f_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(
      hooks.load_resource(const_address_pointer(kResourceNameAddress), 4));
  if (source == nullptr) return;
  for (std::uint32_t index = 0; index < kBlockRecordCount; ++index) {
    source = hooks.copy_blocks(
        address_pointer(kBlockRecordBase + index * kBlockRecordStride),
        source);
  }
}

void __cdecl load_header_records_41b7ef_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(
      hooks.load_resource(const_address_pointer(kResourceNameAddress), 2));
  if (source == nullptr) return;
  for (std::uint32_t index = 0; index < kHeaderRecordCount; ++index) {
    source = hooks.decode_header(
        address_pointer(kHeaderRecordBase + index * kHeaderRecordStride),
        source);
  }
}

void __cdecl load_body_records_41b84f_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  const auto* source = static_cast<const std::uint8_t*>(
      hooks.load_resource(const_address_pointer(kResourceNameAddress), 5));
  if (source == nullptr) return;
  for (std::uint32_t index = 0; index < kBodyRecordCount; ++index) {
    source = hooks.decode_body(
        address_pointer(kBodyRecordBase + index * kBodyRecordStride), source);
  }
}

void __cdecl load_action_tables_41b639_with_dependencies(
    const ActionDataLoadingDependencies& hooks) noexcept {
  load_unit_records_41b666_with_dependencies(hooks);
  load_condition_records_41b6cf_with_dependencies(hooks);
  load_class_records_41b72f_with_dependencies(hooks);
  load_block_records_41b78f_with_dependencies(hooks);
  load_header_records_41b7ef_with_dependencies(hooks);
  (void)hooks.initialize_resource(
      address_pointer(kResourceStateAddress), nullptr);
  load_body_records_41b84f_with_dependencies(hooks);
}

}  // namespace caocao::native
