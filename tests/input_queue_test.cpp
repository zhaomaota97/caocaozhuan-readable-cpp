#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>

#include <cstdlib>

namespace {

void expect(bool condition) {
  if (!condition) std::exit(1);
}

}  // namespace

int main() {
  using namespace caocao::native;

  for (std::uint16_t value = 0; value < 20; ++value) {
    enqueue_input_word_47f220(static_cast<std::uint16_t>(0x100 + value));
  }
  auto state = input_queue_state_snapshot();
  expect(state.count == 16);
  expect(state.write_index == 0);
  expect(state.read_index == 0);
  for (std::size_t index = 0; index < state.values.size(); ++index) {
    expect(state.values[index] == 0x100 + index);
  }

  set_differential_global_value(0x004bc01cU, 0);
  set_differential_global_value(0x004bc020U, 15);
  enqueue_input_byte_47f210(0xa5);
  state = input_queue_state_snapshot();
  expect(state.count == 1);
  expect(state.write_index == 0);
  expect(state.values[15] == 0x00a5);

  set_differential_global_value(0x004bc01cU, 16);
  set_differential_global_value(0x004bc020U, 7);
  const auto previous = state.values[7];
  enqueue_input_word_47f220(0xbeef);
  state = input_queue_state_snapshot();
  expect(state.count == 16);
  expect(state.write_index == 7);
  expect(state.values[7] == previous);

  set_differential_global_value(0x004bc01cU, 0);
  set_differential_global_value(0x004bc020U, 0);
  translate_key_to_input_47f24b(0x74);
  state = input_queue_state_snapshot();
  expect(state.count == 1);
  expect(state.values[0] == 0x3b04);
  translate_key_to_input_47f24b(0x99);
  state = input_queue_state_snapshot();
  expect(state.count == 1);
  return 0;
}
