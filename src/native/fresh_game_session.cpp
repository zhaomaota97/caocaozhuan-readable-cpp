#include <caocao/native/fresh_game_session.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedScene = 0x00492F90U;
constexpr std::uintptr_t kTextSurface = 0x00492F38U;
constexpr std::uintptr_t kGameStatus = 0x004B0770U;
constexpr std::uintptr_t kFixedMenuText = 0x004B0758U;
constexpr std::uintptr_t kFixedMap = 0x004B4250U;
constexpr std::uintptr_t kDirectSoundReceiver = 0x004B69B0U;
constexpr std::uintptr_t kDirectSoundModeReceiver = 0x004B69B8U;
constexpr std::uintptr_t kGameWindowSlot = 0x004B6A68U;
constexpr std::uintptr_t kSessionWindow = 0x004B5FF0U;
constexpr std::uintptr_t kSessionWindowObject = 0x004B6028U;
constexpr std::uintptr_t kLogoResource = 0x004AAB68U;
constexpr std::uintptr_t kUnitResource = 0x004AEB38U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionObject = 0x004B5DF0U;
constexpr std::uintptr_t kTimingDeadline = 0x004B1B18U;
constexpr std::uintptr_t kPreset11 = 0x00496E21U;
constexpr std::uintptr_t kPreset4 = 0x00496E22U;
constexpr std::uint32_t kUnitCount = 0x73U;
constexpr std::uint32_t kFriendlyCount = 0x23U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kConditionSlots = 0xFAU;
constexpr std::uint32_t kConditionStride = 5U;

constexpr char kLogoPath[] = "LOGO.E5";

void* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

const void* native_const_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* unit_record(std::uint32_t index) noexcept {
  return native_pointer(kUnitRecords + index * kUnitStride);
}

void __fastcall default_object_entry(void*, void*) noexcept {}

void __fastcall default_object_value_entry(
    void*, void*, std::uint32_t) noexcept {}

void __fastcall default_state_entry(void*, void*) noexcept {}

void __cdecl default_cdecl_value_entry(std::uint32_t) noexcept {}

void __cdecl default_void_entry() noexcept {}

void __fastcall default_clear_action_record(
    void* object, void*) noexcept {
  store_u32(object, 0U);
}

std::uint8_t __cdecl default_read_preset_11() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kPreset11);
}

std::uint8_t __cdecl default_read_preset_4() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kPreset4);
}

std::uint8_t __fastcall default_scene_resource_byte(
    const void*, void*) noexcept {
  return 0U;
}

void __cdecl default_load_palette_resource(
    std::uint32_t, std::uint32_t) noexcept {}

void __fastcall default_open_logo_resource(
    void*, void*, const void*) noexcept {}

void* __fastcall default_resource_data(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  return nullptr;
}

std::uint32_t __fastcall default_decode_logo_resource(
    void*, void*, std::uint32_t, void*) noexcept {
  return 0U;
}

void __fastcall default_close_logo_resource(void*, void*) noexcept {}

void __cdecl default_draw_surface_bitmap(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, void*) noexcept {}

void __cdecl default_draw_splash_text(
    SessionRect*, std::uint32_t, std::uint32_t, const void*,
    std::int32_t, std::int32_t, std::int32_t) noexcept {}

void __cdecl default_draw_menu_bar(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t, std::int32_t, const void*,
    std::int32_t) noexcept {}

void* __stdcall default_fixed_game_window() noexcept {
  return *reinterpret_cast<void**>(kGameWindowSlot);
}

void* __stdcall default_fixed_session_window() noexcept {
  return native_pointer(kSessionWindow);
}

std::int32_t __stdcall default_get_client_rect(
    void*, SessionRect* rectangle) noexcept {
  *rectangle = {};
  return 1;
}

void __cdecl default_fill_buffer(
    void* data, std::uint32_t size, std::uint8_t value) noexcept {
  std::memset(data, value, size);
}

void __fastcall default_initialize_map_camera(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {}

void __fastcall default_select_configured_unit_name(
    void*, void*, std::uint16_t* output, std::uint32_t) noexcept {
  *output = 0U;
}

void __fastcall default_set_map_origin(
    void*, void*, std::uint8_t, std::uint8_t) noexcept {}

std::uint16_t __fastcall default_read_status_word(
    const void* object, void*) noexcept {
  std::uint16_t value = 0U;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

void __cdecl default_write_map_flags(std::uint32_t) noexcept {}

std::uint32_t __fastcall default_read_map_left(
    const void* map, void*) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(map) + 0x14U);
}

void __fastcall default_store_map_left(
    void* map, void*, std::uint32_t value) noexcept {
  store_u32(static_cast<std::uint8_t*>(map) + 0x1CU, value);
}

std::uint32_t __fastcall default_read_map_top(
    const void* map, void*) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(map) + 0x18U);
}

