#include <caocao/native/koeicda_io_init.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kInvalidHandle = 0xffffffffU;
constexpr std::uint8_t kInitialMode = 0x0aU;
constexpr std::uint32_t kSpinCount = 4000U;
constexpr std::uint32_t kBlockBytes = 0x480U;
constexpr std::uintptr_t kNativeCapacityPreferredAddress = 0x10009008U;
constexpr std::uintptr_t kNativeBlocksPreferredAddress = 0x10009020U;

std::uint32_t io_capacity = 0U;

std::uint32_t& io_capacity_value(std::uint32_t* configured) noexcept {
  if (configured == &io_capacity && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeCapacityPreferredAddress));
  }
  return *configured;
}

void** io_blocks_value(
    std::array<void*, kKoeicdaIoHandleChunkCount>* configured) noexcept {
  if (configured == &koeicda_crt_io_blocks_fallback() &&
      native_image_is_mapped()) {
    return reinterpret_cast<void**>(
        koeicda_native_address(kNativeBlocksPreferredAddress));
  }
  return configured->data();
}

std::uint32_t native_address(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

void __stdcall default_get_startup_information(void* information) noexcept {
  ::GetStartupInfoA(static_cast<STARTUPINFOA*>(information));
}

std::uint32_t __stdcall default_get_file_type(
    std::uint32_t handle) noexcept {
  return ::GetFileType(reinterpret_cast<HANDLE>(
      static_cast<std::uintptr_t>(handle)));
}

std::uint32_t __stdcall default_get_standard_handle(
    std::uint32_t selector) noexcept {
  return native_address(::GetStdHandle(static_cast<DWORD>(selector)));
}

std::int32_t __stdcall default_set_handle_count(
    std::uint32_t count) noexcept {
  return ::SetHandleCount(count);
}

KoeicdaIoInitDependencies make_default_dependencies() noexcept {
  return {
      &malloc_with_runtime_new_mode,
      &initialize_critical_section_and_spin_count,
      &default_get_startup_information,
      &default_get_file_type,
      &default_get_standard_handle,
      &default_set_handle_count,
      &io_capacity,
      &koeicda_crt_io_blocks_fallback(),
  };
}

KoeicdaIoInitDependencies dependencies = make_default_dependencies();

KoeicdaIoStreamRecord* block_records(std::uint32_t block_index) noexcept {
  return static_cast<KoeicdaIoStreamRecord*>(
      io_blocks_value(dependencies.blocks)[block_index]);
}

void initialize_block(void* memory) noexcept {
  auto* records = static_cast<KoeicdaIoStreamRecord*>(memory);
  for (std::uint32_t index = 0; index < kKoeicdaIoHandlesPerChunk; ++index) {
    records[index] = {};
    records[index].handle = kInvalidHandle;
    records[index].initial_mode = kInitialMode;
  }
}

}  // namespace

KoeicdaIoInitDependencies& koeicda_io_init_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_io_init_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    io_capacity = 0U;
    koeicda_crt_io_blocks_fallback().fill(nullptr);
  }
  dependencies = make_default_dependencies();
}

const KoeicdaIoStreamRecord* koeicda_io_stream(
    std::uint32_t index) noexcept {
  if (index >= io_capacity_value(dependencies.capacity)) return nullptr;
  return block_records(index / kKoeicdaIoHandlesPerChunk) +
         index % kKoeicdaIoHandlesPerChunk;
}

int __cdecl initialize_io_streams() noexcept {
  auto& hooks = dependencies;
  auto& capacity = io_capacity_value(hooks.capacity);
  auto* const blocks = io_blocks_value(hooks.blocks);

  const auto first_block = hooks.allocate(kBlockBytes);
  if (first_block == nullptr) return -1;
  blocks[0] = first_block;
  capacity = kKoeicdaIoHandlesPerChunk;
  initialize_block(first_block);

  STARTUPINFOA information{};
  hooks.get_startup_information(&information);
  if (information.cbReserved2 != 0U && information.lpReserved2 != nullptr) {
    auto* reserved = static_cast<std::uint8_t*>(information.lpReserved2);
    std::int32_t reserved_count = 0;
    std::memcpy(&reserved_count, reserved, sizeof(reserved_count));
    auto* flags = reserved + sizeof(reserved_count);
    auto* handles = reserved + sizeof(reserved_count) +
                    static_cast<std::uint32_t>(reserved_count);
    std::int32_t import_count = reserved_count;
    if (import_count > 0x7ff) {
      import_count = static_cast<std::int32_t>(kKoeicdaIoMaximumHandles);
    }

    while (static_cast<std::int32_t>(capacity) < import_count) {
      const auto block = hooks.allocate(kBlockBytes);
      if (block == nullptr) {
        import_count = static_cast<std::int32_t>(capacity);
        break;
      }
      capacity += kKoeicdaIoHandlesPerChunk;
      blocks[capacity / kKoeicdaIoHandlesPerChunk - 1U] = block;
      initialize_block(block);
    }

    for (std::int32_t index = 0; index < import_count; ++index) {
      std::uint32_t handle = kInvalidHandle;
      std::memcpy(&handle,
                  handles + static_cast<std::uint32_t>(index) * 4U,
                  sizeof(handle));
      const auto inherited_flags = flags[static_cast<std::uint32_t>(index)];
      if (handle == kInvalidHandle || (inherited_flags & 1U) == 0U ||
          ((inherited_flags & 8U) == 0U &&
           hooks.get_file_type(handle) == 0U)) {
        continue;
      }

      auto* record = block_records(
          static_cast<std::uint32_t>(index) / kKoeicdaIoHandlesPerChunk) +
          static_cast<std::uint32_t>(index) % kKoeicdaIoHandlesPerChunk;
      record->handle = handle;
      record->flags = inherited_flags;
      if (hooks.initialize_critical_section(
              record->critical_section.data(), kSpinCount) == 0) {
        return -1;
      }
      ++record->marker;
    }
  }

  for (std::uint32_t index = 0; index < 3U; ++index) {
    auto* record = block_records(0U) + index;
    if (record->handle != kInvalidHandle) {
      record->flags |= 0x80U;
      continue;
    }

    record->flags = 0x81U;
    const auto selector = index == 0U
        ? 0xfffffff6U
        : (index == 1U ? 0xfffffff5U : 0xfffffff4U);
    const auto handle = hooks.get_standard_handle(selector);
    if (handle == kInvalidHandle) {
      record->flags |= 0x40U;
      continue;
    }
    const auto file_type = hooks.get_file_type(handle);
    if (file_type == 0U) {
      record->flags |= 0x40U;
      continue;
    }

    record->handle = handle;
    const auto file_type_low = file_type & 0xffU;
    if (file_type_low == 2U) {
      record->flags |= 0x40U;
    } else if (file_type_low == 3U) {
      record->flags |= 8U;
    }
    if (hooks.initialize_critical_section(
            record->critical_section.data(), kSpinCount) == 0) {
      return -1;
    }
    ++record->marker;
  }

  (void)hooks.set_handle_count(capacity);
  return 0;
}

}  // namespace caocao::native
