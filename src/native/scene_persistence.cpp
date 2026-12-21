#include <caocao/native/scene_persistence.hpp>

#include <caocao/native/file_open.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kRecordCount = 0x73U;
constexpr std::size_t kRecordSize = 0x40U;
constexpr std::size_t kRecordBase = 0x2044U;
constexpr std::size_t kDwordCount = 0x800U;
constexpr std::size_t kDwordBase = 0x38U;

constexpr std::array<std::size_t, 8> kRecordOffsets = {
    0x00U, 0x04U, 0x05U, 0x08U, 0x0CU, 0x0EU, 0x10U, 0x11U};
constexpr std::array<std::uint32_t, 8> kRecordSizes = {
    4U, 1U, 1U, 4U, 1U, 2U, 1U, 1U};

std::uint32_t default_open_file(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  return reinterpret_cast<NativeFileHandle*>(handle)
      ->open_file_with_retry_418f5c(path, mode);
}

std::uint32_t default_create_file(
    void* handle, const char* path) noexcept {
  return reinterpret_cast<NativeFileHandle*>(handle)
      ->open_or_create_file_4190bb(path);
}

char* default_current_directory_path(const char* path) noexcept {
  return build_current_directory_path_418ed4(path);
}

std::uint32_t default_read_file(
    void* handle, void* destination, std::uint32_t size) noexcept {
  return forward_419167(
      handle, nullptr,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(destination)),
      size);
}

std::uint32_t default_write_file(
    void* handle, const void* source, std::uint32_t size) noexcept {
  return forward_41927d(
      handle, nullptr,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(source)),
      size);
}

std::uint32_t default_import_fields(
    void* object, const std::int16_t* fields) noexcept {
  return import_short_fields_410506(object, fields);
}

std::uint32_t default_export_fields(
    const void* object, std::uint16_t* fields) noexcept {
  return export_short_fields_410470(object, fields);
}

std::uint32_t default_close_handle(void* handle) noexcept {
  return close_owned_handle_4192c5(
      static_cast<std::uint32_t*>(handle));
}

std::uint32_t default_release_handle(void* handle) noexcept {
  return release_owned_handle_418f49(
      static_cast<std::uint32_t*>(handle));
}

constexpr ScenePersistenceDependencies kDefaultDependencies = {
    &default_open_file,
    &default_create_file,
    &default_current_directory_path,
    &default_read_file,
    &default_write_file,
    &default_import_fields,
    &default_export_fields,
    &default_close_handle,
    &default_release_handle,
};

ScenePersistenceDependencies dependencies = kDefaultDependencies;

std::uint8_t* object_byte(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void read_records(
    void* handle, std::uint8_t* object, ScenePersistReadEntry read_file) noexcept {
  for (std::size_t record = 0; record < kRecordCount; ++record) {
    for (std::size_t field = 0; field < kRecordOffsets.size(); ++field) {
      (void)read_file(handle,
          object + kRecordBase + record * kRecordSize + kRecordOffsets[field],
          kRecordSizes[field]);
    }
  }
}

void write_records(
    void* handle, const std::uint8_t* object,
    ScenePersistWriteEntry write_file) noexcept {
  for (std::size_t record = 0; record < kRecordCount; ++record) {
    for (std::size_t field = 0; field < kRecordOffsets.size(); ++field) {
      (void)write_file(handle,
          object + kRecordBase + record * kRecordSize + kRecordOffsets[field],
          kRecordSizes[field]);
    }
  }
}

}  // namespace

ScenePersistenceDependencies& scene_persistence_dependencies() noexcept {
  return dependencies;
}

void reset_scene_persistence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall load_scene_persistence_417a54(
    void* object, void*, const char* path) noexcept {
  auto& access = scene_persistence_dependencies();
  std::array<std::uint32_t, 1> handle{0U};
  auto* const bytes = static_cast<std::uint8_t*>(object);

  (void)access.open_file(handle.data(), path, 2U);
  read_records(handle.data(), bytes, access.read_file);
  (void)access.read_file(handle.data(), bytes + 0x3D10U, 0x181U);
  (void)access.read_file(handle.data(), bytes + 0x3D0EU, 1U);
  (void)access.read_file(handle.data(), bytes + 0x3D0FU, 1U);
  (void)access.read_file(handle.data(), bytes + 0x3D04U, 8U);
  for (std::size_t index = 0; index < kDwordCount; ++index) {
    (void)access.read_file(
        handle.data(), bytes + kDwordBase + index * 4U, 4U);
  }
  (void)access.read_file(handle.data(), bytes + 0x2038U, 4U);
  (void)access.read_file(handle.data(), bytes + 0x203CU, 4U);

  std::array<std::int16_t, 8> trailer{};
  (void)access.read_file(handle.data(), trailer.data(), 10U);
  const auto imported = access.import_fields(object, trailer.data());
  (void)access.close_handle(handle.data());
  (void)access.release_handle(handle.data());
  return imported;
}

std::uint32_t __fastcall save_scene_persistence_417c84(
    void* object, void*, const char* path) noexcept {
  auto& access = scene_persistence_dependencies();
  std::array<std::uint32_t, 1> handle{0U};
  auto* const bytes = static_cast<const std::uint8_t*>(object);

  if (access.open_file(handle.data(), path, 1U) == 0U) {
    (void)access.create_file(
        handle.data(), access.current_directory_path(path));
  }

  write_records(handle.data(), bytes, access.write_file);
  (void)access.write_file(handle.data(), bytes + 0x3D10U, 0x181U);
  (void)access.write_file(handle.data(), bytes + 0x3D0EU, 1U);
  (void)access.write_file(handle.data(), bytes + 0x3D0FU, 1U);
  (void)access.write_file(handle.data(), bytes + 0x3D04U, 8U);
  for (std::size_t index = 0; index < kDwordCount; ++index) {
    (void)access.write_file(
        handle.data(), bytes + kDwordBase + index * 4U, 4U);
  }
  (void)access.write_file(handle.data(), bytes + 0x2038U, 4U);
  (void)access.write_file(handle.data(), bytes + 0x203CU, 4U);

  std::array<std::uint16_t, 8> trailer{};
  const auto trailer_size =
      access.export_fields(object, trailer.data());
  const auto written =
      access.write_file(handle.data(), trailer.data(), trailer_size);
  (void)access.close_handle(handle.data());
  (void)access.release_handle(handle.data());
  return written;
}

}  // namespace caocao::native
