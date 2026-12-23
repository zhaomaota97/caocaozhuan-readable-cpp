#include <caocao/native/action_effect_sequence.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scene_group_record_addition.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <array>
#include <cstdint>
namespace caocao::native {
namespace {
constexpr std::uintptr_t kEffectContainer = 0x004AE4C8U;
constexpr std::uintptr_t kScene = 0x004917B0U;
constexpr std::array<std::uint8_t, 8> kEffectClasses{
    0x40, 0x71, 0x72, 0x74, 0x70, 0x6F, 0xAF, 0x80};
constexpr std::array<std::uint8_t, 8> kSceneIndices{
    0x08, 0x19, 0x1A, 0x1B, 0x17, 0x21, 0x11, 0x0A};
void __fastcall destroy_resource_scene(void* scene, void*) noexcept {
  destroy_scene_members(scene, nullptr);
}
void* __fastcall initialize_resource_record(SceneResourceRecord* record, void*) noexcept {
  return clear_first_u32_and_return(record);
}
std::uint32_t __fastcall open_resource(SceneResourceRecord* record, void*, const char* path) noexcept {
  return read_lzss_resource(record, path) ? 1U : 0U;
}
std::uint32_t __fastcall decode_resource(SceneResourceRecord* record, void*, std::uint32_t index,
                                         std::uint32_t output) noexcept {
  return decompress_lzss_resource(record, static_cast<std::int32_t>(index),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(output)));
}
std::uint32_t __fastcall close_resource(SceneResourceRecord* record, void*) noexcept {
  return close_owned_handle(reinterpret_cast<std::uint32_t*>(record));
}
std::uint32_t __fastcall initialize_resource_layout(void* scene, void*, const void* output) noexcept {
  return initialize_allocation_layout(scene, output);
}
void __fastcall destroy_resource_record(SceneResourceRecord* record, void*) noexcept {
  (void)destroy_action_record(reinterpret_cast<std::uint32_t*>(record));
}
constexpr SceneResourceLoadDependencies kResourceDependencies = {
    &destroy_resource_scene, &initialize_resource_record, &open_resource,
    &decode_resource, &close_resource, &initialize_resource_layout,
    &destroy_resource_record};
std::uint32_t __cdecl default_container(void* container) noexcept {
  return container_extent_pointer(container, 0U, 0U, 4U);
}
std::uint32_t __cdecl default_load(void* scene, const char* path, std::uint8_t index,
                                   std::uint32_t output, std::uint32_t limit) noexcept {
  return load_scene_resource(scene, path, index, output, limit, kResourceDependencies);
}
std::uint8_t __cdecl default_add(void* scene, std::uint32_t unit_index) noexcept {
  return add_single_scene_group_record(scene, unit_index,
                                        scene_group_record_addition_dependencies());
}
void __cdecl default_present(void* scene, void* receiver,
                             std::uint32_t finalize_presentation) noexcept {
  present_scene_render_loop(scene, receiver, finalize_presentation);
}
void __cdecl default_destroy(void* scene) noexcept {
  destroy_scene_members(scene, nullptr);
}
constexpr ActionEffectSequenceDependencies kDefaults = {
    &default_container, &default_load, &default_add, &default_present, &default_destroy};
ActionEffectSequenceDependencies dependencies = kDefaults;
}  // namespace
ActionEffectSequenceDependencies& action_effect_sequence_dependencies() noexcept {
  return dependencies;
}
void reset_action_effect_sequence_dependencies() noexcept { dependencies = kDefaults; }
void __fastcall play_action_effect_sequence(void* receiver, void*) noexcept {
  auto& hooks = action_effect_sequence_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const container = reinterpret_cast<void*>(kEffectContainer);
  auto* const scene = reinterpret_cast<void*>(kScene);
  for (std::size_t iteration = 0; iteration < kEffectClasses.size(); ++iteration) {
    const auto effect_class = kEffectClasses[iteration];
    bytes[0x254] = effect_class;
    const auto output = hooks.container(container);
    (void)hooks.load(scene, "MEFF.E5", kSceneIndices[iteration], output, 0x44C00U);
    bool appended = false;
    for (std::size_t index = 0; index < 0x74 && bytes[0x0D + index] != 0xFFU; ++index) {
      if (bytes[0x255 + index] == effect_class &&
          hooks.add(scene, bytes[0x0D + index]) != 0U) {
        appended = true;
      }
    }
    if (appended) hooks.present(scene, receiver, 0U);
    hooks.destroy(scene);
  }
}
}  // namespace caocao::native
