#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDataUnitDecodeEntry = std::uint8_t*(*)(
    std::uint8_t* record, std::uint16_t selector,
    const std::uint8_t* source, std::int32_t variant) noexcept;
using ActionDataResourceLoadEntry = const void*(*)(
    const void* resource_name, std::int32_t mode) noexcept;
using ActionDataHeaderParseEntry = const std::uint8_t*(*)(
    void* record, const std::uint8_t* source) noexcept;
using ActionDataPrefixCopyEntry = const std::uint8_t*(*)(
    void* record, const std::uint8_t* source) noexcept;
using ActionDataBlockCopyEntry = std::uint8_t*(*)(
    void* record, const std::uint8_t* source) noexcept;
using ActionDataRecordDecodeEntry = std::uint8_t*(*)(
    void* record, const std::uint8_t* source) noexcept;
using ActionDataResourceInitializeEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;

struct ActionDataLoadingDependencies {
  ActionDataUnitDecodeEntry decode_unit;
  ActionDataResourceLoadEntry load_resource;
  ActionDataHeaderParseEntry parse_header;
  ActionDataPrefixCopyEntry copy_prefix;
  ActionDataBlockCopyEntry copy_blocks;
  ActionDataRecordDecodeEntry decode_header;
  ActionDataRecordDecodeEntry decode_body;
  ActionDataResourceInitializeEntry initialize_resource;
};

ActionDataLoadingDependencies& action_data_loading_dependencies() noexcept;
void reset_action_data_loading_dependencies() noexcept;

// Native function 0x0041B606. Decode the 0x20-byte source row selected by the
// action index into the fixed 0x48-byte action-record table.
void __cdecl load_action_record_41b606(
    void* source_rows, std::int32_t index, std::int32_t variant) noexcept;

// Native function 0x0041B6CF. Load DATA.E5 stream one and parse exactly 0x68
// condition records of 0x19 source bytes into the fixed condition table.
void __cdecl load_condition_records_41b6cf() noexcept;

// Native function 0x0041B72F. Load DATA.E5 stream three and copy exactly 0x35
// class-record prefixes of 0x1B source bytes into the fixed class table.
void __cdecl load_class_records_41b72f() noexcept;

// Native function 0x0041B666. Load DATA.E5 stream zero and decode exactly
// 0x200 unit records from 0x20-byte source rows into the fixed action table.
void __cdecl load_unit_records_41b666() noexcept;

// Native function 0x0041B78F. Load DATA.E5 stream four and copy exactly 0x1B
// 0x3C-byte records into the fixed table at 0x004AE4E0.
void __cdecl load_block_records_41b78f() noexcept;

// Native function 0x0041B7EF. Load DATA.E5 stream two and decode exactly 0x3A
// 0x24-byte headers into the fixed table at 0x004AEB68.
void __cdecl load_header_records_41b7ef() noexcept;

// Native function 0x0041B84F. Load DATA.E5 stream five and decode exactly 0x44
// 0x46-byte records into the fixed table at 0x004AF4C0.
void __cdecl load_body_records_41b84f() noexcept;

// Native function 0x0041B639. Run the seven fixed data-loading and
// resource-initialization steps in their native order.
void __cdecl load_action_tables_41b639() noexcept;

void __cdecl load_action_record_41b606_with_dependencies(
    void* source_rows, std::int32_t index, std::int32_t variant,
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_condition_records_41b6cf_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_class_records_41b72f_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_unit_records_41b666_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_block_records_41b78f_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_header_records_41b7ef_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_body_records_41b84f_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_action_tables_41b639_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;

}  // namespace caocao::native
