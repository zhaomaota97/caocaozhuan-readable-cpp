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

struct ActionDataLoadingDependencies {
  ActionDataUnitDecodeEntry decode_unit;
  ActionDataResourceLoadEntry load_resource;
  ActionDataHeaderParseEntry parse_header;
  ActionDataPrefixCopyEntry copy_prefix;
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

void __cdecl load_action_record_41b606_with_dependencies(
    void* source_rows, std::int32_t index, std::int32_t variant,
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_condition_records_41b6cf_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;
void __cdecl load_class_records_41b72f_with_dependencies(
    const ActionDataLoadingDependencies& dependencies) noexcept;

}  // namespace caocao::native
