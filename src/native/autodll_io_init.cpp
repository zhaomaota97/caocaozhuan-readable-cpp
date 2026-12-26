#include <caocao/native/autodll_io_init.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kInvalidHandle = 0xFFFFFFFFU;
constexpr std::uint8_t kInitialMode = 0x0AU;
constexpr std::uint32_t kCriticalSectionSpinCount = 0x0FA0U;

AutoDllIoInitializationState default_state{};

constexpr std::uintptr_t kNativeCapacityPreferredAddress = 0x1000A828U;
constexpr std::uintptr_t kNativeChunksPreferredAddress = 0x1000A840U;
std::uint32_t& capacity_value(AutoDllIoInitializationState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeCapacityPreferredAddress));
  }
  return state->capacity;
}

void*& chunk_value(
    AutoDllIoInitializationState* state,
    std::size_t index) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<void**>(autodll_native_address(kNativeChunksPreferredAddress) + index * sizeof(void*));
  }
  return state->chunks[index];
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
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      ::GetStdHandle(static_cast<DWORD>(selector))));
}

std::int32_t __stdcall default_set_handle_count(
    std::uint32_t count) noexcept {
  return ::SetHandleCount(count);
}

void __stdcall default_delete_critical_section(void* section) noexcept {
  ::DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

const AutoDllIoInitializationDependencies kDefaultDependencies = {
    &default_state,
    &default_get_startup_information,
    &default_get_file_type,
    &default_get_standard_handle,
    &default_set_handle_count,
    &allocate_autodll_with_new_handler,
    &initialize_autodll_critical_section_and_spin_count,
    &default_delete_critical_section,
    &free_autodll_block,
};

AutoDllIoInitializationDependencies dependencies = kDefaultDependencies;

AutoDllIoHandle* handles_in_chunk(void* chunk) noexcept {
  return static_cast<AutoDllIoHandle*>(chunk);
}

void initialize_chunk(void* chunk) noexcept {
  auto* handles = handles_in_chunk(chunk);
  for (std::uint32_t index = 0; index < kAutoDllIoHandlesPerChunk; ++index) {
    handles[index].os_handle = kInvalidHandle;
    handles[index].critical_section_initialization_count = 0U;
    handles[index].flags = 0U;
    handles[index].initial_mode = kInitialMode;
  }
}

std::uint32_t standard_handle_selector(std::uint32_t index) noexcept {
  if (index == 0U) return 0xFFFFFFF6U;
  return index == 1U ? 0xFFFFFFF5U : 0xFFFFFFF4U;
}

}  // namespace

AutoDllIoInitializationDependencies&
autodll_io_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_io_initialization_dependencies() noexcept {
  default_state = AutoDllIoInitializationState{};
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl initialize_autodll_io_handles() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto& capacity = capacity_value(&state);

  void* first_chunk = hooks.allocate_chunk(kAutoDllIoChunkBytes);
  if (first_chunk == nullptr) return -1;

  chunk_value(&state, 0) = first_chunk;
  capacity = kAutoDllInitialIoChunkCapacity;
  initialize_chunk(first_chunk);

  STARTUPINFOA information;
  hooks.get_startup_information(&information);
  if (information.cbReserved2 != 0U && information.lpReserved2 != nullptr) {
    auto* reserved = reinterpret_cast<std::uint8_t*>(information.lpReserved2);
    std::int32_t inherited_count = 0;
    std::memcpy(&inherited_count, reserved, sizeof(inherited_count));
    auto* inherited_flags = reserved + sizeof(inherited_count);
    auto* inherited_handles = reinterpret_cast<std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(inherited_flags) +
        static_cast<std::uint32_t>(inherited_count));

    if (inherited_count > static_cast<std::int32_t>(kAutoDllMaximumIoHandles)) {
      inherited_count = static_cast<std::int32_t>(kAutoDllMaximumIoHandles);
    }

    while (static_cast<std::int32_t>(capacity) < inherited_count) {
      void* chunk = hooks.allocate_chunk(kAutoDllIoChunkBytes);
      if (chunk == nullptr) {
        inherited_count = static_cast<std::int32_t>(capacity);
        break;
      }
      chunk_value(&state, capacity / kAutoDllIoHandlesPerChunk) = chunk;
      capacity += kAutoDllIoHandlesPerChunk;
      initialize_chunk(chunk);
    }

    for (std::int32_t index = 0; index < inherited_count; ++index) {
      const auto handle = inherited_handles[static_cast<std::uint32_t>(index)];
      const auto inheritance_flags =
          inherited_flags[static_cast<std::uint32_t>(index)];
      if (handle == kInvalidHandle || (inheritance_flags & 1U) == 0U) continue;
      if ((inheritance_flags & 8U) == 0U &&
          hooks.get_file_type(handle) == 0U) {
        continue;
      }

      auto* chunk = handles_in_chunk(chunk_value(
          &state,
          static_cast<std::uint32_t>(index) / kAutoDllIoHandlesPerChunk));
      auto& entry = chunk[static_cast<std::uint32_t>(index) %
                          kAutoDllIoHandlesPerChunk];
      entry.os_handle = handle;
      entry.flags = inheritance_flags;
      if (hooks.initialize_critical_section(
              entry.critical_section.data(), kCriticalSectionSpinCount) == 0U) {
        return -1;
      }
      ++entry.critical_section_initialization_count;
    }
  }

  auto* first_handles = handles_in_chunk(chunk_value(&state, 0));
  for (std::uint32_t index = 0; index < 3U; ++index) {
    auto& entry = first_handles[index];
    if (entry.os_handle != kInvalidHandle) {
      entry.flags |= 0x80U;
      continue;
    }

    entry.flags = 0x81U;
    const auto handle = hooks.get_standard_handle(
        standard_handle_selector(index));
    if (handle == kInvalidHandle) {
      entry.flags |= 0x40U;
      continue;
    }
    const auto file_type = hooks.get_file_type(handle);
    if (file_type == 0U) {
      entry.flags |= 0x40U;
      continue;
    }

    entry.os_handle = handle;
    const auto low_file_type = static_cast<std::uint8_t>(file_type);
    if (low_file_type == 2U) {
      entry.flags |= 0x40U;
    } else if (low_file_type == 3U) {
      entry.flags |= 8U;
    }
    if (hooks.initialize_critical_section(
            entry.critical_section.data(), kCriticalSectionSpinCount) == 0U) {
      return -1;
    }
    ++entry.critical_section_initialization_count;
  }

  (void)hooks.set_handle_count(capacity);
  return 0;
}

void __cdecl destroy_autodll_io_handles() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  for (std::size_t chunk_index = 0; chunk_index < state.chunks.size();
       ++chunk_index) {
    auto& chunk_pointer = chunk_value(&state, chunk_index);
    auto* chunk = handles_in_chunk(chunk_pointer);
    if (chunk != nullptr) {
      for (std::uint32_t index = 0; index < kAutoDllIoHandlesPerChunk;
           ++index) {
        if (chunk[index].critical_section_initialization_count == 0U) {
          continue;
        }
        hooks.delete_critical_section(chunk[index].critical_section.data());
      }
      hooks.free_chunk(chunk);
      chunk_pointer = nullptr;
    }
  }
}

}  // namespace caocao::native
