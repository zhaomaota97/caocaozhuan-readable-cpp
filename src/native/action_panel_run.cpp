#include <caocao/native/action_panel_run.hpp>

#include <caocao/native/action_panel_initialize.hpp>
#include <caocao/native/action_panel_render.hpp>
#include <caocao/native/action_panel_secondary.hpp>
#include <caocao/native/action_panel_tail.hpp>
#include <caocao/native/action_panel_update.hpp>
#include <caocao/native/action_ready_check.hpp>
#include <caocao/native/action_value_display.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

void __fastcall default_initialize(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept {
  initialize_action_panel_4061fc(
      receiver, unused_edx, acting_unit, target_unit);
}

std::uint32_t __fastcall default_ready(
    void* receiver, void* unused_edx) noexcept {
  return check_action_ready_406181(receiver, unused_edx);
}

void __fastcall default_finish(void* receiver, void* unused_edx) noexcept {
  refresh_action_value_display_405c6c(receiver, unused_edx);
}

void __fastcall default_render(void* receiver, void* unused_edx) noexcept {
  render_action_panel_405744(receiver, unused_edx);
}

void __fastcall default_update(
    void* receiver, void* unused_edx) noexcept {
  update_action_panel_405e03(receiver, unused_edx);
}

void __fastcall default_secondary(
    void* receiver, void* unused_edx) noexcept {
  update_action_panel_secondary_405889(receiver, unused_edx);
}

void __fastcall default_tail(void* receiver, void* unused_edx) noexcept {
  finish_action_panel_40639a(receiver, unused_edx);
}

const ActionPanelRunDependencies kDefaultDependencies = {
    &default_initialize,
    &default_update,
    &default_render,
    &default_secondary,
    &default_ready,
    &default_finish,
    &default_tail,
};

ActionPanelRunDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionPanelRunDependencies& action_panel_run_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_run_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall run_action_panel_4064f1(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept {
  (void)unused_edx;
  auto& hooks = action_panel_run_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  hooks.initialize_4061fc(
      receiver, nullptr, acting_unit, target_unit);
  bytes[0x608U] = 0U;
  while (bytes[0x608U] < 2U) {
    hooks.update_405e03(receiver, nullptr);
    hooks.render_405744(receiver, nullptr);
    hooks.secondary_405889(receiver, nullptr);
    if (hooks.ready_406181(receiver, nullptr) == 0U) break;
    ++bytes[0x608U];
  }
  hooks.finish_405c6c(receiver, nullptr);
  hooks.tail_40639a(receiver, nullptr);
}

}  // namespace caocao::native
