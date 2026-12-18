#include <caocao/native/exact_helpers.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::abort();
}

}  // namespace

int main() {
  using namespace caocao::native;

  expect_equal(byte_table_426871(0), 0x0048B920U);
  expect_equal(byte_table_426871(0x10000), 0x0048B920U);
  expect_equal(byte_table_426871(0xffff), 0x0048B920U + 9U * 0xffffU);

  expect_equal(record_index_42689a(0x0049CF68U), 0);
  expect_equal(record_index_42689a(0x0049CFA8U), 1);
  expect_equal(record_index_42689a(0x0049CF28U), 0xffffffffU);

  expect_equal(high_nibble_4268aa(0x12345678U), 0x5000U);
  expect_equal(low_twelve_bits_4268bc(0x12345678U), 0x0678U);
  expect_equal(record_address_426aa8(0xffff), 0x0049CF68U + 0x003FFFC0U);

  expect_equal(classify_byte_406906(0), 0);
  expect_equal(classify_byte_406906(38), 12);
  expect_equal(classify_byte_406906(39), 13);
  expect_equal(classify_byte_406906(52), 26);
  expect_equal(classify_byte_406906(53), 27);
  expect_equal(classify_byte_406906(127), 27);
  expect_equal(classify_byte_406906(128), 27);
  expect_equal(classify_byte_406906(255), 27);
  expect_equal(classify_byte_406906(256), 0);
  expect_equal(constant_u16_4284bc(), 1);
  const std::uint8_t object[] = {0xa5};
  expect_equal(first_byte_40b8b0(object), 0xa5);
  expect_equal(constant_pointer_40e230(nullptr), 0x00486988U);
  expect_equal(constant_pointer_40e2b0(nullptr), 0x00486978U);
  expect_equal(constant_pointer_40e450(nullptr), 0x00486a98U);
  expect_equal(constant_u16_42a4e7(nullptr), 0);
  std::uint8_t pair[16]{};
  pair[0] = 0xff;
  pair[4] = 0xff;
  void* returned = initialize_u32_pair_47fa78(pair, 0x11223344U);
  if (returned != pair) std::abort();
  std::uint32_t first = 0;
  std::uint32_t second = 0;
  std::memcpy(&first, pair, sizeof(first));
  std::memcpy(&second, pair + 4, sizeof(second));
  expect_equal(first, 0x11223344U);
  expect_equal(second, 0x11223344U);
  return 0;
}
