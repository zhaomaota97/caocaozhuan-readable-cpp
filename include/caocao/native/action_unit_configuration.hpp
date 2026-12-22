#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitLookupEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionUnitClearBitsEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t bits) noexcept;
using ActionUnitSetBitsEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t bits) noexcept;
using ActionUnitConfigurePositionEntry = std::uint32_t (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionUnitReadByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitStoreByteEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using ActionUnitResetStateEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using ActionUnitMapDimensionEntry = std::uint8_t (__cdecl*)() noexcept;

struct ActionUnitConfigurationDependencies {
  ActionUnitLookupEntry find_unit;
  ActionUnitClearBitsEntry clear_bits;
  ActionUnitConfigurePositionEntry configure_position;
  ActionUnitReadByteEntry read_byte;
  ActionUnitStoreByteEntry store_byte;
  ActionUnitSetBitsEntry set_bits;
  ActionUnitResetStateEntry reset_state;
  ActionUnitMapDimensionEntry map_width;
  ActionUnitMapDimensionEntry map_height;
};

ActionUnitConfigurationDependencies&
action_unit_configuration_dependencies() noexcept;
void reset_action_unit_configuration_dependencies() noexcept;

// Native function 0x0045A6BF. Resolve one configured unit, validate the low
// bytes of both coordinates against the map dimensions, clear mask 0x80 and
// then apply the supplied position through 0x0044268C.
std::uint32_t __fastcall configure_action_unit_position(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::uint32_t y) noexcept;

// Native function 0x0045A751. Resolve both configured units, clear mask 0x80
// on the first, read byte +4 from the second and store that byte at +8 on the
// first.
std::uint32_t __fastcall copy_action_unit_configuration(
    void* receiver, void* unused_edx, std::uint32_t first_identity,
    std::uint32_t second_identity) noexcept;

// Native function 0x0045A7B7. Resolve one configured unit, set mask 0x80,
// run the state-reset sequence with both stack arguments, then clear mask 0x80.
std::uint32_t __fastcall reset_action_unit_state(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept;

}  // namespace caocao::native
