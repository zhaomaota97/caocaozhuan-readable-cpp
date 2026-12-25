#include <caocao/native/scene_resource_refresh.hpp>

#include <caocao/native/map_hover_popup.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_object_state.hpp>

namespace caocao::native {
namespace {

auto* const kNativeResourceWord = reinterpret_cast<volatile std::uint16_t*>(
    static_cast<std::uintptr_t>(0x00498078u));
auto* const kNativeSourcePointer = reinterpret_cast<const void* volatile*>(
    static_cast<std::uintptr_t>(0x004a1108u));
auto* const kNativeComparedResourceWord =
    reinterpret_cast<volatile std::uint16_t*>(
        static_cast<std::uintptr_t>(0x0049cee4u));
auto* const kNativeResource = reinterpret_cast<void*>(
    static_cast<std::uintptr_t>(0x004b6028u));

const SceneResourceRefreshDependencies kDefaultDependencies = {
    &retain_render_frame,
    &hide_main_window_if_unmarked,
    &load_native_scene_resource_popup,
    &query_native_scene_resource_status,
    &update_game_window_cursor,
    &release_render_frame,
    kNativeResourceWord,
    kNativeSourcePointer,
    kNativeComparedResourceWord,
    kNativeResource,
};

SceneResourceRefreshDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneResourceRefreshDependencies&
scene_resource_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_scene_resource_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void set_scene_resource_source_pointer(const void* source) noexcept {
  *kNativeSourcePointer = source;
}

void __fastcall load_native_scene_resource_popup(
    void* object, void* unused_edx, const void* text,
    std::uint16_t record_index) noexcept {
  update_map_hover_popup(
      object, unused_edx, static_cast<const std::uint8_t*>(text),
      record_index);
}

std::uint32_t __cdecl query_native_scene_resource_status() noexcept {
  return discard_word();
}

void __cdecl refresh_scene_resource() noexcept {
  auto& hooks = scene_resource_refresh_dependencies();
  if (*hooks.resource_word == 0xffffU) {
    hooks.unload_resource(hooks.resource, nullptr);
    hooks.select_menu(0);
    return;
  }

  hooks.retain_frame();
  const auto masked_word = static_cast<std::uint16_t>(
      *hooks.resource_word & 0x7fffU);
  if (*hooks.source_pointer != nullptr) {
    hooks.load_resource(hooks.resource, nullptr, *hooks.source_pointer,
                        masked_word);
  } else {
    hooks.unload_resource(hooks.resource, nullptr);
  }

  std::int32_t selected = 0;
  const auto current_word = *hooks.resource_word;
  if (current_word != 0xffffU &&
      current_word != *hooks.compared_resource_word &&
      hooks.query_status() != 0U) {
    selected = 1;
  }
  hooks.select_menu(selected);
  hooks.release_frame();
}

}  // namespace caocao::native
