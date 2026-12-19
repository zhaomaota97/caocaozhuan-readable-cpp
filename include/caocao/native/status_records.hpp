#pragma once

#include <cstdint>

namespace caocao::native {

using StatusRecordRenderEntry = std::uint32_t (__cdecl*)() noexcept;
using StatusRecordRandomEntry =
    std::uint32_t (__cdecl*)(std::uint32_t) noexcept;
using StatusRecordFootprintValidator = std::uint16_t (__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;

struct StatusRecordDependencies {
  StatusRecordRenderEntry render_status_map_428b05;
  StatusRecordRandomEntry random_modulo_47fb13;
  StatusRecordFootprintValidator validate_map_footprint_42830a;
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
void choose_free_record_position_428dab(
    std::uint16_t* x, std::uint16_t* y,
    std::uint16_t avoid_occupied) noexcept;

// Native function 0x0042A4B0. Resolve the encoded 9-byte table entry, store
// its native address at record +0x34 and zero-extend entry byte 1 to +0x2A.
void assign_status_record_template_42a4b0(
    void* record, std::uint32_t encoded_index) noexcept;

}  // namespace caocao::native
