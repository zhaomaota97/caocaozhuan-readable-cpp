#include <caocao/native/action_text_render.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t __fastcall default_global_mode(
    const void* object, void*) noexcept {
  return first_u32_equals_one_40b0b8(object);
}

std::uint32_t __stdcall default_get_text_color(
    void* device_context) noexcept {
  return get_get_text_color_entry()(device_context);
}

std::uint32_t __fastcall default_virtual_query(
    void* object, void*, std::uint32_t argument) noexcept {
  return dispatch_vtable_20_u32(object, argument);
}

void __cdecl default_draw_text(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept {
  draw_native_text_47130c(device_context, text, count, rectangle, flags,
                          text_color, shadow_color, parameters);
}

constexpr ActionTextRenderDependencies kDefaultDependencies = {
    &default_global_mode,
    &default_get_text_color,
    &default_virtual_query,
    &default_draw_text,
};

ActionTextRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTextRenderDependencies& action_text_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_text_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_action_text_464d62(
    void* owner, void*, void* action_row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept {
  auto& hooks = dependencies;
  auto* const device_context = read_field<void*>(action_row, 0x18U);
  const auto current_color = hooks.get_text_color(device_context);
  auto shadow_color = 0xffffffffU;
  const auto needs_virtual_query = hooks.global_mode_is_one(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(0x00492e20U)), nullptr) == 0U;
  const auto virtual_result = needs_virtual_query
      ? hooks.virtual_query(owner, nullptr,
                            read_field<std::uint32_t>(action_row, 0x08U))
      : 1U;
  const auto apply_shadow = current_color != 0x00ffffffU &&
      (!needs_virtual_query || virtual_result == 0U);
  if (apply_shadow) {
    shadow_color = read_field<std::uint32_t>(owner, 0x3cU) == 0x01000015U
        ? 0x01000013U
        : 0x00ffffffU;
  }
  hooks.draw_text(device_context, text, -1, rectangle, flags, current_color,
                  shadow_color, nullptr);
}

}  // namespace caocao::native
