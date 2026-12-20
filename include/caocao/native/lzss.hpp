#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct LzssInputState {
  std::array<std::uint8_t, 0x400> buffer;
  std::uint32_t remaining = 0;
  std::uint32_t cursor = 0;
  std::uint8_t bit_count = 0;
  std::uint8_t bit_cache = 0;
};

using LzssOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path,
    std::int32_t mode) noexcept;
using LzssReadEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, void* buffer,
    std::uint32_t size) noexcept;
using LzssSeekEntry = void(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t offset,
    std::int32_t origin) noexcept;
using LzssReadAtEntry = void(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t offset, void* buffer,
    std::uint32_t size) noexcept;
using LzssDiagnosticEntry = std::uint32_t(__cdecl*)(
    std::int32_t level, const char* format,
    const char* path) noexcept;

void set_lzss_open_entry(LzssOpenEntry entry) noexcept;
LzssOpenEntry get_lzss_open_entry() noexcept;
void set_lzss_read_entry(LzssReadEntry entry) noexcept;
LzssReadEntry get_lzss_read_entry() noexcept;
void set_lzss_seek_entry(LzssSeekEntry entry) noexcept;
LzssSeekEntry get_lzss_seek_entry() noexcept;
void set_lzss_read_at_entry(LzssReadAtEntry entry) noexcept;
LzssReadAtEntry get_lzss_read_at_entry() noexcept;
void set_lzss_diagnostic_entry(LzssDiagnosticEntry entry) noexcept;
LzssDiagnosticEntry get_lzss_diagnostic_entry() noexcept;

const LzssInputState& lzss_input_state_497af0() noexcept;
void reset_lzss_input_state_497af0() noexcept;

std::uint32_t read_lzss_byte_41f9b0(void* resource) noexcept;
std::int32_t read_lzss_bits_41fa24(
    void* resource, std::int32_t count) noexcept;
std::int32_t read_lzss_code_41faba(void* resource) noexcept;
void decode_lzss_41fbd7(
    void* resource, std::uint8_t* output, std::int32_t size) noexcept;
bool read_lzss_resource_41fb35(
    void* resource, const char* path) noexcept;
bool load_lzss_window_41fb86(
    void* resource, const char* path) noexcept;
std::uint32_t decompress_lzss_resource_41fc89(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept;
std::uint32_t __fastcall decode_lzss_resource_41c350(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept;

}  // namespace caocao::native
