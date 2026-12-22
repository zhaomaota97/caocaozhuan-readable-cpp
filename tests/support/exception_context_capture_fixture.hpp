#pragma once

#include <caocao/native/exception_context_capture.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace exception_context_capture_test_support {

struct Vector {
  std::string name;
  std::string variant;
  std::uint32_t selected_value{0};
  std::uint32_t accumulator{0};
  std::uint32_t frame_value{0};
  std::uint32_t preservation_seed{0};
};

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string selected;
    std::string accumulator;
    std::string frame;
    std::string preservation;
    row >> vector.name >> vector.variant >> selected >> accumulator >> frame >>
        preservation;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.selected_value = parse_u32(selected);
    vector.accumulator = parse_u32(accumulator);
    vector.frame_value = parse_u32(frame);
    vector.preservation_seed = parse_u32(preservation);
    if (vector.variant != "selected" && vector.variant != "caller-frame") {
      throw std::runtime_error("unknown context source: " + vector.variant);
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  std::array<std::uint32_t, 4> frame{};
  frame.fill(vector.preservation_seed);
  frame[2] = vector.frame_value;

  if (vector.variant == "selected") {
    caocao::native::capture_exception_context_from_selected_register(
        vector.selected_value, vector.accumulator,
        static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(frame.data())));
  } else {
    caocao::native::capture_exception_context_from_caller_frame(
        frame.data(), vector.accumulator);
  }

  const auto snapshot = caocao::native::exception_context_capture_snapshot();
  const auto expected_selected =
      vector.variant == "selected" ? vector.selected_value : vector.frame_value;
  const bool frame_matches =
      snapshot.frame_pointer ==
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(frame.data()));
  if (snapshot.selected_value != expected_selected ||
      snapshot.accumulator != vector.accumulator || !frame_matches) {
    throw std::runtime_error("exception context capture mismatch");
  }

  return "name=" + vector.name + " selected=" +
      hex32(snapshot.selected_value) + " accumulator=" +
      hex32(snapshot.accumulator) + " frame_match=1";
}

}  // namespace exception_context_capture_test_support
