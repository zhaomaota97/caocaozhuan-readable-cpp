#include <caocao/native/status_flag_helpers.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_sequence_write(
    void*, void*, std::uint32_t, const std::uint32_t*,
    std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_transition_refresh(
    void*, void*, std::uint32_t) noexcept {
  return 0;
}

constexpr StatusFlagHelperDependencies kDefaultDependencies = {
    &unavailable_sequence_write,
    &unavailable_transition_refresh,
};

StatusFlagHelperDependencies dependencies = kDefaultDependencies;

void refresh_fixed_scene() noexcept {
  (void)status_flag_helper_dependencies().refresh_transition_status_flag_helper_dependencies(
      fixed_scene_state().data(), nullptr, 0xFFFFU);
}

}  // namespace

StatusFlagHelperDependencies& status_flag_helper_dependencies() noexcept {
  return dependencies;
}

void reset_status_flag_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall clear_status_flag_and_write(
    void* sequence, void* unused_edx) noexcept {
  (void)unused_edx;
  const auto original = read_global_pulse_status_mask();
  write_global_set_status_flag_write_and_restore(static_cast<std::uint16_t>(original & 0xFFDFU));

  const std::uint32_t value = 0xFFFFU;
  (void)status_flag_helper_dependencies().write_sequence(
      sequence, nullptr, 1U, &value, sizeof(value));
  return 0;
}

std::uint32_t __fastcall set_status_flag_write_and_restore(
    void* sequence, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  const auto original = read_global_pulse_status_mask();
  write_global_set_status_flag_write_and_restore(static_cast<std::uint16_t>(original | 0x0020U));
  (void)status_flag_helper_dependencies().write_sequence(
      sequence, nullptr, 1U, &value, sizeof(value));
  refresh_fixed_scene();
  write_global_set_status_flag_write_and_restore(original);
  return 0;
}

std::uint32_t __fastcall pulse_status_mask(
    void* unused_receiver, void* unused_edx, std::uint32_t unused_argument,
    std::uint32_t mask) noexcept {
  (void)unused_receiver;
  (void)unused_edx;
  (void)unused_argument;

  const auto enabled = static_cast<std::uint32_t>(read_global_pulse_status_mask()) | mask;
  write_global_set_status_flag_write_and_restore(static_cast<std::uint16_t>(enabled));
  refresh_fixed_scene();
  const auto disabled = static_cast<std::uint32_t>(read_global_pulse_status_mask()) &
                        ~mask;
  write_global_set_status_flag_write_and_restore(static_cast<std::uint16_t>(disabled));
  return 0;
}

}  // namespace caocao::native
