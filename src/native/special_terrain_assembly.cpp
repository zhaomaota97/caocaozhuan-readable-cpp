#include <caocao/native/special_terrain_assembly.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004aeb38U;
constexpr std::uintptr_t kGateImageContainer = 0x004ae4c8U;
constexpr std::uintptr_t kMapTileContainer = 0x004ae4a8U;
constexpr std::uintptr_t kGateResourceName = 0x0048bbb8U;
constexpr std::uint32_t kRecordCount = 0xfaU;
constexpr std::uint32_t kRecordStride = 5U;
constexpr std::uint32_t kSmallMarkerOffset = 8000U;
constexpr std::uint32_t kTerrainMapOffset = 0x640U;
constexpr std::uint32_t kTileBytes = 0x900U;

const std::uint8_t* __cdecl unavailable_records() noexcept {
  static constexpr std::array<std::uint8_t, kRecordCount * kRecordStride>
      records = [] {
        std::array<std::uint8_t, kRecordCount * kRecordStride> value{};
        for (std::uint32_t index = 0; index < kRecordCount; ++index) {
          value[index * kRecordStride + 4U] = 0xffU;
        }
        return value;
      }();
  return records.data();
}

std::uint8_t __cdecl unavailable_dimension() noexcept { return 0U; }
void __fastcall unavailable_coordinate(
    std::uint8_t* coordinate, void*, std::uint8_t x,
    std::uint8_t y) noexcept {
  coordinate[0] = x;
  coordinate[1] = y;
}
std::uint8_t* __fastcall unavailable_buffer(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return nullptr;
}
void __fastcall unavailable_begin(void*, void*) noexcept {}
bool __fastcall unavailable_open(void*, void*, const std::uint32_t*) noexcept {
  return false;
}
std::uint32_t __fastcall unavailable_read(
    void*, void*, std::uint32_t, std::uint8_t*) noexcept {
  return 0U;
}
std::uint32_t __fastcall unavailable_finish(void*, void*) noexcept {
  return 0U;
}
void __fastcall unavailable_destroy(void*, void*) noexcept {}
void __cdecl unavailable_copy(const void*, void*, std::uint32_t) noexcept {}

constexpr SpecialTerrainAssemblyDependencies kDefaultDependencies = {
    &unavailable_records,
    &unavailable_dimension,
    &unavailable_dimension,
    &unavailable_coordinate,
    &unavailable_buffer,
    &unavailable_begin,
    &unavailable_open,
    &unavailable_read,
    &unavailable_finish,
    &unavailable_destroy,
    &unavailable_copy,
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
