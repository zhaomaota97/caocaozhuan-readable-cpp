#pragma once

#include <cstdint>

namespace caocao::native {

using ScenePersistOpenEntry = std::uint32_t (*)(
    void* handle, const char* path, std::uint16_t mode) noexcept;
using ScenePersistCreateEntry = std::uint32_t (*)(
    void* handle, const char* path) noexcept;
using ScenePersistPathEntry = char* (*)(const char* path) noexcept;
using ScenePersistReadEntry = std::uint32_t (*)(
    void* handle, void* destination, std::uint32_t size) noexcept;
using ScenePersistWriteEntry = std::uint32_t (*)(
    void* handle, const void* source, std::uint32_t size) noexcept;
using ScenePersistImportEntry = std::uint32_t (*)(
    void* object, const std::int16_t* fields) noexcept;
using ScenePersistExportEntry = std::uint32_t (*)(
    const void* object, std::uint16_t* fields) noexcept;
using ScenePersistHandleEntry = std::uint32_t (*)(void* handle) noexcept;

struct ScenePersistenceDependencies {
  ScenePersistOpenEntry open_file;
  ScenePersistCreateEntry create_file;
  ScenePersistPathEntry current_directory_path;
  ScenePersistReadEntry read_file;
  ScenePersistWriteEntry write_file;
  ScenePersistImportEntry import_fields;
  ScenePersistExportEntry export_fields;
  ScenePersistHandleEntry close_handle;
  ScenePersistHandleEntry release_handle;
};

ScenePersistenceDependencies& scene_persistence_dependencies() noexcept;
void reset_scene_persistence_dependencies() noexcept;

// Native function 0x00417A54. Read the native scene record directly into the
// supplied object with the exact 0x73 eight-field records, tail block, 0x800
// dwords and five-field trailer order, then return the trailer importer result.
std::uint32_t __fastcall load_scene_persistence_417a54(
    void* object, void*, const char* path) noexcept;

// Native function 0x00417C84. Write that same object to the supplied existing
// file, falling back through the current-directory path and 0x004190BB creation
// helper when the write-only open fails, and return the trailer write result.
std::uint32_t __fastcall save_scene_persistence_417c84(
    void* object, void*, const char* path) noexcept;

}  // namespace caocao::native
