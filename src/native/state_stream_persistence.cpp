#include <caocao/native/state_stream_persistence.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/record_stream_codecs.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitStreamContainer = 0x004AF490U;
constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uintptr_t kNativeTitleText = 0x00496CA0U;
constexpr std::uint32_t kClassRecordCount = 0x73U;
constexpr std::uint32_t kMapBlockSize = 0x640U;
constexpr std::uint32_t kMapBlockOffset = 0xC80U;
constexpr std::uint32_t kPayloadSize = 0x1703U;

std::array<std::uint8_t, 0x5000> unit_stream_container{};
std::array<char, 0x100> title_text{};

void __cdecl default_update_cursor(std::int32_t cursor) noexcept {
  update_game_window_cursor(cursor);
}

std::uint32_t __fastcall default_lookup(
    void* container, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(container);
  if (address == kUnitStreamContainer && !native_image_is_mapped()) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        unit_stream_container.data() + offset));
  }
  if (address == kMapContainer) {
    (void)first_index;
    (void)count;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<std::uint8_t*>(map_container_data()) +
        offset));
  }
  return container_extent_pointer(
      container, offset, first_index, count);
}

std::uint32_t __fastcall default_read_file(
    void* file, void*, std::uint32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  seek_file(file, nullptr, static_cast<std::int32_t>(offset), 0U);
  return read_file_default_read_file(file, nullptr, buffer, bytes);
}

std::uint32_t __fastcall default_write_file(
    void* file, void*, std::uint32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  return write_file_at(
      file, nullptr, static_cast<std::int32_t>(offset), buffer, bytes);
}

std::uint8_t __fastcall default_record_byte(
    const void* record, void*) noexcept {
  (void)record;
  return record_byte_2c(differential_action_record(0U));
}

const char* __cdecl default_title_text() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<const char*>(kNativeTitleText);
  }
  return title_text.data();
}

void __cdecl default_copy(const void* source, void* destination,
                          std::uint32_t bytes) noexcept {
  copy_bytes(source, destination, bytes);
}

std::uint8_t* __fastcall default_write_unit(
    void* object, void* unused_edx, std::uint8_t* output) noexcept {
  return write_unit_state(object, unused_edx, output);
}

std::uint8_t* __fastcall default_read_unit(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept {
  return read_unit_state(object, unused_edx, input);
}

std::uint8_t* __fastcall default_write_class(
    void* object, void* unused_edx, std::uint8_t* output) noexcept {
  return write_class_state(object, unused_edx, output);
}

std::uint8_t* __fastcall default_read_class(
    void* object, void* unused_edx, const std::uint8_t* input) noexcept {
  return read_class_state(object, unused_edx, input);
}

constexpr StateStreamPersistenceDependencies kDefaultDependencies = {
    &default_update_cursor,
    &default_lookup,
    &default_read_file,
    &default_write_file,
    &default_record_byte,
    &default_title_text,
    &default_copy,
    &string_copy,
    &default_write_unit,
    &default_read_unit,
    &default_write_class,
    &default_read_class,
};

StateStreamPersistenceDependencies dependencies = kDefaultDependencies;

std::uint32_t lookup_offset(
    StateStreamPersistenceDependencies& access, std::uintptr_t container,
    std::uint32_t offset) noexcept {
  return access.lookup_draw_action_value_record(
      reinterpret_cast<void*>(container), nullptr, offset, 0U, 4U);
}

}  // namespace

StateStreamPersistenceDependencies&
state_stream_persistence_dependencies() noexcept {
  return dependencies;
}

void reset_state_stream_persistence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall write_state_stream(
    void* object, void* unused_edx, void* file) noexcept {
  auto& access = state_stream_persistence_dependencies();
  access.update_cursor_write_state_stream(0x0E);
  auto* const buffer = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(lookup_offset(
          access, kUnitStreamContainer, 0U)));
  buffer[0] = 5;
  buffer[1] = access.record_byte(
      reinterpret_cast<const void*>(0x004A1B68U), nullptr);
  buffer[2] = static_cast<std::uint8_t>(
      static_cast<const std::uint8_t*>(object)[2] + 1U);
  (void)access.string_copy(
      reinterpret_cast<char*>(buffer + 5), access.title_text());

  auto* cursor = access.write_unit(object, unused_edx, buffer + 0x23);
  for (std::uint32_t index = 0; index < kClassRecordCount; ++index) {
    cursor = access.write_class(
        differential_unit_record(index), nullptr, cursor);
  }

  auto* const map = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(lookup_offset(
          access, kMapContainer, kMapBlockOffset)));
  access.copy_preview_action_special_image(map, cursor, kMapBlockSize);
  const auto bytes = static_cast<std::uint32_t>(
      kMapBlockSize + (cursor - buffer));
  (void)access.write_file_state_stream_persistence_dependencies(file, nullptr, 0U, buffer, bytes);
  access.update_cursor_write_state_stream(0);
}

void __fastcall read_state_stream(
    void* object, void* unused_edx, void* file) noexcept {
  auto& access = state_stream_persistence_dependencies();
  access.update_cursor_write_state_stream(0x0E);
  auto* const buffer = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(lookup_offset(
          access, kUnitStreamContainer, 0U)));
  (void)access.read_file_state_stream_persistence_dependencies(file, nullptr, 0U, buffer, 0x5000U);

  auto* cursor = access.read_unit(object, unused_edx, buffer + 0x23);
  for (std::uint32_t index = 0; index < kClassRecordCount; ++index) {
    cursor = access.read_class(
        differential_unit_record(index), nullptr, cursor);
  }

  auto* const map = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(lookup_offset(
          access, kMapContainer, kMapBlockOffset)));
  access.copy_preview_action_special_image(cursor, map, kMapBlockSize);
  access.update_cursor_write_state_stream(0);
}

}  // namespace caocao::native
