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
    register_soldier_face_class, kDefaultClassStyle,
    window_proc_invoke_slot_3, false, true, "SoldierFace")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_soldier_char_class, kDefaultClassStyle,
    window_proc_invoke_slot_4, false, true, "SoldierChar")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_small_map_class, kDefaultClassStyle,
    window_proc_window_procedure_address_slot_3, true, true, "SmallMap")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_weather_class, kDefaultClassStyle,
    window_proc_invoke_slot_5, false, true, "Weather")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_effect_class, kDefaultClassStyle,
    window_proc_invoke_slot_6, false, true, "Effect")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_influence_class, kDefaultClassStyle,
    window_proc_invoke_slot_7, false, true, "Influence")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_unit_select_class, kSelectableClassStyle,
    window_proc_window_procedure_address_slot_1, false, true, "ButaiSlct")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_enemy_unit_select_class, kSelectableClassStyle,
    window_proc_window_procedure_address_slot_2, false, true, "GoButaiSlct")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_name_input_class, kSelectableClassStyle,
    window_proc_invoke_slot_8, false, false, "NamePut")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_practice_class, kSelectableClassStyle,
    window_proc_invoke_slot_9, false, false, "Practice")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_magic_effect_class, kDefaultClassStyle,
    window_proc_invoke_slot_10, false, true, "MgcEffect")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_magic_influence_class, kDefaultClassStyle,
    window_proc_invoke_slot_11, false, true, "MgcInfluence")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_practice_message_class, kSelectableClassStyle,
    window_proc_invoke_slot_12, false, false, "PracMesBox")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_skill_effect_class, kSelectableClassStyle,
    window_proc_invoke_slot_13, false, false, "TokugiEff")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_skill_influence_class, kSelectableClassStyle,
    window_proc_invoke_slot_14, false, false, "TokugiInf")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_hex_map_name_class, kDefaultClassStyle,
    window_proc_invoke_slot_1, false, true, "HexMapName")
CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION(
    register_hex_turn_name_class, kDefaultClassStyle,
    window_proc_invoke_slot_2, false, true, "HexTurnName")

#undef CAOCAO_DEFINE_WINDOW_CLASS_REGISTRATION

}  // namespace caocao::native
