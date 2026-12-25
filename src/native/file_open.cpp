#include <caocao/native/file_open.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kCurrentDirectoryCapacity = 0x104U;
constexpr std::uint32_t kInvalidHandleValue = 0xFFFFFFFFU;
constexpr std::uint32_t kShareRead = 1U;
constexpr std::uint32_t kOpenExisting = 3U;
constexpr std::uint32_t kOpenAlways = 4U;
constexpr std::uint32_t kReadWriteAccess = 0xC0000000U;
constexpr std::uint32_t kFlagsAndAttributes = 0x80U;
constexpr std::uint32_t kLastRetryIndex = 5U;
constexpr std::uintptr_t kNativeGamePathBuffer = 0x00496E28U;

std::array<char, 0x1000> game_path_storage{};
constexpr char kPathSeparator[] = {static_cast<char>(0x5C), 0};

char* system_join_path(const char* prefix, const char* filename) noexcept {
  return build_game_path(prefix, filename);
}

std::uint32_t __stdcall system_get_current_directory(
    std::uint32_t capacity, char* buffer) noexcept {
  return ::GetCurrentDirectoryA(capacity, buffer);
}

void* __stdcall system_find_first_file(
    const char* path, NativeFindData* data) noexcept {
  return ::FindFirstFileA(
      path, reinterpret_cast<LPWIN32_FIND_DATAA>(data));
}

std::int32_t __stdcall system_find_close(void* handle) noexcept {
  return ::FindClose(static_cast<HANDLE>(handle)) != FALSE ? 1 : 0;
}

void* __stdcall system_create_file(
    const char* path, std::uint32_t desired_access, std::uint32_t share_mode,
    void* security_attributes, std::uint32_t creation_disposition,
    std::uint32_t flags_and_attributes, void* template_file) noexcept {
  return ::CreateFileA(
      path, desired_access, share_mode,
      static_cast<LPSECURITY_ATTRIBUTES>(security_attributes),
      creation_disposition, flags_and_attributes,
      static_cast<HANDLE>(template_file));
}

void* invalid_handle() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::intptr_t>(kInvalidHandleValue));
}

CurrentDirectoryPathDependencies current_directory_dependencies = {
    &system_get_current_directory,
    &system_join_path,
};

FileOpenDependencies open_dependencies = {
    &build_current_directory_path,
    &build_relative_path,
    &system_create_file,
};

FileFindDependencies find_dependencies = {
    &system_find_first_file,
    &system_find_close,
};

std::uint32_t desired_access_for_mode(std::uint16_t mode) noexcept {
  switch (mode) {
    case 1U:
    case 5U:
      return 0x40000000U;
    case 2U:
    case 6U:
      return 0xC0000000U;
    case 0U:
    case 3U:
    case 4U:
    default:
      return 0x80000000U;
  }
}

bool try_path_until_not_invalid(FileCreateEntry create_file, void*& handle,
                                FileNamePathEntry build_path,
                                const char* filename,
                                std::uint32_t desired_access) noexcept {
  std::uint32_t retry_index = 0;
  for (;;) {
    handle = create_file(build_path(filename), desired_access, kShareRead, nullptr,
                         kOpenExisting, kFlagsAndAttributes, nullptr);
    if (handle != invalid_handle()) return true;
    handle = nullptr;
    if (retry_index > kLastRetryIndex) return false;
    ++retry_index;
  }
}

}  // namespace

char* __cdecl append_zero_string_build_game_path(
    char* destination, const char* source) noexcept {
  char* const result = destination;
  while (*destination != '\0') ++destination;
  (void)copy_c_string(
      reinterpret_cast<std::uint8_t*>(destination),
      reinterpret_cast<const std::uint8_t*>(source));
  return result;
}

char* game_path_buffer() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<char*>(kNativeGamePathBuffer);
  }
  return game_path_storage.data();
}

char* __cdecl build_game_path(
    const char* prefix, const char* filename) noexcept {
  char* const path = game_path_buffer();
  if (prefix != nullptr) {
    (void)copy_c_string(
        reinterpret_cast<std::uint8_t*>(path),
        reinterpret_cast<const std::uint8_t*>(prefix));
    (void)append_zero_string_build_game_path(path, kPathSeparator);
  }
  (void)append_zero_string_build_game_path(path, filename);
  return path;
}

CurrentDirectoryPathDependencies&
current_directory_path_dependencies() noexcept {
  return current_directory_dependencies;
}

void reset_current_directory_path_dependencies() noexcept {
  current_directory_dependencies = {
      &system_get_current_directory,
      &system_join_path,
  };
}

char* __cdecl build_current_directory_path(
    const char* filename) noexcept {
  char directory[kCurrentDirectoryCapacity] = {};
  auto& current = current_directory_path_dependencies();
  (void)current.get_current_directory(kCurrentDirectoryCapacity, directory);
  return current.join_path(directory, filename);
}

char* __cdecl build_relative_path(const char* filename) noexcept {
  return current_directory_path_dependencies().join_path(".", filename);
}

FileOpenDependencies& file_open_dependencies() noexcept {
  return open_dependencies;
}

void reset_file_open_dependencies() noexcept {
  reset_current_directory_path_dependencies();
  open_dependencies = {
      &build_current_directory_path,
      &build_relative_path,
      &system_create_file,
  };
}

FileFindDependencies& file_find_dependencies() noexcept {
  return find_dependencies;
}

void reset_file_find_dependencies() noexcept {
  find_dependencies = {
      &system_find_first_file,
      &system_find_close,
  };
}

void reset_file_path_state() noexcept {
  game_path_storage.fill('\0');
  reset_file_open_dependencies();
  reset_file_find_dependencies();
}

std::uint32_t __cdecl query_file_size(const char* path) noexcept {
  NativeFindData data{};
  auto& dependencies = file_find_dependencies();
  const auto handle = dependencies.find_first_file(path, &data);
  std::uint32_t result = 0;
  if (handle != invalid_handle()) {
    if (data.file_size_high != 0) return 0;
    result = data.file_size_low;
  }
  if (handle != nullptr) (void)dependencies.find_close(handle);
  return result;
}

std::uint32_t __thiscall NativeFileHandle::open_file_with_retry(
    const char* filename, std::uint16_t mode) noexcept {
  if (handle != nullptr) return 1U;

  auto& dependencies = file_open_dependencies();
  const std::uint32_t desired_access = desired_access_for_mode(mode);
  (void)try_path_until_not_invalid(
      dependencies.create_file, handle, dependencies.current_directory_path,
      filename, desired_access);

  if (handle == nullptr) {
    if (desired_access == 0x40000000U) return 0U;
    if (!try_path_until_not_invalid(
            dependencies.create_file, handle, dependencies.relative_path,
            filename, desired_access)) {
      return 0U;
    }
  }
  return 1U;
}

std::uint32_t __thiscall NativeFileHandle::open_or_create_file(
    const char* filename) noexcept {
  if (handle != nullptr) return 1U;
  auto& dependencies = file_open_dependencies();
  handle = dependencies.create_file(
      filename, kReadWriteAccess, kShareRead, nullptr, kOpenAlways,
      kFlagsAndAttributes, nullptr);
  return handle == invalid_handle() ? 0U : 1U;
}

}  // namespace caocao::native
