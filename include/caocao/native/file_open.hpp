#pragma once

#include <cstdint>

namespace caocao::native {

using FileCurrentDirectoryEntry = std::uint32_t(__stdcall*)(
    std::uint32_t capacity, char* buffer) noexcept;
using FileCreateEntry = void*(__stdcall*)(
    const char* path, std::uint32_t desired_access, std::uint32_t share_mode,
    void* security_attributes, std::uint32_t creation_disposition,
    std::uint32_t flags_and_attributes, void* template_file) noexcept;
using FilePathJoinEntry = char*(__cdecl*)(
    const char* prefix, const char* filename) noexcept;
using FileNamePathEntry = char*(__cdecl*)(const char* filename) noexcept;

// Native function 0x004811A0: append a zero-terminated byte string to another
// zero-terminated byte string and return the original destination pointer.
char* __cdecl append_zero_string_4811a0(
    char* destination, const char* source) noexcept;

// Native function 0x00418E90: build a path in fixed global buffer 0x496E28.
// A non-null prefix is copied first and followed by the fixed backslash at
// 0x48B3FC; the filename is always appended. The buffer is not cleared when
// the prefix is null, matching the native global persistence.
char* __cdecl build_game_path_418e90(
    const char* prefix, const char* filename) noexcept;

struct CurrentDirectoryPathDependencies {
  FileCurrentDirectoryEntry get_current_directory;
  FilePathJoinEntry join_path;
};

CurrentDirectoryPathDependencies& current_directory_path_dependencies() noexcept;
void reset_current_directory_path_dependencies() noexcept;

// Native function 0x00418ED4: query up to 0x104 current-directory bytes, ignore
// the query result, and join the unmodified stack buffer with the filename.
char* __cdecl build_current_directory_path_418ed4(
    const char* filename) noexcept;

// Native function 0x00418F06: copy the fixed relative-directory string . and
// join it with the filename through 0x00418E90.
char* __cdecl build_relative_path_418f06(const char* filename) noexcept;

struct FileOpenDependencies {
  FileNamePathEntry current_directory_path;
  FileNamePathEntry relative_path;
  FileCreateEntry create_file;
};

FileOpenDependencies& file_open_dependencies() noexcept;
void reset_file_open_dependencies() noexcept;

char* game_path_buffer_496e28() noexcept;
void reset_file_path_state() noexcept;

// Native function 0x00418F5C. The object address is the handle holder in ECX;
// its first dword is the opened handle. Modes 0/3/4/default request GENERIC_READ, 1/5
// request GENERIC_WRITE, and 2/6 request read-write access. A new file uses
// OPEN_EXISTING, share-read, flags 0x80 and no template. Each path receives
// seven CreateFileA attempts: indices zero through six. A failed read-only
// current-directory path falls back to the fixed relative path; write-only
// modes do not. The function returns one when a holder is already populated,
// otherwise reports whether opening succeeded.
struct NativeFileHandle {
  void* handle;

  std::uint32_t __thiscall open_file_with_retry_418f5c(
      const char* filename, std::uint16_t mode) noexcept;

  std::uint32_t __thiscall open_or_create_file_4190bb(
      const char* filename) noexcept;
};

}  // namespace caocao::native
