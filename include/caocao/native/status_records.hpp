#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using StatusBaseRecordState =
    std::array<std::uint8_t, 4U * 0x0eU>;

using StatusRecordRenderEntry = std::uint32_t (__cdecl*)() noexcept;
using StatusRecordRandomEntry =
    std::uint32_t (__cdecl*)(std::uint32_t) noexcept;
using StatusRecordFootprintValidator = std::uint16_t (__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using StatusRecordSourceEntry = void* (__cdecl*)(
    std::uint16_t) noexcept;
using StatusRecordCreateEntry = void* (__cdecl*)(
    std::uint16_t, std::uint16_t) noexcept;
using StatusRecordSlotInitializer = void (__cdecl*)(
    std::uint16_t, std::uint16_t) noexcept;
using StatusRecordContainerExtent = std::uint32_t (__cdecl*)(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using StatusRecordPositionSearch = std::uint32_t (__cdecl*)(
    std::uint16_t*, std::uint16_t*) noexcept;
using StatusRecordPositionChoice = void (__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint16_t) noexcept;
using StatusRecordVoidEntry = void (__cdecl*)() noexcept;
using StatusRecordFinishEntry = std::uint32_t (__cdecl*)() noexcept;
using StatusRecordAddressEntry = std::uint32_t (__cdecl*)(
    std::uint32_t) noexcept;
using StatusRecordResourceResetEntry = void* (__fastcall*)(
    void*) noexcept;
using StatusRecordResourceOpenEntry = bool (__fastcall*)(
    void*, void*, const char*) noexcept;
using StatusRecordResourceDecodeEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::int32_t, void*) noexcept;
using StatusRecordResourceCloseEntry = std::uint32_t (__fastcall*)(
    std::uint32_t*) noexcept;
using StatusRecordBlockCopyEntry = void (__cdecl*)(
    std::uint16_t, std::int32_t, const void*, void*) noexcept;
using StatusRecordFallbackCreateEntry = std::uint32_t (__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t) noexcept;
using StatusRecordStreamAdvance = bool (__fastcall*)(
    void*, void*, std::uint16_t) noexcept;
using StatusRecordStreamRead = std::uint8_t (__cdecl*)(
    const std::uint8_t*, std::uint16_t*) noexcept;
using StatusRecordStreamNext = std::uintptr_t (__cdecl*)(
    const std::uint8_t*) noexcept;

struct StatusRecordDependencies {
  StatusRecordRenderEntry render_status_map_428b05;
  StatusRecordRandomEntry random_modulo_47fb13;
  StatusRecordFootprintValidator validate_map_footprint_42830a;
  StatusRecordSourceEntry source_record_4268cc;
  StatusRecordCreateEntry create_record_426db2;
  StatusRecordSlotInitializer initialize_record_slot_426c6a;
  StatusRecordContainerExtent container_extent_47fa40;
  StatusRecordPositionSearch search_record_position_429017;
  StatusRecordPositionChoice choose_record_position_428dab;
  StatusRecordVoidEntry restore_palette_41e405;
  StatusRecordFinishEntry finish_record_selection_426abd;
  StatusRecordAddressEntry record_address_426aa8;
  StatusRecordFallbackCreateEntry create_with_fallback_428eb0;
  StatusRecordResourceResetEntry reset_resource_4032b0;
  StatusRecordResourceOpenEntry open_resource_41fb35;
  StatusRecordResourceDecodeEntry decode_resource_41fc89;
  StatusRecordResourceCloseEntry close_resource_4192c5;
  StatusRecordResourceCloseEntry destroy_resource_4032d0;
  StatusRecordBlockCopyEntry copy_map_block_41ee53;
  StatusRecordStreamAdvance advance_status_record_42a4f5;
  StatusRecordStreamRead read_stream_byte_427f04;
  StatusRecordStreamNext advance_stream_byte_427f2e;
};

StatusRecordDependencies& status_record_dependencies() noexcept;
void reset_status_record_dependencies() noexcept;

std::uint16_t lookup_status_record_42896a(std::int16_t identifier) noexcept;
void* status_record_coordinates_4289f8(
    const void* identifier) noexcept;
std::uint32_t classify_status_record_428a69(
    const void* identifier) noexcept;
std::uint32_t clear_status_record_428b22(
    std::int16_t identifier) noexcept;
std::uint32_t configure_status_record_428b87(
    std::int16_t identifier, std::int16_t first_value,
    std::int16_t second_value) noexcept;
std::uint32_t initialize_status_record_428c1e(
    std::uint16_t identifier, std::uint16_t field_04,
    std::uint16_t field_06, std::uint16_t field_08,
    std::uint16_t field_0a, std::uint16_t field_0c,
    std::uint16_t field_0e, std::uint16_t field_2e,
    std::uint16_t template_index, void* record) noexcept;
void __cdecl retire_status_record_429d44(void* record) noexcept;
void choose_free_record_position_428dab(
    std::uint16_t* x, std::uint16_t* y,
    std::uint16_t avoid_occupied) noexcept;

void* status_source_object_4268cc(std::uint16_t identifier) noexcept;
void release_status_source_426923(std::uint16_t identifier) noexcept;
void* create_status_record_426db2(
    std::uint16_t identifier, std::uint16_t type) noexcept;
void initialize_status_record_slot_426c6a(
    std::uint16_t type, std::uint16_t slot) noexcept;
std::uint32_t finish_status_record_selection_426abd() noexcept;
std::uint32_t selected_status_record_is_active_426af3() noexcept;
std::uint32_t create_status_record_with_fallback_428eb0(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t template_index) noexcept;
std::uint32_t search_status_record_position_429017(
    std::uint16_t* x, std::uint16_t* y) noexcept;
std::uint32_t create_typed_status_record_42909d(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t template_index) noexcept;
std::uint32_t status_record_is_not_four_4290fb(
    std::int16_t identifier) noexcept;

void set_differential_status_base_record(
    std::uint16_t index, std::uint16_t marker,
    std::uint16_t x, std::uint16_t y) noexcept;
void clear_differential_status_base_records() noexcept;
const StatusBaseRecordState& status_base_record_snapshot() noexcept;

// Native function 0x0042A4B0. Resolve the encoded 9-byte table entry, store
// its native address at record +0x34 and zero-extend entry byte 1 to +0x2A.
void assign_status_record_template_42a4b0(
    void* record, std::uint32_t encoded_index) noexcept;

// Native function 0x0042A4F5. Advance the record's byte stream, refresh its
// template byte and commit the direction and translated coordinates when the
// footprint is clear.
bool __fastcall advance_status_record_42a4f5(
    void* record, void* unused_edx, std::uint16_t direction) noexcept;

// Native function 0x0042A361. Consume one command byte from the fixed command
// container, applying either a movement step or a direction store.
std::uint32_t process_status_stream_42a361(void* record) noexcept;
void __cdecl maintain_status_records_429c95() noexcept;
}  // namespace caocao::native
