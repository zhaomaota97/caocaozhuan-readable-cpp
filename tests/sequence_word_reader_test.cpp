#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

std::uint32_t read_u32(const std::uint8_t* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

void write_u32(std::uint8_t* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

struct Fixture {
  std::array<std::uint8_t, 0x80> object{};
  std::array<std::uint8_t, 0x100> source{};

  Fixture(std::uint32_t extra_word, std::int32_t word_count,
          std::uint16_t first_value = 0U) {
    const auto pointer = reinterpret_cast<std::uintptr_t>(source.data());
    std::memcpy(object.data() + 0x20U, &pointer, sizeof(pointer));
    write_u32(object.data(), 0x04U, 0U);
    write_u32(object.data(), 0x30U, 0U);
    write_u32(object.data(), 0x34U, extra_word);
    write_u32(source.data(), 0U, 8U);

    source[8] = 0xff;
    source[9] = 0xff;
    if (extra_word == 0U) {
      source[12] = 0x02;
    } else {
      source[10] = 0xaa;
      source[11] = 0xbb;
      source[12] = static_cast<std::uint8_t>(first_value & 0xffU);
      source[13] = static_cast<std::uint8_t>(first_value >> 8U);
      source[14] = 0xcc;
      source[15] = 0xdd;
      source[16] = 0x02;
    }

    caocao::native::read_sequence_words_40fba9(
        object.data(), nullptr, word_count);
  }

  std::uint32_t source_offset() const {
    std::uintptr_t pointer = 0;
    std::memcpy(&pointer, object.data() + 0x0cU, sizeof(pointer));
    return static_cast<std::uint32_t>(pointer -
        reinterpret_cast<std::uintptr_t>(source.data()));
  }
};

void check(bool condition, int failure) {
  if (!condition) std::exit(failure);
}

}  // namespace

int main() {
  {
    const Fixture fixture(0U, 0);
    check(read_u32(fixture.object.data(), 0x08U) == 2U, 1);
    check(fixture.source_offset() == 10U, 2);
  }
  {
    const Fixture fixture(0U, 2);
    check(read_u32(fixture.object.data(), 0x08U) == 8U, 3);
    check(fixture.source_offset() == 16U, 4);
  }
  {
    const Fixture fixture(1U, 2);
    check(read_u32(fixture.object.data(), 0x08U) == 12U, 5);
    check(fixture.source_offset() == 20U, 6);
  }
  {
    const Fixture fixture(1U, -1);
    check(read_u32(fixture.object.data(), 0x08U) == 2U, 7);
    check(fixture.source_offset() == 10U, 8);
  }
  {
    const Fixture fixture(1U, 1, 0x1234U);
    check(read_u32(fixture.object.data(), 0x08U) == 0x123aU, 9);
    check(read_u32(fixture.object.data(), 0x0cU) ==
              reinterpret_cast<std::uintptr_t>(fixture.source.data()) +
                  0x1242U,
          10);
  }
  return 0;
}
