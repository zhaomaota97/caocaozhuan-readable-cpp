#include <caocao/native/scene_resource_refresh.hpp>

namespace caocao::native {
namespace {

std::uint16_t resource_word_storage = 0U;
const void* source_pointer_storage = nullptr;
std::uint16_t compared_resource_word_storage = 0U;
std::uint8_t resource_storage = 0U;

void __cdecl default_retain_frame() noexcept {}
void __cdecl default_release_frame() noexcept {}

void __fastcall default_unload_resource(void*, void*) noexcept {}

void __fastcall default_load_resource(
    void*, void*, const void*, std::uint16_t) noexcept {}

std::uint32_t __cdecl default_query_status() noexcept {
  return 0U;
}

void __cdecl default_select_menu(std::int32_t) noexcept {}

const SceneResourceRefreshDependencies kDefaultDependencies = {
    &default_retain_frame,
    &default_unload_resource,
    &default_load_resource,
    &default_query_status,
    &default_select_menu,
    &default_release_frame,
    &resource_word_storage,
    &source_pointer_storage,
    &compared_resource_word_storage,
    &resource_storage,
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
  source_pointer_storage = source;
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
