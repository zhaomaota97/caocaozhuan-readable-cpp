#include <support/dialog_flow_harness.hpp>

#include <caocao/native/save_dialog.hpp>

#include <cstdlib>

namespace {

void require(bool condition) {
  if (!condition) std::abort();
}

std::intptr_t load_dialog_result = 0;
std::uint32_t load_dialog_open_calls = 0;

std::uint32_t __fastcall load_dialog_busy(const void*, void*) noexcept {
  return 0;
}

void __fastcall load_dialog_construct(void*) noexcept {}

std::intptr_t __fastcall load_dialog_open(
    void*, void*, std::uint32_t mode) noexcept {
  require(mode == 0U);
  ++load_dialog_open_calls;
  return load_dialog_result;
}

void __fastcall load_dialog_destroy(void*) noexcept {}

void check_successful_load_preserves_title_loop_status() {
  using caocao::native::choose_load_state_with_status;
  using caocao::native::dialog_flow_state;
  using caocao::native::save_dialog_dependencies;

  load_dialog_result = 0;
  load_dialog_open_calls = 0;
  auto& access = save_dialog_dependencies();
  access = {&load_dialog_busy, &load_dialog_construct, &load_dialog_open,
            &load_dialog_destroy};
  dialog_flow_state().status_run_start_dialog_flow = 1;
  choose_load_state_with_status();
  require(dialog_flow_state().status_run_start_dialog_flow == 1);
  require(load_dialog_open_calls == 1U);

  load_dialog_result = -1;
  dialog_flow_state().status_run_start_dialog_flow = 1;
  choose_load_state_with_status();
  require(dialog_flow_state().status_run_start_dialog_flow == 1);
  require(load_dialog_open_calls == 2U);

  load_dialog_result = 0;
  dialog_flow_state().status_run_start_dialog_flow = 7;
  choose_load_state_with_status();
  require(dialog_flow_state().status_run_start_dialog_flow == 7);
  require(load_dialog_open_calls == 3U);
  caocao::native::reset_save_dialog_dependencies();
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
  check_successful_load_preserves_title_loop_status();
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
