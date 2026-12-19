#include <support/dialog_session_constructor_harness.hpp>

#include <array>
#include <iostream>

namespace {

std::uint32_t sort_comparisons = 0;
std::uint32_t sort_context = 0;
std::string sort_events;

std::uint32_t __fastcall probe_session_action_stat(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2cU];
}

int __cdecl probe_compare(std::uint32_t left, std::uint32_t right,
                          std::uint32_t context) noexcept {
  ++sort_comparisons;
  sort_context = context;
  if (sort_comparisons <= 8U) {
    sort_events += std::to_string(left) + ':' + std::to_string(right) + ';';
  }
  return static_cast<int>(left) - static_cast<int>(right);
}

template <std::size_t Size>
std::uint32_t hash_block(const std::array<std::uint8_t, Size>& block) {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : block) {
    hash ^= byte;
    hash *= 16777619U;
  }
  return hash;
}

void prepare_comparator_records(
    std::array<std::uint8_t, 0x48>& left,
    std::array<std::uint8_t, 0x48>& right) {
  left.fill(0U);
  right.fill(0U);
  left[0x00] = 0x34;
  left[0x01] = 0x12;
  right[0x00] = 0x21;
  right[0x01] = 0x43;
  left[0x2b] = 0x2a;
  right[0x2b] = 0x0a;
  left[0x2c] = 0x20;
  right[0x2c] = 0x10;
  left[0x15] = 0x10;
  right[0x15] = 0x20;
  left[0x16] = 0x30;
  right[0x16] = 0x40;
  left[0x17] = 0x50;
  right[0x17] = 0x60;
}

std::string comparator_snapshot(
    std::uint32_t mode,
    int (__cdecl* compare)(std::uint32_t, std::uint32_t, std::uint32_t)) {
  std::array<std::uint8_t, 0x48> left{};
  std::array<std::uint8_t, 0x48> right{};
  prepare_comparator_records(left, right);
  std::array<const std::uint8_t*, 0x100> records{};
  records.fill(left.data());
  records[18] = right.data();
  const auto result = compare(
      0xaabbcc02U, 0x11223312U,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(records.data())));
  std::ostringstream output;
  output << "name=compare-mode-" << mode
         << " result="
         << caocao::test_support::dialog_constructor_hex8(
                static_cast<std::uint32_t>(result))
         << " hash="
         << caocao::test_support::dialog_constructor_hex8(hash_block(left))
         << ',' << caocao::test_support::dialog_constructor_hex8(
                          hash_block(right));
  return output.str();
}

void print_sort_snapshot(
    const char* name, std::array<std::uint8_t, 8> bytes,
    std::uint32_t direction, std::uint32_t context) {
  const std::string before = "7,2,9,1,5,3,8,4";
  sort_comparisons = 0;
  sort_context = 0;
  sort_events.clear();
  caocao::native::sort_session_bytes_45bdc3(
      bytes.data(), static_cast<std::uint32_t>(bytes.size()),
      &probe_compare, direction, context);
  std::cout << "name=" << name << " bytes=";
  for (std::size_t index = 0; index < bytes.size(); ++index) {
    if (index != 0U) std::cout << ',';
    std::cout << static_cast<std::uint32_t>(bytes[index]);
  }
  std::cout << " before=" << before
            << " calls=" << sort_comparisons
            << " context="
            << caocao::test_support::dialog_constructor_hex8(sort_context)
            << " events=" << sort_events
            << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::array<std::uint8_t, 0x40> block{};
  block.fill(0xa5U);
  void* const render_result =
      caocao::native::initialize_render_block_4613f3(
          block.data(), nullptr, 0x11223344U, 0x55667788U,
          0x99aabbccU, 0x26U);
  std::cout << "name=render-block result="
            << (render_result == block.data() ? '1' : '0')
            << " hash="
            << caocao::test_support::dialog_constructor_hex8(hash_block(block))
            << '\n';
  caocao::test_support::DialogSessionLifecycleHarness lifecycle;
  std::cout
      << caocao::test_support::format_dialog_session_lifecycle_result(
             "clear-images", lifecycle.run_clear())
      << '\n';
  std::cout
      << caocao::test_support::format_dialog_session_lifecycle_result(
             "destroy-keep", lifecycle.run_destroy(0U))
      << '\n';
  std::cout
      << caocao::test_support::format_dialog_session_lifecycle_result(
             "destroy-free", lifecycle.run_destroy(1U))
      << '\n';
  constexpr std::array<std::uint8_t, 8> sort_input = {
      7U, 2U, 9U, 1U, 5U, 3U, 8U, 4U};
  print_sort_snapshot("sort-ascending", sort_input, 0U, 0x12345678U);
  print_sort_snapshot("sort-descending", sort_input, 1U, 0x87654321U);
  constexpr std::array<
      int (__cdecl*)(std::uint32_t, std::uint32_t, std::uint32_t), 6>
      comparators = {
          &caocao::native::compare_session_mode0_45dcee,
          &caocao::native::compare_session_mode1_45dd32,
          &caocao::native::compare_session_mode2_45dd81,
          &caocao::native::compare_session_mode3_45ddd0,
          &caocao::native::compare_session_mode4_45de14,
          &caocao::native::compare_session_mode5_45de58,
      };
  auto& order_dependencies =
      caocao::native::dialog_session_order_dependencies();
  order_dependencies.action_stat_mode3 = &probe_session_action_stat;
  order_dependencies.action_stat_mode4 = &probe_session_action_stat;
  order_dependencies.action_stat_mode5 = &probe_session_action_stat;
  for (std::uint32_t mode = 0; mode < comparators.size(); ++mode) {
    std::cout << comparator_snapshot(mode, comparators[mode]) << std::endl;
  }
  caocao::native::reset_dialog_session_order_dependencies();
  caocao::test_support::DialogSessionOrderHarness order_harness;
  for (std::uint32_t mode = 0; mode < 6U; ++mode) {
    std::cout
        << caocao::test_support::format_dialog_session_order_result(
               "order-mode-" + std::to_string(mode), order_harness.run(mode))
        << '\n';
  }
  std::cout
      << caocao::test_support::format_dialog_session_order_result(
             "order-invalid", order_harness.run(6U))
      << '\n';
  for (std::uint32_t mode = 0; mode < 6U; ++mode) {
    std::cout
        << caocao::test_support::format_dialog_session_order_result(
               "refresh-mode-" + std::to_string(mode),
               order_harness.run_refresh(mode))
        << '\n';
  }
  std::cout
      << caocao::test_support::format_dialog_session_order_result(
             "refresh-invalid", order_harness.run_refresh(6U))
      << '\n';
  for (const auto& vector :
       caocao::test_support::load_dialog_session_constructor_vectors(
           argv[1])) {
    caocao::test_support::DialogSessionConstructorHarness harness(vector);
    const auto result = harness.run();
    std::cout
        << caocao::test_support::format_dialog_session_constructor_result(
               vector, result)
        << '\n';
  }
  return 0;
}
