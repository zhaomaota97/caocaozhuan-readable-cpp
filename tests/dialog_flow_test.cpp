#include <support/dialog_flow_harness.hpp>

#include <cstdlib>

namespace {

void require(bool condition) {
  if (!condition) std::abort();
}

void check(const caocao::test_support::FlowVector& vector,
           std::initializer_list<char> expected_order,
           std::uint32_t expected_result, std::uint32_t expected_status,
           std::uint32_t expected_end, std::uint32_t expected_dialogs) {
  caocao::test_support::FlowHarness harness(vector);
  const auto result = harness.run();
  require(result.arguments_are_valid);
  require(result.order == caocao::test_support::text(expected_order));
  require(static_cast<std::uint32_t>(result.result) == expected_result);
  require(static_cast<std::uint32_t>(result.state.status_run_start_dialog_flow) ==
          expected_status);
  require(result.state.end_marker == expected_end);
  require(result.dialog_count == expected_dialogs);
  require(result.extent == 0x22223333U);
  require(result.clear_is_zero);
}

}  // namespace

int main() {
  using caocao::test_support::FlowVector;
  FlowVector immediate{};
  immediate.selections = {3};
  immediate.check_result = 1;
  check(immediate, {'c', 'f', 'm', 'a', 'w', 'd'}, 0xffff, 0xff,
        0xDEADBEEFU, 1);

  FlowVector zero_success{};
  zero_success.selections = {0};
  zero_success.check_result = 1;
  check(zero_success, {'c', 'f', 'm', 'a', 'w', 'd', 'v', 'r'}, 0, 0,
        0xffffU, 1);

  FlowVector one_failure{};
  one_failure.selections = {1};
  one_failure.action_status = 7;
  check(one_failure, {'c', 'f', 'm', 'a', 'w', 'd', 'h', 'v', 'e', 'x'},
        0xffff, 7, 0xDEADBEEFU, 1);

  FlowVector two_success{};
  two_success.selections = {2};
  two_success.action_status = 9;
  two_success.check_result = 1;
  check(two_success, {'c', 'f', 'm', 'a', 'w', 'd', 'k', 'v', 'r'}, 9,
        9, 0xffffU, 1);

  FlowVector repeated{};
  repeated.selections = {7, 0};
  repeated.check_result = 1;
  check(repeated, {'c', 'f', 'm', 'a', 'w', 'd', 'd', 'v', 'r'}, 0, 0,
        0xffffU, 2);
  return 0;
}
