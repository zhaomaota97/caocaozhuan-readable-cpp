#pragma once

#include <cstdint>

namespace caocao::native {

using ResourceRecordCopyEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t offset,
    void* destination, std::uint32_t byte_count) noexcept;

struct ResourceRecordLoaderDependencies {
  ResourceRecordCopyEntry copy_419184;
};

ResourceRecordLoaderDependencies&
resource_record_loader_dependencies() noexcept;
void reset_resource_record_loader_dependencies() noexcept;

// Native function 0x0040BF56. Copy one 200-byte record from fixed resource
// object 0x004AE4BC and append a zero byte to the destination buffer.
void __cdecl load_resource_record_40bf56(
    void* destination, std::uint32_t record_index) noexcept;

// Native function 0x0040BF82. Load record index + 0x96 when index < 0x44.
void __cdecl load_resource_records_96_40bf82(
    void* destination, std::uint32_t record_index) noexcept;

// Native function 0x0040BFA4. Load record index + 0xFA when index <= 0x3A.
void __cdecl load_resource_records_fa_40bfa4(
    void* destination, std::uint32_t record_index) noexcept;

// Native function 0x0040BFC6. Load record index + 0x15E when index < 0x35.
void __cdecl load_resource_records_15e_40bfc6(
    void* destination, std::uint32_t record_index) noexcept;

// Native function 0x0040BFE8. Load record index + 0x1C2 when index < 0xAE.
void __cdecl load_resource_records_1c2_40bfe8(
    void* destination, std::uint32_t record_index) noexcept;

// Native function 0x0040C00D. Load record index + 0x28A when index < 0x1A.
void __cdecl load_resource_records_28a_40c00d(
    void* destination, std::uint32_t record_index) noexcept;

}  // namespace caocao::native
