#include <caocao/native/action_mode_choice.hpp>

#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t* __fastcall default_reset(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return reinterpret_cast<std::uint32_t*>(copy_selected_record_nondigits_4430e0(
      static_cast<const std::uint32_t*>(object)));
}

std::uint32_t __cdecl default_title(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action_42f699(mode, arguments);
}

constexpr ActionModeChoiceDependencies kDefaultDependencies = {
    &default_reset,
    &default_title,
};

ActionModeChoiceDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionModeChoiceDependencies& action_mode_choice_dependencies() noexcept {
  return dependencies;
}

void reset_action_mode_choice_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall choose_action_mode_43fbd0(
    void* object, void* unused_edx, std::uint32_t mode) noexcept {
  (void)unused_edx;
  const auto mode_byte = static_cast<std::uint8_t>(mode);
  if (mode_byte < 4U) {
    static_cast<std::uint8_t*>(object)[5] = mode_byte;
    return;
  }

  auto* const value = action_mode_choice_dependencies().reset_selected_record(
      object, nullptr);
  const std::uint32_t arguments[2] = {
      0x0048E030U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value)),
  };
  (void)action_mode_choice_dependencies().run_title_action(0U, arguments);
}

}  // namespace caocao::native
