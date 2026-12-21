#include <caocao/native/action_record_stream.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>

namespace {

void check(bool condition) {
  static int check_index = 0;
  check_index += 1;
  if (!condition) {
    std::cerr << "failed check " << check_index << '\n';
    std::exit(1);
  }
}

std::uint8_t patterned(std::uint32_t seed, std::uint32_t index,
                       std::uint32_t stride) {
  return static_cast<std::uint8_t>(seed + index * stride);
}

template <std::size_t Size>
void fill_pattern(std::array<std::uint8_t, Size>& bytes,
                  std::uint32_t seed, std::uint32_t stride) {
  for (std::uint32_t index = 0; index < Size; ++index) {
    bytes[index] = patterned(seed, index, stride);
  }
}

}  // namespace

int main() {
  using caocao::native::deserialize_action_record_409188;
  using caocao::native::serialize_action_record_408f2e;

  std::array<std::uint8_t, 0x60> record{};
  std::array<std::uint8_t, 0x60> buffer{};
  fill_pattern(record, 0x5AU, 13U);
  buffer.fill(0xCCU);
  const auto original_record = record;
  auto* end = serialize_action_record_408f2e(
      record.data(), nullptr, buffer.data());
  check(end == buffer.data() + 0x20U);
  check(record == original_record);
  check(buffer[0] == record[4]);
  check(buffer[1] == record[5]);
  check(buffer[2] == record[2]);
  check(buffer[3] == record[0x2A]);
  for (std::uint32_t index = 0; index < 5U; ++index) {
    check(buffer[4 + index] == record[0x15 + index]);
  }
  for (std::uint32_t index = 0; index < 5U; ++index) {
    check(buffer[9 + index] == record[0x21 + index]);
  }
  check(buffer[14] == record[0x1C]);
  check(buffer[15] == record[0x1D]);
  check(buffer[16] == record[0x20]);
  check(buffer[17] == record[0x2B]);
  check(buffer[18] == record[0x2C]);
  check(buffer[19] == record[0x2D]);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    for (std::uint32_t lane = 0; lane < 3U; ++lane) {
      check(buffer[0x14 + index * 3 + lane] ==
            record[0x2E + index * 3 + lane]);
    }
  }
  check(buffer[0x1D] == record[0x27]);
  check(buffer[0x1E] == record[0x28]);
  check(buffer[0x1F] == record[0x29]);
  for (std::uint32_t index = 0x20; index < buffer.size(); ++index) {
    check(buffer[index] == 0xCCU);
  }

  fill_pattern(buffer, 0xA7U, 29U);
  record.fill(0xCCU);
  const auto original_buffer = buffer;
  end = deserialize_action_record_409188(
      record.data(), nullptr, buffer.data());
  check(end == buffer.data() + 0x20U);
  check(buffer == original_buffer);
  check(record[4] == buffer[0]);
  check(record[5] == buffer[1]);
  check(record[6] == 0U && record[7] == 0U);
  check(record[2] == buffer[2]);
  check(record[0x2A] == buffer[3]);
  for (std::uint32_t index = 0; index < 5U; ++index) {
    check(record[0x15 + index] == buffer[4 + index]);
  }
  for (std::uint32_t index = 0; index < 5U; ++index) {
    check(record[0x21 + index] == buffer[9 + index]);
  }
  check(record[0x1C] == buffer[14]);
  check(record[0x1D] == buffer[15]);
  check(record[0x1E] == 0U && record[0x1F] == 0U);
  check(record[0x20] == buffer[16]);
  check(record[0x2B] == buffer[17]);
  check(record[0x2C] == buffer[18]);
  check(record[0x2D] == buffer[19]);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    for (std::uint32_t lane = 0; lane < 3U; ++lane) {
      check(record[0x2E + index * 3 + lane] ==
            buffer[0x14 + index * 3 + lane]);
    }
  }
  check(record[0x27] == buffer[0x1D]);
  check(record[0x28] == buffer[0x1E]);
  check(record[0x29] == buffer[0x1F]);
  check(record[0] == 0xCCU && record[1] == 0xCCU && record[3] == 0xCCU);
  check(record[8] == 0xCCU && record[9] == 0xCCU &&
        record[0x0A] == 0xCCU && record[0x0B] == 0xCCU);
  check(record[0x1A] == 0xCCU && record[0x1B] == 0xCCU);
  check(record[0x26] == 0xCCU);
  check(record[0x34] == buffer[0x1A]);
  check(record[0x37] == 0xCCU);

  std::cout << "action record stream tests passed\n";
  return 0;
}
