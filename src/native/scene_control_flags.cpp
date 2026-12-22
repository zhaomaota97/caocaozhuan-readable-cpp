#include <caocao/native/scene_control_flags.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/trivial_calls.hpp>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_command_word(
    const void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      const_cast<void*>(command_stream), unused_edx, selector);
}

SceneControlFlagDependencies dependencies = {&default_read_command_word};

}  // namespace

SceneControlFlagDependencies& scene_control_flag_dependencies() noexcept {
  return dependencies;
}

void reset_scene_control_flag_dependencies() noexcept {
  dependencies = {&default_read_command_word};
}

std::uint32_t __cdecl update_scene_control_flags(
    void* command_stream) noexcept {
  const std::uint32_t command =
      scene_control_flag_dependencies().read_command_word(
          command_stream, nullptr, 0x4AU);
  if ((command & 0xFFFFU) == 0x8000U) return 5U;

  auto* const state = global_state_4b0770();
  const std::uint32_t preserved = state[0x11] & 0xF0U;
  const std::uint32_t merged = (command & 0xFFU) == 0xFFU
      ? preserved & 0xEFU
      : preserved | command;
  set_configuration_byte_11(state, merged);
  return 1U;
}

}  // namespace caocao::native
