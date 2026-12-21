#include <caocao/native/window_class_registration.hpp>

#include <caocao/native/native_window_procedures.hpp>

#include <type_traits>

namespace caocao::native {
namespace {

using WindowProcedureEntry = std::uintptr_t (__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t);

struct WindowClassA {
  std::uint32_t style;
  WindowProcedureEntry window_procedure;
  std::int32_t class_extra_bytes;
  std::int32_t window_extra_bytes;
  void* instance;
  void* icon;
  void* cursor;
  void* background;
  const char* menu_name;
  const char* class_name;
};

static_assert(sizeof(WindowClassA) == 0x28U);
static_assert(alignof(WindowClassA) == 4U);
static_assert(std::is_standard_layout_v<WindowClassA>);

constexpr std::uint32_t kDefaultClassStyle = 3U;
constexpr std::uint32_t kSelectableClassStyle = 0x0bU;
constexpr std::uint32_t kSystemBackground = 6U;
constexpr std::uintptr_t kArrowCursor = 0x7f00U;
constexpr std::uintptr_t kSmallMapIcon = 0x89U;

void* __stdcall default_load_cursor(
    void* instance, const void* cursor_name) noexcept {
  return load_cursor(instance, cursor_name);
}

void* __stdcall default_load_icon(
    void* instance, const void* icon_name) noexcept {
  return load_icon(instance, icon_name);
}

std::uint32_t __stdcall default_register_class(
    const void* window_class) noexcept {
  return register_class(window_class);
}

NativeWindowClassRegistrationDependencies dependencies = {
    &default_load_cursor,
    &default_load_icon,
    &default_register_class,
};

std::uint32_t register_window_class(
    void* instance, std::uint32_t style, WindowProcedureEntry procedure,
    bool load_small_map_icon, bool load_arrow_cursor,
    const char* class_name) noexcept {
  WindowClassA window_class{};
  window_class.style = style;
  window_class.window_procedure = procedure;
  window_class.instance = instance;

  auto& hooks = window_class_registration_dependencies();
  if (load_small_map_icon) {
    window_class.icon = hooks.load_icon(
        instance, reinterpret_cast<const void*>(kSmallMapIcon));
  }
  if (load_arrow_cursor) {
    window_class.cursor = hooks.load_cursor(
        nullptr, reinterpret_cast<const void*>(kArrowCursor));
  }
  window_class.background =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kSystemBackground));
  window_class.class_name = class_name;

  return hooks.register_class(&window_class) & 0xffffU;
}

}  // namespace

NativeWindowClassRegistrationDependencies&
window_class_registration_dependencies() noexcept {
  return dependencies;
}

void reset_window_class_registration_dependencies() noexcept {
  dependencies = {
      &default_load_cursor,
      &default_load_icon,
      &default_register_class,
  };
}

#define CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(                         \
    name, style, procedure, icon, cursor, class_name)                    \
  std::uint32_t __cdecl name(void* instance) noexcept {                  \
    return register_window_class(instance, style, &procedure, icon,      \
                                 cursor, class_name);                    \
  }

CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_soldier_face_class_45fbbe, kDefaultClassStyle,
    window_proc_46032b, false, true, "SoldierFace")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_soldier_char_class_45fc27, kDefaultClassStyle,
    window_proc_460376, false, true, "SoldierChar")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_small_map_class_45fc90, kDefaultClassStyle,
    window_proc_4603c1, true, true, "SmallMap")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_weather_class_45fd04, kDefaultClassStyle,
    window_proc_460511, false, true, "Weather")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_effect_class_45fd6d, kDefaultClassStyle,
    window_proc_46055c, false, true, "Effect")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_influence_class_45fdd6, kDefaultClassStyle,
    window_proc_4605a7, false, true, "Influence")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_unit_select_class_45fe3f, kSelectableClassStyle,
    window_proc_45f201, false, true, "ButaiSlct")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_enemy_unit_select_class_45fea8, kSelectableClassStyle,
    window_proc_45f427, false, true, "GoButaiSlct")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_name_input_class_45ff11, kSelectableClassStyle,
    window_proc_4605f2, false, false, "NamePut")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_practice_class_45ff71, kSelectableClassStyle,
    window_proc_46063d, false, false, "Practice")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_magic_effect_class_45ffd1, kDefaultClassStyle,
    window_proc_460688, false, true, "MgcEffect")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_magic_influence_class_46003a, kDefaultClassStyle,
    window_proc_4606d3, false, true, "MgcInfluence")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_practice_message_class_4600a3, kSelectableClassStyle,
    window_proc_46071e, false, false, "PracMesBox")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_skill_effect_class_460103, kSelectableClassStyle,
    window_proc_460769, false, false, "TokugiEff")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_skill_influence_class_460163, kSelectableClassStyle,
    window_proc_4607b4, false, false, "TokugiInf")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_hex_map_name_class_4601c3, kDefaultClassStyle,
    window_proc_460295, false, true, "HexMapName")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_hex_turn_name_class_46022c, kDefaultClassStyle,
    window_proc_4602e0, false, true, "HexTurnName")

#undef CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION

}  // namespace caocao::native
