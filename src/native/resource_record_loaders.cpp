#include <caocao/native/resource_record_loaders.hpp>

#include <caocao/native/object_table_lifecycles.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstring>
#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_resource_record(
    void* receiver, void*, std::uint32_t offset,
    void* destination, std::uint32_t byte_count) noexcept {
  auto& storage = object_table_storage();
  const auto native_address = reinterpret_cast<std::uintptr_t>(receiver);
  const auto storage_address =
      reinterpret_cast<std::uintptr_t>(storage.data());
  if (native_address >= storage_address &&
      native_address < storage_address + storage.size()) {
    receiver = storage.data() + (native_address - storage_address);
  }
  if (receiver == nullptr) return 0U;

  std::uintptr_t handle_value = 0U;
  std::memcpy(&handle_value, receiver, sizeof(handle_value));
  const auto handle = reinterpret_cast<HANDLE>(handle_value);
  if (handle == nullptr || handle == INVALID_HANDLE_VALUE) return 0U;

  (void)::SetFilePointer(handle, static_cast<LONG>(offset), nullptr, FILE_BEGIN);
  DWORD bytes_read = 0U;
  for (std::uint32_t retry = 0U; retry <= 6U; ++retry) {
    if (::ReadFile(handle, destination, byte_count, &bytes_read, nullptr)) {
      return bytes_read;
    }
  }
  return 0U;
}

constexpr ResourceRecordLoaderDependencies kDefaultDependencies = {
    &default_read_resource_record,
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

void __cdecl load_resource_record(
    void* destination, std::uint32_t record_index) noexcept {
  (void)resource_record_loader_dependencies().copy_resource_record_loader_dependencies(
      fixed_resource_object(), nullptr, record_index * 200U,
      destination, 200U);
  static_cast<std::uint8_t*>(destination)[200] = 0;
}

void __cdecl load_resource_records_96(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0x44U) {
    load_resource_record(destination, record_index + 0x96U);
  }
}

void __cdecl load_resource_records_fa(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index <= 0x3AU) {
    load_resource_record(destination, record_index + 0xFAU);
  }
}

void __cdecl load_resource_records_15e(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0x35U) {
    load_resource_record(destination, record_index + 0x15EU);
  }
}

void __cdecl load_resource_records_1c2(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0xAEU) {
    load_resource_record(destination, record_index + 0x1C2U);
  }
}

void __cdecl load_resource_records_28a(
    void* destination, std::uint32_t record_index) noexcept {
  if (record_index < 0x1AU) {
    load_resource_record(destination, record_index + 0x28AU);
  }
}

}  // namespace caocao::native
