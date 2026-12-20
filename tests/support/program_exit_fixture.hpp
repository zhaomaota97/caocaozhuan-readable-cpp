#pragma once

#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace program_exit_test_support {

struct Vector {
  std::string name;
  std::uint32_t program_exit_state = 0;
  std::uint32_t confirm_result = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open program exit vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 3U) {
      throw std::runtime_error("malformed program exit vector");
    }
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2])});
  }
  return vectors;
}

namespace detail {

const Vector* active = nullptr;
std::string events;

inline bool __cdecl confirm_hook(std::uint32_t first, std::uint32_t second,
                                 std::uint32_t third) noexcept {
  events += "confirm=" + hex32(first) + ':' + hex32(second) + ':' +
            hex32(third) + ';';
  return active->confirm_result != 0U;
}

inline void __cdecl hide_hook() noexcept {
  events += "hide;";
}

inline std::uint32_t __cdecl destroy_hook() noexcept {
  events += "destroy;";
  return 0x42424242U;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  detail::active = &vector;
  detail::events.clear();
  set_program_exit_state_4b6a6c(vector.program_exit_state);
  program_exit_dependencies() = {
      &detail::confirm_hook,
      &detail::hide_hook,
      &detail::destroy_hook,
  };
  request_program_exit_474ba7();
  reset_program_exit_dependencies();
  set_program_exit_state_4b6a6c(0U);
  return "name=" + vector.name + " result=00000000 events=" +
         detail::events;
}

}  // namespace program_exit_test_support
