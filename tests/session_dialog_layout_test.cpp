#include <caocao/native/session_dialog_layout.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::abort();
}

void put_u32(std::array<std::uint8_t, 0x120>& object,
             std::size_t offset, std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<std::uint8_t, 0x120> object{};
  put_u32(object, 0x04, 3U);
  object[0x0a] = 0x18;
  object[0x0b] = 0x17;
  object[0x0c] = 0x19;

  expect_equal(session_item_column_45d350(object.data(), 0x17U), 0x40U);
  expect_equal(session_item_row_45d37a(object.data(), 0x17U), 0x08U);
  expect_equal(session_drawable_column_45d3a2(object.data(), 0x17U), 0x40U);
  expect_equal(session_drawable_row_45d3cc(object.data(), 0x17U), 0x08U);

  expect_equal(session_item_column_45d350(object.data(), 0x20U), 0xb0U);
  expect_equal(session_item_row_45d37a(object.data(), 0x20U), 0xa28U);
  expect_equal(session_drawable_column_45d3a2(object.data(), 0x20U), 0xb0U);
  expect_equal(session_drawable_row_45d3cc(object.data(), 0x20U), 0xa28U);
  return 0;
}