void __fastcall default_store_map_top(
    void* map, void*, std::uint32_t value) noexcept {
  store_u32(static_cast<std::uint8_t*>(map) + 0x20U, value);
}

std::uint8_t __fastcall default_read_configuration(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0CU];
}

std::uint8_t __fastcall default_read_unit_condition(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0DU];
}

std::uint32_t __stdcall default_is_window_visible(void*) noexcept {
  return 0U;
}

std::int32_t __stdcall default_update_window(void*) noexcept {
  return 0;
}

constexpr FreshGameSessionDependencies kDefaultDependencies = {
    &default_clear_action_record,
    &default_cdecl_value_entry,
    &default_cdecl_value_entry,
    &default_object_entry,
    &default_object_entry,
    &default_object_value_entry,
    &default_fixed_session_window,
    &default_is_window_visible,
    &default_object_entry,
    &default_void_entry,
    &default_object_value_entry,
    &default_state_entry,
    &default_cdecl_value_entry,
    &default_read_preset_11,
    &default_read_preset_4,
    &default_scene_resource_byte,
    &default_void_entry,
    &default_load_palette_resource,
    &default_draw_menu_bar,
    &default_object_value_entry,
    &default_object_value_entry,
    &default_draw_splash_text,
    &default_void_entry,
    &default_object_value_entry,
    &default_void_entry,
    &default_resource_data,
    &default_open_logo_resource,
    &default_decode_logo_resource,
    &default_close_logo_resource,
    &default_draw_surface_bitmap,
    &default_fixed_game_window,
    &default_get_client_rect,
    &default_state_entry,
    &default_object_entry,
    &default_fill_buffer,
    &default_object_value_entry,
    &default_state_entry,
    &default_object_value_entry,
    &default_void_entry,
    &default_void_entry,
    &default_initialize_map_camera,
    &default_void_entry,
    &default_read_status_word,
    &default_void_entry,
    &default_write_map_flags,
    &default_void_entry,
    &default_cdecl_value_entry,
    &default_state_entry,
    &default_object_value_entry,
    &default_object_value_entry,
    &default_read_configuration,
    &default_read_unit_condition,
    &default_object_value_entry,
    &default_object_entry,
    &default_select_configured_unit_name,
    &default_set_map_origin,
    &default_object_entry,
    &default_object_entry,
    &default_void_entry,
    &default_object_entry,
    &default_update_window,
    &default_void_entry,
    &default_read_map_left,
    &default_store_map_left,
    &default_read_map_top,
    &default_store_map_top,
    &default_object_entry,
};

FreshGameSessionDependencies dependencies = kDefaultDependencies;

}  // namespace

FreshGameSessionDependencies& fresh_game_session_dependencies() noexcept {
  return dependencies;
}

