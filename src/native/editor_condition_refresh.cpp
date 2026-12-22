#include <caocao/native/editor_condition_refresh.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStateReceiver = 0x004B3D08U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;

std::uint32_t __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3() ? 1U : 0U;
}

void __fastcall default_store_state(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_default_store_condition_byte_01(object, value);
}

void __fastcall default_refresh_map(void* object, void*) noexcept {
  refresh_map_state(object, nullptr);
}

constexpr EditorConditionRefreshDependencies kDefaultDependencies = {
    &default_mode_is_three,
    &default_store_state,
    &default_refresh_map,
};

EditorConditionRefreshDependencies dependencies = kDefaultDependencies;

}  // namespace

EditorConditionRefreshDependencies&
editor_condition_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_editor_condition_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl refresh_editor_condition() noexcept {
  auto& hooks = editor_condition_refresh_dependencies();
  if (hooks.mode_is_three() == 0U) return;
  hooks.store_state(reinterpret_cast<void*>(kStateReceiver), nullptr, 6U);
  hooks.refresh_map(reinterpret_cast<void*>(kMapReceiver), nullptr);
}

}  // namespace caocao::native
