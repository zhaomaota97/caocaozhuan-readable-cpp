#include <support/dialog_session_constructor_harness.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

void require_impl(bool condition, const char* expression, int line) {
  if (!condition) {
    std::cerr << "requirement failed at line " << line << ": "
              << expression << '\n';
    std::abort();
  }
}

#define require(...) require_impl((__VA_ARGS__), #__VA_ARGS__, __LINE__)

std::string expected_order(std::uint32_t failure_mask) {
  std::string order;
  for (std::uint32_t index = 0; index < 4; ++index) {
    order += 'o';
    order += static_cast<char>('0' + index);
    order += ';';
  }
  for (std::uint32_t index = 0; index < 8; ++index) {
    order += 'r';
    order += static_cast<char>('0' + index);
    order += ';';
  }
  std::uint32_t errors = 0;
  for (std::uint32_t index = 0; index < 4; ++index) {
    order += 'a';
    order += static_cast<char>('0' + index);
    order += ';';
    if (((failure_mask >> index) & 1U) != 0U) {
      order += 'e';
      order += static_cast<char>('0' + errors);
      order += ';';
      ++errors;
    }
  }
  return order;
}

void test_constructor() {
  constexpr std::array<std::uint32_t, 6> failure_masks = {
      0U, 1U, 2U, 4U, 8U, 15U};
  constexpr std::array<std::uint32_t, 4> expected_holders = {
      0x38U, 0x4cU, 0x60U, 0x74U};
  constexpr std::array<std::uint32_t, 4> expected_sizes = {
      0x10e00U, 0x1a400U, 0x08700U, 0x0ec4U};
  constexpr std::array<std::uint32_t, 4> expected_errors = {
      0x0048e3b8U, 0x0048e3e0U, 0x0048e408U, 0x0048e430U};

  for (const auto failure_mask : failure_masks) {
    caocao::test_support::DialogSessionConstructorVector vector;
    vector.name = "case";
    vector.failure_mask = failure_mask;
    caocao::test_support::DialogSessionConstructorHarness harness(vector);
    const auto result = harness.run();
    require(result.result_matches);
    require(result.render_arguments_match);
    require(result.order == expected_order(failure_mask));
    require(result.holder_offsets == expected_holders);
    require(result.allocation_sizes == expected_sizes);
    require(result.allocation_flags == std::array<std::uint8_t, 4>{
        1U, 1U, 1U, 1U});

    std::uint32_t error_index = 0;
    for (std::size_t index = 0; index < expected_errors.size(); ++index) {
      if (((failure_mask >> index) & 1U) != 0U) {
        require(result.error_texts[error_index] == expected_errors[index]);
        require(result.error_count[error_index] == 1U);
        ++error_index;
      }
    }
    for (std::size_t index = error_index; index < 4; ++index) {
      require(result.error_texts[index] == 0U);
      require(result.error_count[index] == 0U);
    }

    for (std::size_t index = 0; index < result.object.size(); ++index) {
      std::uint8_t expected = 0xa5U;
      if (index >= 0x00U && index < 0x04U) expected = 0U;
      if (index >= 0x04U && index < 0x08U) expected = 0U;
      if (index == 0x08U || index == 0x09U) expected = 0xffU;
      if (index >= 0x88U && index < 0x8cU) expected = 0U;
      if (index == 0x104U) expected = 0xffU;
      require(result.object[index] == expected);
    }
    require(result.hash ==
            caocao::test_support::dialog_constructor_hash(result.object));
  }
}

void test_render_block() {
  std::array<std::uint8_t, 0x30> block{};
  block.fill(0xa5U);
  void* const result = caocao::native::initialize_render_block_default_initialize_block(
      block.data(), nullptr, 0x11223344U, 0x55667788U,
      0x99aabbccU, 0x26U);
  require(result == block.data());

  auto read_u32 = [&](std::size_t offset) {
    std::uint32_t value = 0;
    std::memcpy(&value, block.data() + offset, sizeof(value));
    return value;
  };
  require(read_u32(0x00U) == 0x11223344U);
  require(read_u32(0x04U) == 0x55667788U);
  require(read_u32(0x08U) == 0x99aabbccU);
  require(read_u32(0x0cU) == 0x26U);
  require(read_u32(0x10U) == 0x80U);
  require(read_u32(0x14U) == 0x02ff00ffU);
  require(read_u32(0x18U) == 0U);
  require(read_u32(0x1cU) == 0x02ffff00U);
  for (std::size_t index = 0x20U; index < block.size(); ++index) {
    require(block[index] == 0xa5U);
  }
}

