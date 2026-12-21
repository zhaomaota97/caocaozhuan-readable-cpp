#include "support/record_stream_codecs_fixture.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <iterator>
#include <string>

namespace {

using record_stream_codecs_test_support::hex32;
using record_stream_codecs_test_support::hex_bytes;

void store_u32(std::uint8_t* object, std::size_t offset,
               std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

std::string expected_output(
    const record_stream_codecs_test_support::Vector& vector) {
  const auto fill = static_cast<std::uint8_t>(vector.fill);
  std::string result = "name=" + vector.name + " ";

  {
    const auto object = record_stream_codecs_test_support::seed_object<0x520>(fill);
    auto stream = record_stream_codecs_test_support::seed_stream<0x500>(fill);
    stream[0] = object[0];
    stream[1] = object[1];
    stream[2] = object[2];
    stream[3] = object[3];
    stream[4] = object[8];
    stream[5] = object[0xC];
    stream[6] = object[0xD];
    stream[7] = object[0xE];
    stream[8] = object[0xF];
    stream[9] = object[0x11];
    stream[10] = object[4];
    stream[11] = object[5];
    stream[12] = object[0x500];
    stream[13] = object[0x504];
    stream[14] = object[0x4FC];
    stream[15] = object[0x4FD];
    for (std::size_t index = 0; index < 0xFAU; ++index) {
      std::memcpy(stream.data() + 0x10U + index * 5U,
                  object.data() + 0x19U + index * 5U, 5U);
    }
    result += "unit-write:result=000004f2:stream=" +
        hex_bytes(stream.data(), 0x4F2U) + ";";
  }

  {
    auto object = record_stream_codecs_test_support::seed_object<0x520>(fill);
    const auto stream = record_stream_codecs_test_support::seed_stream<0x500>(fill);
    std::memcpy(object.data(), stream.data(), 4U);
    store_u32(object.data(), 8, stream[4]);
    object[0xC] = stream[5];
    object[0xD] = stream[6];
    object[0xE] = stream[7];
    object[0xF] = stream[8];
    object[0x11] = stream[9];
    object[4] = stream[10];
    object[5] = stream[11];
    store_u32(object.data(), 0x500, stream[12]);
    store_u32(object.data(), 0x504, stream[13]);
    store_u32(object.data(), 0x4FC,
              static_cast<std::uint32_t>(stream[14]) +
                  static_cast<std::uint32_t>(stream[15]) * 0x100U);
    for (std::size_t index = 0; index < 0xFAU; ++index) {
      std::memcpy(object.data() + 0x19U + index * 5U,
                  stream.data() + 0x10U + index * 5U, 5U);
    }
    result += "unit-read:result=000004f2:object=" +
        hex_bytes(object.data(), object.size()) + ";";
  }

  {
    const auto object = record_stream_codecs_test_support::seed_object<0x24>(fill);
    auto stream = record_stream_codecs_test_support::seed_stream<0x20>(fill);
    stream[0] = object[0];
    stream[1] = object[1];
    stream[2] = object[0x10];
    stream[3] = object[0x11];
    stream[4] = object[0x14];
    stream[5] = object[0x15];
    constexpr std::size_t offsets[] = {
        4, 5, 6, 7, 9, 10, 8, 0xB, 0xC, 0xD, 0xE, 0xF,
        0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x20,
    };
    for (std::size_t index = 0; index < std::size(offsets); ++index) {
      stream[6U + index] = object[offsets[index]];
    }
    result += "class-write:result=0000001a:stream=" +
        hex_bytes(stream.data(), 0x1AU) + ";";
  }

  {
    auto object = record_stream_codecs_test_support::seed_object<0x24>(fill);
    const auto stream = record_stream_codecs_test_support::seed_stream<0x20>(fill);
    store_u32(object.data(), 0x00,
              static_cast<std::uint32_t>(stream[0]) +
                  static_cast<std::uint32_t>(stream[1]) * 0x100U);
    store_u32(object.data(), 0x10,
              static_cast<std::uint32_t>(stream[2]) +
                  static_cast<std::uint32_t>(stream[3]) * 0x100U);
    store_u32(object.data(), 0x14,
              static_cast<std::uint32_t>(stream[4]) +
                  static_cast<std::uint32_t>(stream[5]) * 0x100U);
    constexpr std::size_t offsets[] = {
        4, 5, 6, 7, 9, 10, 8, 0xB, 0xC, 0xD, 0xE, 0xF,
        0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,
    };
    for (std::size_t index = 0; index < std::size(offsets); ++index) {
      object[offsets[index]] = stream[6U + index];
    }
    store_u32(object.data(), 0x20, stream[0x19]);
    result += "class-read:result=0000001a:object=" +
        hex_bytes(object.data(), object.size()) + ";";
  }

  return result;
}

}  // namespace

int main() {
  using namespace record_stream_codecs_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/record_stream_codecs.tsv");
  if (vectors.size() != 4U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
