#pragma once

#include <caocao/native/special_terrain_assembly.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace special_terrain_assembly_test_support {

struct Entry {
  std::uint8_t index{};
  std::uint8_t x{};
  std::uint8_t y{};
  std::uint8_t tile{};
  std::uint8_t overlay{};
  std::uint8_t asset{};
};

struct Vector {
  std::string name;
  std::uint8_t width{};
  std::uint8_t height{};
  std::vector<Entry> entries;
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0xfa * 5> records{};
  std::array<std::uint8_t, 0x10000> map{};
  std::array<std::uint8_t, 0x5100> image{};
  std::array<std::uint8_t, 0x900 * 16> tiles{};
  std::string trace;
  unsigned coordinate_count = 0;
};

inline Fixture fixture;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xffU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) { fixture.trace += text + ';'; }

inline const std::uint8_t* __cdecl records() noexcept {
  return fixture.records.data();
}
inline std::uint8_t __cdecl width() noexcept { return fixture.vector.width; }
inline std::uint8_t __cdecl height() noexcept { return fixture.vector.height; }

inline void __fastcall write_coordinate(
    std::uint8_t* coordinate, void*, std::uint8_t x,
    std::uint8_t y) noexcept {
  ++fixture.coordinate_count;
  coordinate[0] = x;
  coordinate[1] = y;
}

inline std::uint8_t* __fastcall resolve_buffer(
    void* owner, void*, std::uint32_t offset, std::uint32_t secondary,
    std::uint32_t alignment) noexcept {
  (void)secondary;
  (void)alignment;
  const auto base = reinterpret_cast<std::uintptr_t>(owner);
  if (base == 0x004aeb38U) return fixture.map.data();
  if (base == 0x004ae4c8U) return fixture.image.data();
  if (base == 0x004ae4a8U) return fixture.tiles.data() + offset;
  return nullptr;
}

inline void __fastcall begin_loader(void*, void*) noexcept {}
inline bool __fastcall open_gate(void*, void*, const std::uint32_t*) noexcept {
  return true;
}
inline std::uint32_t __fastcall read_gate(
    void*, void*, std::uint32_t entry, std::uint8_t* destination) noexcept {
  event("gate=" + hex32(entry));
  for (std::uint32_t index = 0; index < 0x900; ++index) {
    destination[index] = static_cast<std::uint8_t>(
        (index * 17U + entry * 31U) & 0xffU);
  }
  return 0x900U;
}
inline std::uint32_t __fastcall finish_loader(void*, void*) noexcept {
  return 1U;
}
inline void __fastcall destroy_loader(void*, void*) noexcept {
  event("destroy");
}
inline void __cdecl copy(
    const void* source, void* destination, std::uint32_t length) noexcept {
  static constexpr char digits[] = "0123456789abcdef";
  const auto slot = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(source) - fixture.image.data());
  event(std::string("copy=") + digits[(slot >> 12U) & 0xfU] +
        digits[(slot >> 8U) & 0xfU] +
        digits[(slot >> 4U) & 0xfU] + digits[slot & 0xfU]);
  std::memmove(destination, source, length);
}

inline caocao::native::SpecialTerrainAssemblyDependencies dependencies() {
  return {&records, &width, &height, &write_coordinate, &resolve_buffer,
          &begin_loader, &open_gate, &read_gate, &finish_loader,
          &destroy_loader, &copy};
}

inline std::uint32_t fnv1a(const std::uint8_t* data, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= data[index];
    hash *= 16777619U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.records.fill(0U);
  for (std::uint32_t index = 0; index < 0xfaU; ++index) {
    fixture.records[index * 5U + 4U] = 0xffU;
  }
  for (const auto& entry : vector.entries) {
    auto* const record = fixture.records.data() + entry.index * 5U;
    record[0] = entry.x;
    record[1] = entry.y;
    record[2] = entry.tile;
    record[3] = entry.overlay;
    record[4] = entry.asset;
  }
  for (std::uint32_t index = 0; index < fixture.tiles.size(); ++index) {
    fixture.tiles[index] = static_cast<std::uint8_t>((index * 13U + 7U) & 0xffU);
  }
  for (const auto& entry : vector.entries) {
    if (entry.asset == 0xffU) continue;
    event("record=" + hex8(entry.index) + ':' + hex8(entry.x) + ':' +
          hex8(entry.y) + ':' + hex8(entry.tile) + ':' +
          hex8(entry.overlay) + ':' + hex8(entry.asset));
  }
  caocao::native::special_terrain_assembly_dependencies() = dependencies();
  caocao::native::assemble_special_terrain_records();
  caocao::native::reset_special_terrain_assembly_dependencies();
  const auto map_hash = fnv1a(fixture.map.data(), fixture.map.size());
  const auto image_hash = fnv1a(fixture.image.data(), fixture.image.size());
  const auto tile_hash = fnv1a(fixture.tiles.data(), fixture.tiles.size());
  return "name=" + vector.name + " trace=" + fixture.trace +
      " coordinates=" + std::to_string(fixture.coordinate_count) +
      " map=" + hex32(map_hash) + " image=" + hex32(image_hash) +
      " tiles=" + hex32(tile_hash);
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  if (!std::getline(stream, line)) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 4> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    Vector vector;
    vector.name = columns[0];
    vector.width = static_cast<std::uint8_t>(parse_hex(columns[1]));
    vector.height = static_cast<std::uint8_t>(parse_hex(columns[2]));
    if (columns[3] == "-") {
      vectors.push_back(std::move(vector));
      continue;
    }
    std::istringstream entries(columns[3]);
    std::string encoded;
    while (std::getline(entries, encoded, ';')) {
      if (encoded.empty()) continue;
      std::istringstream values(encoded);
      std::array<std::string, 6> parts{};
      for (auto& part : parts) std::getline(values, part, ':');
      vector.entries.push_back({
          static_cast<std::uint8_t>(parse_hex(parts[0])),
          static_cast<std::uint8_t>(parse_hex(parts[1])),
          static_cast<std::uint8_t>(parse_hex(parts[2])),
          static_cast<std::uint8_t>(parse_hex(parts[3])),
          static_cast<std::uint8_t>(parse_hex(parts[4])),
          static_cast<std::uint8_t>(parse_hex(parts[5])),
      });
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace special_terrain_assembly_test_support
