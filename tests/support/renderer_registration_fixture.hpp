#pragma once

#include <caocao/native/game_globals.hpp>

#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace renderer_registration_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t count = 0;
  std::int32_t width = 0;
  std::int32_t height = 0;
  std::uint32_t flags = 0;
  std::uint32_t window = 0;
  std::uint32_t seed = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    row >> vector.name >> std::hex >> vector.count >> width >> height >>
        vector.flags >> vector.window >> vector.seed;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vector.width = std::bit_cast<std::int32_t>(width);
    vector.height = std::bit_cast<std::int32_t>(height);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;

inline std::uint32_t __cdecl resize_surface(std::int32_t width,
                                             std::int32_t height) noexcept {
  events += "surface:" + hex8(std::bit_cast<std::uint32_t>(width)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(height)) + '/';
  return 0x55aa55aaU;
}

inline void __cdecl resize_window(std::int32_t width, std::int32_t height,
                                  std::uint32_t flags) noexcept {
  events += "window:" + hex8(std::bit_cast<std::uint32_t>(width)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(height)) + ':' + hex8(flags) +
            '/';
}

inline void install_callbacks() noexcept {
  set_resize_selected_surface_entry(&resize_surface);
  set_resize_game_window_entry(&resize_window);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::install_callbacks();

  for (std::uint32_t index = 0; index < 16; ++index) {
    const auto delta = index * 0x101U;
    set_differential_global_value(0x004b9220U + index * 4U,
                                  vector.seed + 0x1000U + delta);
    set_differential_global_value(0x004b9ae0U + index * 4U,
                                  vector.seed + 0x2000U + delta);
    set_differential_global_value(0x004bbe80U + index * 4U,
                                  vector.seed + 0x3000U + delta);
  }
  set_differential_global_value(0x004bc028U, vector.count);
  set_differential_global_value(0x004bd044U, vector.seed + 0x7000U);

  const auto result = register_renderer_surface_47ca88(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.width, vector.height, vector.flags);
  const auto state = surface_initialization_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex8(result)
         << " count=" << hex8(state.surface_count_4bc028)
         << " selected=" << hex8(state.selected_index_4bd044) << " widths=";
  for (std::size_t index = 0; index < state.widths_4b9220.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(state.widths_4b9220[index]);
  }
  output << " windows=";
  for (std::size_t index = 0; index < state.windows_4bbe80.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(state.windows_4bbe80[index]);
  }
  output << " events=" << detail::events;
  return output.str();
}

}  // namespace renderer_registration_test_support