void reset_fresh_game_session_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_fresh_game_session(void* state, void*) noexcept {
  auto& hooks = fresh_game_session_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);
  auto* const scene = native_pointer(kFixedScene);
  auto* const surface = native_pointer(kTextSurface);
  auto* const status = native_pointer(kGameStatus);
  auto* const map = native_pointer(kFixedMap);
  auto* const logo = native_pointer(kLogoResource);
  auto* const unit_resource = native_pointer(kUnitResource);
  auto* const action = native_pointer(kActionObject);

  std::array<std::uint8_t, 0x104U> action_record{};
  hooks.clear_action_record(action_record.data(), nullptr);
  hooks.toggle_status_ui(0U);
  hooks.update_game_window_cursor(0x0EU);
  hooks.initialize_direct_sound_receiver(
      native_pointer(kDirectSoundModeReceiver), nullptr);
  hooks.prepare_direct_sound_receiver(
      native_pointer(kDirectSoundReceiver), nullptr);
  hooks.set_direct_sound_mode(
      native_pointer(kDirectSoundReceiver), nullptr, 4U);
  if (hooks.is_window_visible(hooks.fixed_session_window()) != 0U) {
    hooks.hide_session_window(
        native_pointer(kSessionWindowObject), nullptr);
  }
  hooks.close_action_dialog();
  hooks.set_game_status_mode(status, nullptr, bytes[0]);
  hooks.set_notice_text_from_record(state, nullptr);
  hooks.clear_fixed_battle_flag(0U);

  bytes[5] = 0U;
  bytes[1] = 0U;
  bytes[2] = 0U;
  bytes[0x10U] = 0U;
  store_u32(bytes + 8U, 0U);
  bytes[0x0CU] = 0U;
  bytes[0x0DU] = 0U;
  bytes[0x0EU] = 0U;
  bytes[0x0FU] = 0U;
  store_u32(bytes + 0x4FCU, 0U);
  bytes[0x11U] = hooks.read_preset_11();
  bytes[4] = hooks.read_preset_4();
  bytes[3] = hooks.read_scene_resource_byte(scene, nullptr);
  store_u32(bytes + 0x500U, 0U);
  hooks.set_global_16bit_limits();

  hooks.refresh_surface_rectangle();
  hooks.load_palette_resource(bytes[0], 1U);

  hooks.open_logo_resource(action_record.data(), nullptr, kLogoPath);
  void* data = hooks.resource_data(logo, nullptr, 0U, 0U, 4U);
  (void)hooks.decode_logo_resource(
      action_record.data(), nullptr, 4U, data);
  hooks.close_logo_resource(action_record.data(), nullptr);
  data = hooks.resource_data(logo, nullptr, 0U, 0U, 4U);
  hooks.draw_surface_bitmap(0U, 0x38U, 0x280U, 0x190U, data);
  hooks.set_text_surface_state(surface, nullptr, 4U);

  SessionRect rectangle{};
  (void)hooks.get_client_rect(hooks.fixed_game_window(), &rectangle);
  rectangle.top = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.top) + 0x38U);
  hooks.draw_menu_bar(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      0x40, 2, 0x18, native_const_pointer(kFixedMenuText), 1);
  hooks.draw_menu_bar(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      0x40, 1, 0x15, native_const_pointer(kFixedMenuText), 1);
  hooks.set_text_surface_color(surface, nullptr, 0x12U);
  hooks.draw_splash_text(
      &rectangle, 0x20U, 0x40U, native_const_pointer(kFixedMenuText),
      1, 0, 0);
  hooks.restore_loaded_palette();

  hooks.set_session_resource_mode(state, nullptr, bytes[0]);
  for (std::uint32_t index = 0U; index < kConditionSlots; ++index) {
    auto* const slot = bytes + 0x19U + index * kConditionStride;
    slot[0] = 0xFFU;
    slot[1] = 0xFFU;
    slot[2] = 0xFFU;
    slot[3] = 0xFFU;
    slot[4] = 0xFFU;
  }
  hooks.initialize_hex_map_surface(state, nullptr);
  hooks.reset_action_object(action, nullptr);
  data = hooks.resource_data(unit_resource, nullptr, 0xC80U, 0U, 4U);
  hooks.fill_bytes(data, 0x640U, 0xFFU);
  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    hooks.initialize_unit_record(unit_record(index), nullptr, index);
  }

  hooks.wait_map_resource_thread(state, nullptr);
  hooks.set_timing_deadline(
      native_pointer(kTimingDeadline), nullptr, 0x1EU);
  hooks.wait_for_timing();
  hooks.release_and_fade_loaded_palette();
  hooks.initialize_map_camera(map, nullptr, 0U, 0x38U, 0x270U, 0x180U);
  hooks.restore_window_frame();
  const auto status_word = hooks.read_status_word(status, nullptr);
  if ((status_word & 0x4000U) != 0U) hooks.maximize_game_window();
  hooks.write_map_flags(0U);
  hooks.retain_render_frame();
  hooks.enable_game_menu(0U);
  hooks.build_battle_unit_records(state, nullptr);

  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    void* const record = unit_record(index);
    hooks.clear_unit_mask(record, nullptr, 0x80U);
    hooks.clear_configuration_mask(record, nullptr, 0x1EU);
    if (index < kFriendlyCount &&
        hooks.read_configuration(record, nullptr) != 0U &&
        hooks.read_unit_condition(record, nullptr) == 0U) {
      hooks.store_unit_condition(record, nullptr, 7U);
    }
  }
  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    void* const record = unit_record(index);
    if (hooks.read_configuration(record, nullptr) != 0U) {
      hooks.prepare_action_movement_image(record, nullptr);
    }
  }

  std::uint16_t selected_name = 0U;
  hooks.select_configured_unit_name(
      state, nullptr, &selected_name, 0U);
  hooks.set_map_origin(
      map, nullptr, static_cast<std::uint8_t>(selected_name & 0xFFU),
      static_cast<std::uint8_t>(selected_name >> 8U));
  hooks.copy_map_words(map, nullptr);
  hooks.refresh_map_region(map, nullptr);
  hooks.release_render_frame();
  hooks.close_direct_sound_receiver(
      native_pointer(kDirectSoundReceiver), nullptr);
  hooks.update_game_window_cursor(0U);
  (void)hooks.update_window(hooks.fixed_game_window());
  hooks.drain_renderer_messages();
  store_u32(bytes + 0x51CU, 0U);

  const auto map_left = hooks.read_map_left(map, nullptr);
  hooks.store_map_left(map, nullptr, map_left);
  const auto map_top = hooks.read_map_top(map, nullptr);
  hooks.store_map_top(map, nullptr, map_top);
  hooks.destroy_action_record(action_record.data(), nullptr);
}

}  // namespace caocao::native
