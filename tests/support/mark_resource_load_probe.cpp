#include "mark_resource_load_fixture.hpp"

#include <iostream>

int main() {
  using mark_resource_load_test_support::Case;
  const Case cases[] = {
      {1U, 0x004C1000U, 0x1C7E0U, {1U, 1U, 1U}},
      {0U, 0x004C2000U, 0U, {1U, 1U, 1U}},
      {1U, 0x004C3000U, 0x1C7E0U, {0U, 1U, 1U}},
      {1U, 0U, 0U, {0U, 0U, 0U}},
  };
  const char* const names[] = {
      "normal", "open-failed", "close-retry", "close-all-failed"};
  for (std::size_t index = 0U;
       index < sizeof(cases) / sizeof(cases[0]); ++index) {
    const auto result = mark_resource_load_test_support::run(cases[index]);
    auto output = mark_resource_load_test_support::output;
    mark_resource_load_test_support::append_hex(result);
    const auto result_hex =
        mark_resource_load_test_support::output.substr(output.size());
    std::cout << "name=" << names[index] << ";events=" << output
              << "result=" << result_hex << ";close-count="
              << mark_resource_load_test_support::close_index << '\n';
  }
  return 0;
}
