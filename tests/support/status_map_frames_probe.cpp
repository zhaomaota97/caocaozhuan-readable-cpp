#include <caocao/native/grid_tables.hpp>
#include <caocao/native/status_render.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t seed;
};

std::string trace;

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 0));
}

void __cdecl reduce_status_words() noexcept {
  trace += "reduce;";
}

void __cdecl draw_map_layer() noexcept {
  trace += "draw-map;";
}

void __cdecl retain_frame() noexcept {
  trace += "retain;";
}

void __cdecl release_frame() noexcept {
  trace += "release;";
}

void __cdecl restore_palette() noexcept {
  trace += "restore-palette;";
}

void seed_flags(std::uint32_t seed) {
  for (std::size_t index = 0; index < caocao::native::kMapGridWords;
       ++index) {
    caocao::native::set_differential_map_grid_flag_word(
        index, static_cast<std::uint16_t>(
                   0xa500U ^ (index * 73U + seed)));
  }
}

std::uint32_t flags_hash() {
  const auto flags = caocao::native::map_grid_flags_snapshot();
  std::uint32_t hash = 2166136261U;
  for (const auto value : flags) {
    for (int shift = 0; shift < 16; shift += 8) {
      hash ^= static_cast<std::uint8_t>(value >> shift);
      hash *= 16777619U;
    }
  }
  return hash;
}

void install_dependencies() {
  caocao::native::status_map_reset_dependencies() = {
      &reduce_status_words,
      &draw_map_layer,
  };
  caocao::native::status_map_frame_dependencies() = {
      &retain_frame,
      &caocao::native::redraw_status_map_flags_428160,
      &release_frame,
  };
  caocao::native::status_map_return_dependencies() = {
      &caocao::native::render_status_map_frame_4281b3,
      &restore_palette,
  };
}

}  // namespace

int main(int argc, char** argv) {
  using namespace caocao::native;
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    const Vector vector{fields[0], parse_hex(fields[1]),
                        parse_hex(fields[2])};

    reset_status_map_reset_dependencies();
    reset_status_map_frame_dependencies();
    reset_status_map_return_dependencies();
    install_dependencies();
    trace.clear();
    seed_flags(vector.seed);
    std::uint32_t result = 0U;
    if (vector.function == 0x00428160U) {
      redraw_status_map_flags_428160();
    } else if (vector.function == 0x004281B3U) {
      render_status_map_frame_4281b3();
    } else if (vector.function == 0x00428B05U) {
      result = render_status_map_428b05();
    } else if (vector.function == 0x00428B11U) {
      result = render_status_map_and_restore_palette_428b11();
    } else {
      return 4;
    }
    std::ostringstream hash;
    hash << std::hex << std::setfill('0') << std::setw(8) << flags_hash();
    std::cout << "case=" << vector.name << " trace=" << trace
              << " flags=" << hash.str();
    if (vector.function == 0x00428B05U ||
        vector.function == 0x00428B11U) {
      std::cout << " result=" << std::hex << std::setfill('0')
                << std::setw(8) << result;
    }
    std::cout << '\n';
  }
  reset_status_map_reset_dependencies();
  reset_status_map_frame_dependencies();
  reset_status_map_return_dependencies();
  return 0;
}
