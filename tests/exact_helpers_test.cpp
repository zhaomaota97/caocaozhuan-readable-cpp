#include <caocao/native/exact_helpers.hpp>

#include <cstdint>
#include <cstdlib>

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
  return 0;
}
