#include <caocao/native/scene_transition_update.hpp>

#include <caocao/native/sequence_control_flow.hpp>
#include <caocao/native/status_flag_helpers.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSentinelWord = 0x0049EFA8U;
constexpr std::uintptr_t kTransitionState = 0x004ABF9CU;
constexpr std::uintptr_t kFixedScene = 0x00492F90U;

std::uint16_t __cdecl default_read_sentinel() noexcept {
  std::uint16_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(kSentinelWord),
              sizeof(value));
  return value;
}

std::uint32_t __cdecl default_read_transition_state() noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(kTransitionState),
              sizeof(value));
  return value;
}

std::uint32_t __fastcall default_process_status(
    void* scene, void* unused_edx, std::uint16_t value) noexcept {
  (void)value;
  return process_sequence_status_4182a4(scene, unused_edx);
}

std::uint32_t __fastcall default_set_status_and_process(
    void* scene, void* unused_edx, std::uint16_t value) noexcept {
  return set_status_flag_write_and_restore_4181dd(
      scene, unused_edx, value);
}

constexpr SceneTransitionUpdateDependencies kDefaultDependencies = {
    &default_read_sentinel,
    &default_read_transition_state,
    &default_process_status,
    &default_set_status_and_process,
};

SceneTransitionUpdateDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneTransitionUpdateDependencies&
scene_transition_update_dependencies() noexcept {
  return dependencies;
}

void reset_scene_transition_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_scene_transition_update(
    std::uint16_t mode, std::uint16_t value) noexcept {
  auto& hooks = scene_transition_update_dependencies();
  if (hooks.read_sentinel_word() != 0U ||
      hooks.read_transition_state() == 2U) {
    return 0U;
  }
  auto* const scene = reinterpret_cast<void*>(kFixedScene);
  if (mode == 0U) {
    (void)hooks.process_status(scene, nullptr, 0U);
  } else if (mode == 1U) {
    (void)hooks.set_status_and_process(scene, nullptr, value);
  }
  return 0U;
}

}  // namespace caocao::native
