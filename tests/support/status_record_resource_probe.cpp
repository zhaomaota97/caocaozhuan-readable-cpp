#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint16_t type;
  std::uint16_t slot;
  std::uint8_t seed;
  std::uint16_t selected;
};

std::vector<std::uint8_t> map_buffer(0x3c000U);
std::vector<std::string> events;
std::uint8_t active_seed = 0U;
std::uint32_t active_handle = 0U;

std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

void event(const std::string& value) {
  events.push_back(value);
}

std::uint32_t hash_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0U; index < count; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

std::uint32_t map_offset(const void* pointer) {
  const auto base = reinterpret_cast<std::uintptr_t>(map_buffer.data());
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) - base);
}

void* __fastcall reset_callback(void* resource) noexcept {
  event("reset");
  static_cast<std::uint32_t*>(resource)[0] = 0U;
  return resource;
}

bool __fastcall open_callback(
    void* resource, void*, const char* path) noexcept {
  event(std::string("open:") + path);
  static_cast<std::uint32_t*>(resource)[0] = active_handle;
  return true;
}

std::uint32_t __fastcall decode_callback(
    void*, void*, std::int32_t index, void* output) noexcept {
  event("decode:" + hex32(static_cast<std::uint32_t>(index)) + ":" +
        hex32(map_offset(output)));
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::uint32_t offset = 0U; offset < 0xf000U; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        active_seed + static_cast<std::uint8_t>(index) + offset);
  }
  return 0xf000U;
}

std::uint32_t __fastcall close_callback(
    std::uint32_t* handle) noexcept {
  event("close:" + hex32(*handle));
  *handle = 0U;
  return 1U;
}

std::uint32_t __fastcall destroy_callback(
    std::uint32_t* handle) noexcept {
  event("destroy:" + hex32(*handle));
  return 1U;
}

std::uint32_t __cdecl container_callback(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event("container:" + hex32(offset) + ":" + hex32(first) + ":" +
        hex32(count));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      map_buffer.data()));
}

void __cdecl copy_callback(
    std::uint16_t width, std::int32_t rows,
    const void* source, void* destination) noexcept {
  event("copy:" + hex32(width) + ":" + hex32(rows) + ":" +
        hex32(map_offset(source)) + ":" + hex32(map_offset(destination)));
  const auto* source_bytes = static_cast<const std::uint8_t*>(source);
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  for (std::int32_t row = 0; row < rows; ++row) {
    for (std::uint16_t column = 0U; column < width; ++column) {
      const auto offset = static_cast<std::uint32_t>(row) * width + column;
      destination_bytes[offset] =
          source_bytes[static_cast<std::uint32_t>(row) * width +
                       width - column - 1U];
    }
  }
}

std::uint32_t __cdecl record_address_callback(
    std::uint32_t index) noexcept {
  event("address:" + hex32(index));
  return static_cast<std::uint32_t>(
      0x50000000U + (index & 0xffffU) * 0x40U);
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 6> fields{};
  std::size_t start = 0U;
  for (std::size_t index = 0U; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]),
          static_cast<std::uint16_t>(parse_hex(fields[2])),
          static_cast<std::uint16_t>(parse_hex(fields[3])),
          static_cast<std::uint8_t>(parse_hex(fields[4])),
          static_cast<std::uint16_t>(parse_hex(fields[5]))};
}

std::string run_vector(const Vector& vector) {
  reset_status_record_dependencies();
  events.clear();
  active_seed = vector.seed;
  active_handle = 0x13572400U | vector.seed;
  set_selected_status_record_word_49cee4(vector.selected);
  set_map_resource_selection_48baec(0x12345678U);
  for (std::uint32_t offset = 0U; offset < map_buffer.size(); ++offset) {
    map_buffer[offset] = static_cast<std::uint8_t>(
        vector.seed + offset * 13U);
  }

  std::uint32_t result = 0U;
  if (vector.function == 0x00426C6AU) {
    status_record_dependencies().reset_resource_4032b0 = &reset_callback;
    status_record_dependencies().open_resource_41fb35 = &open_callback;
    status_record_dependencies().decode_resource_41fc89 = &decode_callback;
    status_record_dependencies().close_resource_4192c5 = &close_callback;
    status_record_dependencies().destroy_resource_4032d0 = &destroy_callback;
    status_record_dependencies().container_extent_47fa40 =
        &container_callback;
    status_record_dependencies().copy_map_block_41ee53 = &copy_callback;
    initialize_status_record_slot_426c6a(vector.type, vector.slot);
  } else if (vector.function == 0x00426ABDU) {
    status_record_dependencies().record_address_426aa8 =
        &record_address_callback;
    result = finish_status_record_selection_426abd();
  } else if (vector.function == 0x00426AF3U) {
    if (vector.type < 0x80U) {
      set_differential_game_status_word(
          0x0049cf68U + static_cast<std::uint32_t>(vector.type) * 0x40U +
              0x28U,
          vector.slot);
    }
    result = selected_status_record_is_active_426af3();
  } else {
    return "unsupported";
  }

  std::ostringstream trace;
  for (std::size_t index = 0U; index < events.size(); ++index) {
    if (index != 0U) trace << ',';
    trace << events[index];
  }
  std::ostringstream output;
  output << "case=" << vector.name << " result=" << hex32(result)
         << " global=" << hex32(map_resource_selection_48baec())
         << " map=" << hex32(hash_bytes(map_buffer.data(), map_buffer.size()))
         << " trace=" << trace.str();
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) std::cout << run_vector(parse_vector(line)) << '\n';
  }
  reset_status_record_dependencies();
  return 0;
}
