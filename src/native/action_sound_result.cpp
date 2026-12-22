#include <caocao/native/action_sound_result.hpp>

#include <caocao/native/action_sound_dispatch.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionSoundState = 0x00497750U;

void __fastcall default_set_bits(
    void* object, void* unused_edx, std::uint32_t bits) noexcept {
  (void)unused_edx;
  set_byte_bits(object, bits);
}

const ActionSoundResultDependencies kDefaultDependencies = {
    &dispatch_action_sound,
    &default_set_bits,
};

ActionSoundResultDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSoundResultDependencies&
action_sound_result_dependencies() noexcept {
  return dependencies;
}

void reset_action_sound_result_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall mark_action_sound_result(
    void* object, void* unused_edx, std::uint8_t sound) noexcept {
  (void)unused_edx;
  auto& hooks = action_sound_result_dependencies();
  const auto result = hooks.dispatch_action_sound_result_dependencies(
      reinterpret_cast<void*>(kActionSoundState), nullptr, sound,
      static_cast<std::uint8_t*>(object)[4], 1, 0);
  if (result != 0U) hooks.set_bits_action_restore_unit_dependencies(object, nullptr, 6U);
}

}  // namespace caocao::native
