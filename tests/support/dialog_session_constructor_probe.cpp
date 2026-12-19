#include <support/dialog_session_constructor_harness.hpp>

#include <array>
#include <iostream>

namespace {

std::uint32_t hash_block(const std::array<std::uint8_t, 0x40>& block) {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : block) {
    hash ^= byte;
    hash *= 16777619U;
  }
  return hash;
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