void test_lifecycle() {
  caocao::test_support::DialogSessionLifecycleHarness harness;
  const auto clear = harness.run_clear();
  require(clear.result_matches);
  require(clear.order ==
          "h00000038;h0000004c;h00000060;h00000074;");
  for (const auto byte : clear.object) require(byte == 0xa5U);

  const auto keep = harness.run_destroy(0U);
  require(keep.result_matches);
  require(keep.order == "c1;");
  for (const auto byte : keep.object) require(byte == 0xa5U);

  const auto destroy = harness.run_destroy(1U);
  require(destroy.result_matches);
  require(destroy.order == "c1;f1;");
  for (const auto byte : destroy.object) require(byte == 0xa5U);

}

int comparison_calls = 0;
std::uint32_t comparison_context = 0;

int __cdecl numeric_compare(std::uint32_t left, std::uint32_t right,
                            std::uint32_t context) noexcept {
  ++comparison_calls;
  comparison_context = context;
  return static_cast<int>(left) - static_cast<int>(right);
}

void test_ordering() {
  std::array<std::uint8_t, 8> bytes = {7U, 2U, 9U, 1U, 5U, 3U, 8U, 4U};
  comparison_calls = 0;
  comparison_context = 0;
  caocao::native::sort_session_bytes(
      bytes.data(), static_cast<std::uint32_t>(bytes.size()),
      &numeric_compare, 0U, 0x12345678U);
  require(bytes == std::array<std::uint8_t, 8>{
      1U, 2U, 3U, 4U, 5U, 7U, 8U, 9U});
  require(comparison_calls > 0);
  require(comparison_context == 0x12345678U);

  bytes = {7U, 2U, 9U, 1U, 5U, 3U, 8U, 4U};
  caocao::native::sort_session_bytes(
      bytes.data(), static_cast<std::uint32_t>(bytes.size()),
      &numeric_compare, 1U, 0x87654321U);
  require(bytes == std::array<std::uint8_t, 8>{
      9U, 8U, 7U, 5U, 4U, 3U, 2U, 1U});
  require(comparison_context == 0x87654321U);

  constexpr std::array<std::uint32_t, 6> comparators = {
      0x0045dceeU, 0x0045dd32U, 0x0045dd81U,
      0x0045ddd0U, 0x0045de14U, 0x0045de58U};
  caocao::test_support::DialogSessionOrderHarness harness;
  for (std::uint32_t mode = 0; mode < comparators.size(); ++mode) {
    const auto result = harness.run(mode);
    require(result.called);
    require(result.comparator == comparators[mode]);
    require(result.count == 9U);
    require(result.direction == 0U);
    require(result.context == 0x11223344U);
    require(result.bytes_offset == 0x0aU);
    require(result.hash ==
            caocao::test_support::dialog_constructor_hash(result.object));
    const auto refreshed = harness.run_refresh(mode);
    require(refreshed.called);
    require(refreshed.comparator == comparators[mode]);
    require(refreshed.count == 9U);
    require(refreshed.direction == 0U);
    require(refreshed.context == 0x11223344U);
    require(refreshed.bytes_offset == 0x0aU);
  }
  const auto invalid = harness.run(6U);
  require(!invalid.called);
  const auto invalid_refresh = harness.run_refresh(6U);
  require(!invalid_refresh.called);
}

}  // namespace

int main() {
  caocao::native::set_native_image_mapped(true);
  const bool mapped_order_mode =
      &caocao::native::dialog_session_active_order_mode() ==
      reinterpret_cast<std::uint32_t*>(0x0048E3A8U);
  caocao::native::set_native_image_mapped(false);
  if (!mapped_order_mode) return 9;
  test_constructor();
  test_render_block();
  test_lifecycle();
  test_ordering();
  return 0;
}
