#include <caocao/native/special_terrain_assembly.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004aeb38U;
constexpr std::uintptr_t kGateImageContainer = 0x004ae4c8U;
constexpr std::uintptr_t kMapTileContainer = 0x004ae4a8U;
constexpr std::uintptr_t kGateResourceName = 0x0048bbb8U;
constexpr std::uintptr_t kTerrainRecords = 0x004b3d21U;
constexpr std::uint32_t kRecordCount = 0xfaU;
constexpr std::uint32_t kRecordStride = 5U;
constexpr std::uint32_t kSmallMarkerOffset = 8000U;
constexpr std::uint32_t kTerrainMapOffset = 0x640U;
constexpr std::uint32_t kTileBytes = 0x900U;

const std::uint8_t* __cdecl default_records() noexcept {
  return reinterpret_cast<const std::uint8_t*>(kTerrainRecords);
}

std::uint8_t __cdecl default_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

void __fastcall default_write_coordinate(
    std::uint8_t* coordinate, void*, std::uint8_t x,
    std::uint8_t y) noexcept {
  (void)set_configuration_pair(coordinate, x, y);
}

std::uint8_t* __fastcall default_resolve_buffer(
    void* owner, void*, std::uint32_t offset, std::uint32_t secondary,
    std::uint32_t alignment) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(owner, offset, secondary, alignment)));
}

void __fastcall default_begin_loader(void* loader, void*) noexcept {
  (void)clear_first_u32_and_return(loader);
}

bool __fastcall default_open_gate_resource(
    void* loader, void*, const std::uint32_t* filename) noexcept {
  return read_lzss_resource(
      loader, reinterpret_cast<const char*>(filename));
}

std::uint32_t __fastcall default_read_gate_entry(
    void* loader, void*, std::uint32_t entry,
    std::uint8_t* destination) noexcept {
  return decompress_lzss_resource(
      loader, static_cast<std::int32_t>(entry), destination);
}

std::uint32_t __fastcall default_finish_loader(void* loader, void*) noexcept {
  return close_owned_handle(
      reinterpret_cast<std::uint32_t*>(loader));
}

void __fastcall default_destroy_loader(void* loader, void*) noexcept {
  (void)destroy_action_record(
      reinterpret_cast<std::uint32_t*>(loader));
}

void __cdecl default_copy(
    const void* source, void* destination, std::uint32_t length) noexcept {
  copy_bytes(source, destination, length);
}

constexpr SpecialTerrainAssemblyDependencies kDefaultDependencies = {
    &default_records,
    &default_width,
    &default_height,
    &default_write_coordinate,
    &default_resolve_buffer,
    &default_begin_loader,
    &default_open_gate_resource,
    &default_read_gate_entry,
    &default_finish_loader,
    &default_destroy_loader,
    &default_copy,
};

SpecialTerrainAssemblyDependencies dependencies = kDefaultDependencies;

}  // namespace

SpecialTerrainAssemblyDependencies&
special_terrain_assembly_dependencies() noexcept {
  return dependencies;
}

void reset_special_terrain_assembly_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl assemble_special_terrain_records() noexcept {
  auto& hooks = special_terrain_assembly_dependencies();
  const auto* const records = hooks.records();
  const auto map_width = hooks.width();
  const auto map_height = hooks.height();

  for (std::uint32_t record_index = 0; record_index < kRecordCount;
       ++record_index) {
    const auto* const record = records + record_index * kRecordStride;
    std::uint8_t coordinate[2] = {};
    hooks.write_coordinate(coordinate, nullptr, record[0], record[1]);
    const auto x = static_cast<std::int32_t>(coordinate[0]);
    const auto y = static_cast<std::int32_t>(coordinate[1]);
    const auto asset = record[4];
    if (asset == 0xffU) continue;

    if (asset < 4U) {
      auto* const map = hooks.resolve_buffer(
          reinterpret_cast<void*>(kMapContainer), nullptr, 0U, 0U, 4U);
      map[kSmallMarkerOffset + x + y * map_width] = asset;
    } else {
      std::array<std::uint8_t, 0x104> loader{};
      hooks.begin_loader(loader.data(), nullptr);
      hooks.open_gate_resource(
          loader.data(), nullptr,
          reinterpret_cast<const std::uint32_t*>(kGateResourceName));
      auto* const image = hooks.resolve_buffer(
          reinterpret_cast<void*>(kGateImageContainer), nullptr, 0U, 0U, 4U);
      hooks.read_gate_entry(
          loader.data(), nullptr,
          static_cast<std::uint32_t>(static_cast<std::int32_t>(asset) * 2 - 8),
          image);
      hooks.finish_loader(loader.data(), nullptr);

      auto* destination = hooks.resolve_buffer(
          reinterpret_cast<void*>(kGateImageContainer), nullptr, 0U, 0U, 4U);
      for (std::int32_t offset_y = -1; offset_y < 2; ++offset_y) {
        for (std::int32_t offset_x = -1; offset_x < 2; ++offset_x) {
          const auto source_x = x + offset_x;
          const auto source_y = y + offset_y;
          if (source_x >= 0 && source_x < map_width && source_y >= 0 &&
              source_y < map_height) {
            const auto tile_offset =
                static_cast<std::uint32_t>(
                    (source_y * map_width + source_x) * kTileBytes);
            auto* const source = hooks.resolve_buffer(
                reinterpret_cast<void*>(kMapTileContainer), nullptr,
                tile_offset, 0U, 4U);
            // The recovered copy wrapper passes its first argument through
            // as the source and its second as the destination.
            hooks.copy(destination, source, kTileBytes);
          }
          destination += kTileBytes;
        }
      }
      hooks.destroy_loader(loader.data(), nullptr);
    }

    auto* const map = hooks.resolve_buffer(
        reinterpret_cast<void*>(kMapContainer), nullptr, 0U, 0U, 4U);
    map[kTerrainMapOffset + x + y * map_width] = record[2];
  }
}

}  // namespace caocao::native
