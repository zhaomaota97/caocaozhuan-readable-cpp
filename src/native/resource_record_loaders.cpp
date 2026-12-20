#include <caocao/native/resource_record_loaders.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_copy(
    void*, void*, std::uint32_t, void*, std::uint32_t) noexcept {
  return 0;
}

constexpr ResourceRecordLoaderDependencies kDefaultDependencies = {
    &unavailable_copy,
};

ResourceRecordLoaderDependencies dependencies = kDefaultDependencies;

void* fixed_resource_object() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AE4BCU));
}

}  // namespace

ResourceRecordLoaderDependencies&
resource_record_loader_dependencies() noexcept {
  return dependencies;
}

void reset_resource_record_loader_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl load_resource_record_40bf56(
    void* destination, std::uint32_t record_index) noexcept {
  (void)resource_record_loader_dependencies().copy_419184(
      fixed_resource_object(), nullptr, record_index * 200U,
      destination, 200U);
  static_cast<std::uint8_t*>(destination)[200] = 0;
}

void __cdecl load_resource_records_96_40bf82(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0x44U) {
    load_resource_record_40bf56(destination, record_index + 0x96U);
  }
}

void __cdecl load_resource_records_fa_40bfa4(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index <= 0x3AU) {
    load_resource_record_40bf56(destination, record_index + 0xFAU);
  }
}

void __cdecl load_resource_records_15e_40bfc6(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0x35U) {
    load_resource_record_40bf56(destination, record_index + 0x15EU);
  }
}

void __cdecl load_resource_records_1c2_40bfe8(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0xAEU) {
    load_resource_record_40bf56(destination, record_index + 0x1C2U);
  }
}

void __cdecl load_resource_records_28a_40c00d(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0x1AU) {
    load_resource_record_40bf56(destination, record_index + 0x28AU);
  }
}

}  // namespace caocao::native
