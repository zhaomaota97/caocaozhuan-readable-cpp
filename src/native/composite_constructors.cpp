#include <caocao/native/composite_constructors.hpp>

#include <caocao/native/dialog_session.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextWindowVtable472960 = 0x00486fe8U;
constexpr std::uint32_t kTextCompositeVtable472a50 = 0x00487010U;
constexpr std::uint32_t kLayoutCompositeVtable472ab0 = 0x00487038U;
constexpr std::uint32_t kTextLayoutVtable472cb0 = 0x004870e8U;
constexpr std::uint32_t kRenderTableVtable472f50 = 0x00487278U;

void* offset_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* __fastcall construct_window_image(void* object) {
  return initialize_window_image_object(object);
}

void __fastcall destroy_window_image(void* object) {
  destroy_subobject(object);
}

}  // namespace

void* __fastcall construct_text_window_run(void* object, void*) noexcept {
  (void)initialize_text_window_base(object);
  (void)initialize_window_image_object(offset_pointer(object, 0x2028U));
  store_u32(object, 0x00U, kTextWindowVtable472960);
  return object;
}

void* __fastcall construct_text_layout_composite(
    void* object, void*) noexcept {
  (void)initialize_text_composite_construct_text_layout_composite(object);
  (void)construct_layout_render_composite(
      offset_pointer(object, 0x24U), nullptr);
  store_u32(object, 0x00U, kTextCompositeVtable472a50);
  return object;
}

void* __fastcall construct_layout_render_composite(
    void* object, void*) noexcept {
  (void)initialize_layout_object_construct_layout_render_composite(object);
  (void)initialize_render_block_construct_layout_render_composite(offset_pointer(object, 0x54U), nullptr);
  store_u32(object, 0x00U, kLayoutCompositeVtable472ab0);
  store_u32(object, 0x50U, 0U);
  store_u32(object, 0x2cU, load_u32(object, 0x28U));
  store_u32(object, 0x34U, load_u32(object, 0x30U));
  return object;
}

void* __fastcall construct_nested_text_layout(
    void* object, void*) noexcept {
  (void)initialize_text_layout_object_initialize_text_layout(object);
  (void)initialize_text_layout_construct_nested_text_layout_slot_1(offset_pointer(object, 0x5cU), nullptr);
  (void)initialize_text_layout_construct_nested_text_layout_slot_2(offset_pointer(object, 0xdb4U), nullptr);
  (void)initialize_text_object(offset_pointer(object, 0xe8cU));
  store_u32(object, 0x00U, kTextLayoutVtable472cb0);
  store_u32(object, 0x50U, 0U);
  store_u32(object, 0x54U, 0U);
  return object;
}

void* __fastcall construct_render_table(void* object, void*) noexcept {
  for (std::uint32_t index = 0; index < 3U; ++index) {
    (void)initialize_render_block_construct_layout_render_composite(
        offset_pointer(object, 0x30U + index * 0x20U), nullptr);
  }
  construct_object_range_forward(
      offset_pointer(object, 0x90U), 0x14U, 3,
      &construct_window_image, &destroy_window_image);
  store_u32(object, 0x00U, kRenderTableVtable472f50);
  store_u32(object, 0x04U, 0U);
  store_u32(object, 0x20U, 0U);
  store_u32(object, 0x24U, 0U);
  static_cast<std::uint8_t*>(object)[0x28U] = 3U;
  store_u32(object, 0x2cU, 0U);
  return object;
}

void __fastcall destroy_layout_windows(void* object, void*) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_windows_object(offset_pointer(object, 0x24U));
  (void)cleanup_subobject(object, nullptr);
}

void __fastcall destroy_composite_subobjects(
    void* object, void*) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_windows_object(offset_pointer(object, 0x24U));
  (void)cleanup_subobject(object, nullptr);
}

void __fastcall destroy_nested_text_layout(void* object, void*) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_subobject(offset_pointer(object, 0xe8cU));
  hooks.destroy_windows_object(offset_pointer(object, 0xdb4U));
  hooks.destroy_windows_object(offset_pointer(object, 0x5cU));
  hooks.destroy_vtable_object(object);
}

namespace {

void __fastcall range_destroy(void* object) noexcept {
  native_object_lifecycle_dependencies().destroy_subobject(object);
}

}  // namespace

void __fastcall destroy_window_image_range(
    void* object, void*) noexcept {
  destroy_object_range_reverse_default_destroy_action_objects(
      offset_pointer(object, 0x90U), 0x14U, 3,
      &range_destroy);
}

void __fastcall destroy_window_image_roots(void* object, void*) noexcept {
  destroy_window_image_range(offset_pointer(object, 0x6a0U), nullptr);
  native_object_lifecycle_dependencies().destroy_windows_object(
      offset_pointer(object, 0x08U));
}

void __fastcall destroy_nested_windows(void* object, void*) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_subobject(offset_pointer(object, 0x27cU));
  destroy_window_image_range(offset_pointer(object, 0x1b0U), nullptr);
  hooks.destroy_windows_object(offset_pointer(object, 0xe0U));
  hooks.destroy_windows_object(offset_pointer(object, 0x0cU));
}

void __fastcall destroy_nested_subobjects(void* object, void*) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_subobject(offset_pointer(object, 0x778U));
  hooks.destroy_windows_object(offset_pointer(object, 0x6a0U));
  hooks.destroy_windows_object(offset_pointer(object, 0x0cU));
}

void* __fastcall destroy_draw_state(
    void* object, void*, std::uint32_t flags) noexcept {
  (void)draw_state_wrapper_dependencies().cleanup(object, nullptr);
  if ((flags & 1U) != 0U) {
    native_object_lifecycle_dependencies().free_heap_block_default_free_heap_block(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object)));
  }
  return object;
}

void* __fastcall construct_nested_window(
    void* object, void*) noexcept {
  (void)initialize_text_base_object(offset_pointer(object, 0x0cU));
  (void)initialize_text_layout_object_construct_nested_window(offset_pointer(object, 0x6a0U));
  (void)initialize_text_object(offset_pointer(object, 0x778U));
  store_u32(object, 0x00U, 0U);
  static_cast<std::uint8_t*>(object)[0x08U] = 0U;
  return object;
}

void __fastcall destroy_window_base(void* object, void*) noexcept {
  native_object_lifecycle_dependencies().destroy_subobject(
      offset_pointer(object, 0x2028U));
  (void)destroy_destroy_lambda_members(object, nullptr);
}

}  // namespace caocao::native
