#include "support/scene_group_record_addition_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

struct Expected {
  std::uint32_t result;
  const char* required_trace;
  const char* forbidden_trace;
};

Expected expected(const std::string& name) {
  if (name == "group-empty") return {0xa5U, "add:count=00:", nullptr};
  if (name == "group-end-marker") return {0xa5U, "add:count=00:", "record:"};
  if (name == "group-single-accepted") {
    return {0xa5U, "record:id=02;offset;origin:1200;return=00000000,00000020;width;height;add:count=01:first=00000018,00000038:positions=00000018,00000038;", nullptr};
  }
  if (name == "group-negative-x") return {0xa5U, "add:count=00:", "width;"};
  if (name == "group-x-at-width") return {0xa5U, "add:count=00:", "height;"};
  if (name == "group-y-too-low") return {0xa5U, "add:count=00:", "height;"};
  if (name == "group-y-too-high") return {0xa5U, "add:count=00:", nullptr};
  if (name == "group-compacts-rejections") {
    return {0xa5U, "add:count=02:first=00000018,00000038:positions=00000018,00000038,00000028,00000050;", nullptr};
  }
  if (name == "group-coordinate-wrap") {
    return {0xa5U, "add:count=01:first=00000017,00000038:positions=00000017,00000038;", nullptr};
  }
  if (name == "group-height-addition-wraps") return {0xa5U, "add:count=00:", nullptr};
  if (name == "group-cap-break") {
    return {0xa5U, "add:count=02:first=00000018,00000038:positions=00000018,00000038,00000028,00000048;", nullptr};
  }
  if (name == "group-cap-does-not-break-at-0x75") {
    return {0xa5U, "add:count=03:first=00000018,00000038:positions=00000018,00000038,00000028,00000048,00000038,00000058;", nullptr};
  }
  if (name == "group-wrapper-low-byte") {
    return {0x5aU, "record:id=03;offset;", nullptr};
  }
  if (name == "group-return-low-byte") return {0x7eU, "add:count=01:", nullptr};
  return {0xffffffffU, nullptr, nullptr};
}

}  // namespace

int main() {
  using namespace scene_group_record_addition_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_group_record_addition.tsv");
  if (vectors.size() != 14U) return 10;

  for (const auto& vector : vectors) {
    Buffer buffer{};
    const auto row = run(vector, buffer);
    if ((context().screen_width_called &&
            !context().screen_width_received_camera) ||
        (context().screen_height_called &&
            !context().screen_height_received_camera)) {
      return 17;
    }
    const auto expectation = expected(vector.name);
    if (expectation.result == 0xffffffffU) return 11;
    const auto marker = row.find(" result=");
    if (marker == std::string::npos) return 12;
    if (parse_hex(row.substr(marker + 8U, 8U)) != expectation.result) {
      std::cerr << vector.name << ": unexpected result\n";
      return 13;
    }
    if (row.find(expectation.required_trace) == std::string::npos) {
      std::cerr << vector.name << ": missing trace: "
                << expectation.required_trace << '\n';
      return 14;
    }
    if (expectation.forbidden_trace != nullptr &&
        row.find(expectation.forbidden_trace) != std::string::npos) return 15;
    if (row.find("add:") == std::string::npos) return 16;
  }
  return 0;
}
