#include <caocao/native/startup_logo.hpp>

#include <caocao/native/action_record_order.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/resource_record_loaders.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_credits_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

namespace {

constexpr std::uintptr_t kBitmapContainer = 0x004AAB68U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kAvatarResource = 0x004AC538U;
constexpr std::uintptr_t kAvatarPixels = 0x004AD0A8U;
constexpr std::uintptr_t kAvatarBackup = 0x004AAB98U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kCdAudioHolder = 0x004B69B8U;
constexpr std::uintptr_t kNativeTextRecordIndex = 0x004B2B28U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kTextRecordBytes = 200U;

constexpr char kLogoResource[] = "LOGO.E5";
constexpr char kFinalLevelPlaceholder[] = "Lv --";
constexpr char kFinalLevelFormat[] = "Lv %2u";
constexpr std::array<std::uint8_t, 13> kFinalClassTitle = {
    0xD7, 0xEE, 0xD6, 0xD5, 0xB2, 0xBF, 0xB6, 0xD3, 0xCA, 0xF4,
    0xD0, 0xD4, 0x00};
constexpr char kStringFormat[] = "%s";

constexpr std::array<const char*, 53> kClassNames = {
    "\xC8\xBA\xD0\xDB",             "\xD3\xA2\xD0\xDB",
    "\xB0\xD4\xCD\xF5",             "\xC7\xE1\xB2\xBD\xB1\xF8",
    "\xD6\xD8\xB2\xBD\xB1\xF8",     "\xBD\xFC\xCE\xC0\xB1\xF8",
    "\xB9\xAD\xB1\xF8",             "\xE5\xF3\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xB1\xF8",     "\xC7\xE1\xC6\xEF\xB1\xF8",
    "\xD6\xD8\xC6\xEF\xB1\xF8",     "\xC7\xD7\xCE\xC0\xB6\xD3",
    "\xB9\xAD\xC6\xEF\xB1\xF8",     "\xE5\xF3\xC6\xEF\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xC6\xEF\xB1\xF8", "\xC7\xE1\xC5\xDA\xB3\xB5",
    "\xD6\xD8\xC5\xDA\xB3\xB5",     "\xC5\xD9\xF6\xA8\xB3\xB5",
    "\xCE\xE4\xCA\xF5\xBC\xD2",     "\xC8\xAD\xCA\xBF",
    "\xC8\xAD\xCA\xA5",             "\xD4\xF6\xB1\xF8",
    "\xD2\xE5\xD4\xF6",             "\xBA\xC0\xBD\xDC",
    "\xB2\xDF\xCA\xBF",             "\xB2\xCE\xC4\xB1",
    "\xBE\xFC\xCA\xA6",             "\xB7\xE7\xCB\xAE\xCA\xBF",
    "\xB7\xBD\xCA\xF5\xCA\xBF",     "\xCF\xC9\xCA\xF5\xCA\xBF",
    "\xB5\xC0\xCA\xBF",             "\xBB\xC3\xCA\xF5\xCA\xBF",
    "\xD1\xFD\xCA\xF5\xCA\xBF",     "\xC6\xEF\xC2\xED\xB2\xDF\xCA\xBF",
    "\xC6\xEF\xC2\xED\xB2\xCE\xC4\xB1", "\xC6\xEF\xC2\xED\xBE\xFC\xCA\xA6",
    "\xCE\xE8\xC4\xEF",             "\xCE\xE8\xBC\xA7",
    "\xCE\xD7\xC5\xAE",             "\xCE\xF7\xC1\xD9\xC6\xEF\xB1\xF8",
    "\xBB\xC6\xBD\xED\xBE\xFC",     "\xBA\xA3\xB5\xC1",
    "\xD1\xB1\xD0\xDC\xCA\xA6",     "\xD1\xB1\xBB\xA2\xCA\xA6",
    "\xB6\xBC\xB6\xBD",             "\xD6\xE4\xCA\xF5\xCA\xBF",
    "\xCF\xC9\xC8\xCB",             "\xEA\xA2\xD6\xD8\xB6\xD3",
    "\xC1\xB8\xB2\xDD\xB6\xD3",     "\xC4\xBE\xC8\xCB",
    "\xCD\xC1\xC5\xBC",             "\xBB\xCA\xB5\xDB",
    "\xB0\xD9\xD0\xD5",
};

using NativeResource = std::array<std::uint8_t, 0x110>;
using NativeAudioHolder = std::array<std::uint8_t, 0x10>;

std::uint32_t text_record_index = 0U;
std::array<std::uint8_t, 0x20> cd_audio_holder_storage{};

std::uint8_t* storage_pointer(std::uintptr_t address) noexcept {
  if (address < kObjectTableStorageBase ||
      address >= kObjectTableStorageBase + object_table_storage().size()) {
    return nullptr;
  }
  return object_table_storage().data() +
      (address - kObjectTableStorageBase);
}

std::uint8_t* action_record(std::uint32_t index) noexcept {
  if (index >= 0x200U) return nullptr;
  return storage_pointer(kActionRecords + index * kActionRecordStride);
}

void* resident_pointer(void* pointer) noexcept {
  if (auto* const mapped = storage_pointer(
          reinterpret_cast<std::uintptr_t>(pointer))) {
    return mapped;
  }
  return pointer;
}

void* cd_audio_holder(void* pointer) noexcept {
  if (reinterpret_cast<std::uintptr_t>(pointer) == kCdAudioHolder &&
      !native_image_is_mapped()) {
    return cd_audio_holder_storage.data();
  }
  return resident_pointer(pointer);
}

std::uint32_t __fastcall default_container(
    void* receiver, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      resident_pointer(receiver), offset, first_index, count);
}

std::int32_t __fastcall default_record_width(
    const void* record, void* unused) noexcept {
  return dialog_record_width(record, unused);
}

bool __cdecl default_record_configuration_is_clear(
    std::uint32_t index) noexcept {
  return action_record_configuration_is_clear(index);
}

std::uint8_t* __cdecl default_copy_nondigits(void* record) noexcept {
  return copy_nondigits(record);
}

void* __cdecl default_copy_pixels(
    const void* source, void* destination, std::uint32_t count) noexcept {
  return move_bytes_copy_bytes(destination, source, count);
}

std::uint32_t __fastcall default_close_owned(
    std::uint32_t* handle) noexcept {
  return close_owned_handle(handle);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decode_lzss_resource(
      resource, nullptr, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_release_owned(
    std::uint32_t* handle) noexcept {
  return release_owned_handle(handle);
}

void __cdecl default_load_palette(
    std::uint32_t index, std::uint32_t resource_mode) noexcept {
  load_palette_resource(
      index, static_cast<std::uint8_t>(resource_mode));
}

void __cdecl default_select_surface(std::uint32_t index) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(index));
}

void __cdecl default_configure_primary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

void __cdecl default_configure_secondary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_secondary_surface(state, color, tail_color);
}

void __cdecl default_set_text_state(std::uint32_t value) noexcept {
  auto& cursor = fixed_text_layout_cursor();
  set_text_surface_state(
      cursor.surface, static_cast<std::uint8_t>(value));
}

void __cdecl default_set_text_shadow(std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor(), value);
}

void __cdecl default_set_text_color(std::uint32_t value) noexcept {
  auto& cursor = fixed_text_layout_cursor();
  set_text_surface_color(
      cursor.surface, static_cast<std::uint8_t>(value));
}

void __cdecl default_set_text_shadow_color(std::uint32_t value) noexcept {
  set_text_shadow_index(fixed_text_layout_cursor(), value);
}

void __cdecl default_set_text_tail_color(std::uint32_t value) noexcept {
  auto& cursor = fixed_text_layout_cursor();
  set_text_surface_tail_color(
      cursor.surface, static_cast<std::uint8_t>(value));
}

void __cdecl default_move_text(
    std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x, y);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_draw_oriented_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  draw_splash_text(
      rectangle, half_width, height, text, center, top_left, length);
}

const char* __cdecl default_class_name(std::uint8_t index) noexcept {
  return index < kClassNames.size() ? kClassNames[index] : "";
}

void __cdecl default_draw_formatted(
    const char* format, const std::uint32_t* arguments,
    std::uint32_t count) noexcept {
  switch (count) {
    case 0U:
      draw_formatted_text(
          nullptr, reinterpret_cast<const std::uint8_t*>(format));
      break;
    case 1U:
      draw_formatted_text(
          nullptr, reinterpret_cast<const std::uint8_t*>(format),
          arguments[0]);
      break;
    case 2U:
      draw_formatted_text(
          nullptr, reinterpret_cast<const std::uint8_t*>(format),
          arguments[0], arguments[1]);
      break;
    default: break;
  }
}

std::uint32_t __fastcall default_stop_cd_audio(void* holder) noexcept {
  return stop_cd_audio(cd_audio_holder(holder));
}

void __fastcall default_select_cd_track(
    void* holder, std::uint32_t track) noexcept {
  select_cd_track(cd_audio_holder(holder), nullptr, track, 1U);
}

void __fastcall default_stop_sound(void*) noexcept {
  stop_direct_sound_play_direct_sound(
      reinterpret_cast<DirectSoundState*>(fixed_global_sound_state()));
}

void __fastcall default_initialize_holder(void* holder) noexcept {
  *static_cast<std::uint32_t*>(holder) = 0U;
}

void __fastcall default_destroy_holder(void* holder) noexcept {
  (void)release_owned_handle(static_cast<std::uint32_t*>(holder));
}

void __cdecl default_run_cursor_hold(std::uint32_t amount) noexcept {
  run_cursor_hold_iterations(static_cast<std::int32_t>(amount));
}

constexpr StartupLogoDependencies kDefaultDependencies = {
    &load_resource_record, &default_record_width,
    &default_record_configuration_is_clear, &default_copy_nondigits,
    &default_container, &default_open_resource, &default_decode_resource,
    &default_close_owned, &default_release_owned, &default_select_surface,
    &refresh_selected_surface, &default_configure_primary,
    &default_configure_secondary, &default_set_text_state,
    &default_set_text_shadow, &default_set_text_color,
    &default_set_text_shadow_color, &default_set_text_tail_color,
    &default_move_text,
    &default_draw_bitmap, &default_capture_bitmap, &string_length,
    &default_draw_oriented_text, &default_draw_formatted, &fill_u32,
    &grayscale_palette_bitmap, &default_copy_pixels,
    &blend_indexed_bitmap, &default_class_name, &retain_render_frame,
    &release_render_frame, &set_timing_deadline_default_set_deadline,
    &wait_for_timing, &animate_loaded_palette, &restore_loaded_palette,
    &release_and_fade_loaded_palette, &sort_action_record_order,
    &default_load_palette, &render_startup_title,
    &render_startup_credits, &default_stop_cd_audio,
    &default_select_cd_track, &default_stop_sound,
    &default_run_cursor_hold, &default_initialize_holder,
    &default_initialize_holder, &default_destroy_holder,
    &default_destroy_holder, &render_startup_logo_text,
    &render_startup_logo_page, &render_startup_logo_frame,
};

StartupLogoDependencies dependencies = kDefaultDependencies;

std::int32_t add_signed(std::int32_t value,
                        std::int32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(value) +
      static_cast<std::uint32_t>(amount));
}

void remove_prefix(std::uint8_t* record) noexcept {
  for (std::size_t index = 0U; record[index] != 0U; ++index) {
    record[index] = record[index + 1U];
  }
}

void draw_formatted(
    const std::uint8_t* format, const std::uint32_t* arguments,
    std::uint32_t count) noexcept {
  startup_logo_dependencies().draw_formatted(
      reinterpret_cast<const char*>(format), arguments, count);
}

void draw_formatted_zero(const std::uint8_t* format) noexcept {
  draw_formatted(format, nullptr, 0U);
}

void draw_formatted_string(
    const std::uint8_t* format, const char* text) noexcept {
  const std::uint32_t arguments[1] = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))};
  draw_formatted(format, arguments, 1U);
}

void draw_formatted_u32(
    const std::uint8_t* format, std::uint32_t value) noexcept {
  const std::uint32_t arguments[1] = {value};
  draw_formatted(format, arguments, 1U);
}

void draw_formatted_pair(
    const std::uint8_t* format, std::uint32_t first,
    std::uint32_t second) noexcept {
  const std::uint32_t arguments[2] = {first, second};
  draw_formatted(format, arguments, 2U);
}

void set_text_layout(std::uint32_t state, std::uint32_t shadow,
                     std::uint32_t color, std::uint32_t shadow_index,
                     std::uint32_t tail_color) noexcept {
  auto& hooks = startup_logo_dependencies();
  hooks.set_text_state(state);
  hooks.set_text_shadow(shadow);
  hooks.set_text_color(color);
  hooks.set_text_shadow_color(shadow_index);
  hooks.set_text_tail_color(tail_color);
}
constexpr std::array<std::uint8_t, 7> kProductionTitle = {
    0xD7, 0xDC, 0xD6, 0xC6, 0xD7, 0xF7, 0x00};
constexpr std::array<char, 14> kAuthorName = {
    'E', 'I', 'J', 'I', ' ', 'F', 'U', 'K', 'U', 'Z', 'A', 'W', 'A', 0};
constexpr char kSpecialPortraitTitle[] = "????";
constexpr std::array<std::uint8_t, 9> kBattleResult = {
    0xD7, 0xEE, 0xD6, 0xD5, 0xD5, 0xBD, 0xBC, 0xA8, 0x00};
constexpr std::array<std::uint8_t, 17> kBattleTotalsPlaceholder = {
    0xB3, 0xF6, 0xD5, 0xF3, 0xB4, 0xCE, 0xCA, 0xFD, 0x20,
    0x2D, 0x2D, 0x20, 0x20, 0xB3, 0xB7, 0xCD, 0x00};
constexpr std::array<std::uint8_t, 28> kBattleTotalsFormat = {
    0xB3, 0xF6, 0xD5, 0xF3, 0xB4, 0xCE, 0xCA, 0xFD, 0x20, 0x25,
    0x32, 0x75, 0x20, 0x20, 0xB3, 0xB7, 0xCD, 0xCB, 0xB4, 0xCE,
    0xCA, 0xFD, 0x20, 0x25, 0x32, 0x75, 0x00, 0x00};
constexpr std::array<std::uint8_t, 9> kFinalLevelTitle = {
    0xD7, 0xEE, 0xD6, 0xD5, 0xB5, 0xC8, 0xBC, 0xB6, 0x00};

struct LogoTextScan {
  std::uint32_t end_index;
  std::int32_t first_y;
};

LogoTextScan scan_logo_text_records() noexcept {
  auto& hooks = startup_logo_dependencies();
  std::array<std::uint8_t, kTextRecordBytes + 1U> record{};
  std::uint32_t scan_index = startup_logo_text_record_index();
  std::uint32_t ordinary = 0U;
  std::uint32_t prefixed = 0U;
  std::uint32_t followed = 0U;
  std::uint32_t extra_prefixed = 0U;

  for (;;) {
    hooks.load_record(record.data(), scan_index + 800U);
    ++scan_index;
    if (record[0] == 0x3BU) break;
    if (record[0] == 0x2FU && record[1] == 0x2FU) continue;
    if (record[0] == 0x25U) {
      if (prefixed != 0U && record[1] != 0x20U) ++extra_prefixed;
      ++prefixed;
    } else {
      if (ordinary != 0U || prefixed != 0U) ++followed;
      ++ordinary;
    }
  }

  const auto height = ordinary * 0x40U + prefixed * 0x20U +
      followed * 0x10U + extra_prefixed * 0x20U;
  return {scan_index, static_cast<std::int32_t>(0xF0U - (height >> 1U))};
}

std::int32_t draw_prefixed_logo_line(
    std::uint8_t* record, std::int32_t y,
    std::uint32_t& prefixed) noexcept {
  auto& hooks = startup_logo_dependencies();
  if (prefixed != 0U && record[1] != 0x20U) y = add_signed(y, 0x20);
  remove_prefix(record);
  const auto length = hooks.string_length(
      reinterpret_cast<const char*>(record));
  const std::int32_t shadow[4] = {
      0xCF, add_signed(y, -1),
      static_cast<std::int32_t>(length * 0x10U + 0xCFU),
      add_signed(y, 0x1F)};
  hooks.configure_secondary(4U, 0x15U, 0U);
  hooks.draw_oriented_text(
      shadow, 0x10, 0x20, reinterpret_cast<const char*>(record), 0U, 1U, 0U);
  const std::int32_t rectangle[4] = {
      0xD0, y, static_cast<std::int32_t>(length * 0x10U + 0xD0U),
      add_signed(y, 0x20)};
  hooks.configure_secondary(4U, 0x12U, 0U);
  hooks.draw_oriented_text(
      rectangle, 0x10, 0x20, reinterpret_cast<const char*>(record), 0U, 1U, 0U);
  ++prefixed;
  return add_signed(y, 0x20);
}

std::int32_t draw_ordinary_logo_line(
    std::uint8_t* record, std::int32_t y,
    std::uint32_t prefixed) noexcept {
  auto& hooks = startup_logo_dependencies();
  if (prefixed != 0U) y = add_signed(y, 0x10);
  const auto length = hooks.string_length(
      reinterpret_cast<const char*>(record));
  const auto width = length * 0x20U;
  const std::int32_t shadow[4] = {
      0xF0, add_signed(y, 1), static_cast<std::int32_t>(width + 0xF0U),
      add_signed(y, 0x41)};
  hooks.configure_secondary(4U, 0x18U, 0U);
  hooks.draw_oriented_text(
      shadow, 0x20, 0x40, reinterpret_cast<const char*>(record), 0U, 1U, 0U);
  const std::int32_t outline[4] = {
      0xEF, y, static_cast<std::int32_t>(width + 0xEFU),
      add_signed(y, 0x40)};
  hooks.configure_secondary(4U, 0x15U, 0U);
  hooks.draw_oriented_text(
      outline, 0x20, 0x40, reinterpret_cast<const char*>(record), 0U, 1U, 0U);
  const std::int32_t rectangle[4] = {
      0xF0, y, static_cast<std::int32_t>(width + 0xF0U),
      add_signed(y, 0x40)};
  hooks.configure_secondary(4U, 0x12U, 0U);
  hooks.draw_oriented_text(
      rectangle, 0x20, 0x40, reinterpret_cast<const char*>(record), 0U, 1U, 0U);
  return add_signed(y, 0x40);
}

void scroll_logo_portrait(std::uint8_t* portrait) noexcept {
  auto& hooks = startup_logo_dependencies();
  for (std::int32_t y = -0x48; y <= 0x10; y += 8) {
    hooks.retain_frame();
    const auto background = hooks.container(
        reinterpret_cast<void*>(kImageContainer), nullptr,
        0x4100U, 0U, 4U);
    hooks.draw_bitmap(
        0, 0x50, 0xD0U, 0x50,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(background)));
    hooks.draw_bitmap(y, 0x50, 0x40U, 0x50, portrait);
    hooks.release_frame();
    hooks.set_deadline(
        reinterpret_cast<void*>(0x004B1B18U), nullptr, 1U);
    hooks.wait_for_deadline();
  }
}

void blend_logo_portrait(
    std::uint8_t* portrait, std::uint8_t* backup) noexcept {
  auto& hooks = startup_logo_dependencies();
  hooks.retain_frame();
  const auto full_background = hooks.container(
      reinterpret_cast<void*>(kImageContainer), nullptr, 0U, 0U, 4U);
  hooks.draw_bitmap(
      0, 0, 0xD0U, 0x1B8,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(full_background)));
  hooks.capture_bitmap(0x10, 0x50, 0x40U, 0x50, backup);
  hooks.draw_bitmap(0x10, 0x50, 0x40U, 0x50, portrait);
  hooks.release_frame();

  for (std::uint32_t frame = 0U; frame < 0x10U; ++frame) {
    hooks.retain_frame();
    const auto source = hooks.container(
        reinterpret_cast<void*>(kImageContainer), nullptr,
        0x16580U, 0U, 4U);
    hooks.copy_pixels(
        portrait,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(source)),
        0x1400U);
    const auto blend_output = hooks.container(
        reinterpret_cast<void*>(kImageContainer), nullptr,
        0x16580U, 0U, 4U);
    auto* const blend_pixels = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(blend_output));
    hooks.blend_pixels(
        0x40, 0x50, portrait, backup, blend_pixels,
        static_cast<std::uint8_t>(frame), 0, nullptr, 0U);
    hooks.draw_bitmap(0x10, 0x50, 0x40U, 0x50, backup);
    const auto draw_source = hooks.container(
        reinterpret_cast<void*>(kImageContainer), nullptr,
        0x16580U, 0U, 4U);
    hooks.draw_bitmap(
        0x10, 0x50, 0x40U, 0x50,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(draw_source)));
    hooks.release_frame();
    hooks.set_deadline(
        reinterpret_cast<void*>(0x004B1B18U), nullptr, 1U);
    hooks.wait_for_deadline();
  }
  hooks.draw_bitmap(0x10, 0x50, 0x40U, 0x50, backup);
}

void draw_logo_portrait_text(
    std::uint8_t* record, bool special, std::uint32_t page) noexcept {
  auto& hooks = startup_logo_dependencies();
  set_text_layout(4U, 0U, 0x12U, 0x2AU, 0U);
  const char* title = special
      ? kSpecialPortraitTitle : reinterpret_cast<const char*>(
            hooks.copy_nondigits(record));
  const auto title_length = hooks.string_length(title);
  const auto title_x = ((8U - title_length) >> 1U) + 2U;
  hooks.move_text(title_x, 0xB0U);
  if (!special) {
    title = reinterpret_cast<const char*>(hooks.copy_nondigits(record));
  }
  draw_formatted_string(
      reinterpret_cast<const std::uint8_t*>(kStringFormat), title);
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 0x14U);
  hooks.wait_for_deadline();
  hooks.retain_frame();

  std::int32_t y = 0xD8;
  hooks.move_text(2U, static_cast<std::uint32_t>(y));
  hooks.set_text_shadow(1U);
  hooks.set_text_shadow_color(0x3AU);
  draw_formatted_zero(kBattleResult.data());
  y = add_signed(y, 0x20);
  hooks.move_text(2U, static_cast<std::uint32_t>(y));
  hooks.set_text_shadow(0U);
  if (special) {
    draw_formatted_zero(kBattleTotalsPlaceholder.data());
  } else {
    draw_formatted_pair(
        kBattleTotalsFormat.data(), record[0x27], record[0x29]);
  }

  y = add_signed(y, 0x28);
  hooks.move_text(2U, static_cast<std::uint32_t>(y));
  hooks.set_text_shadow(1U);
  draw_formatted_zero(kFinalLevelTitle.data());
  y = add_signed(y, 0x20);
  hooks.move_text(2U, static_cast<std::uint32_t>(y));
  hooks.set_text_shadow(0U);
  if (special) {
    draw_formatted_zero(reinterpret_cast<const std::uint8_t*>(
        kFinalLevelPlaceholder));
  } else {
    draw_formatted_u32(reinterpret_cast<const std::uint8_t*>(
        kFinalLevelFormat), record[0x2C]);
  }

  y = add_signed(y, 0x28);
  hooks.move_text(2U, static_cast<std::uint32_t>(y));
  hooks.set_text_shadow(1U);
  draw_formatted_zero(kFinalClassTitle.data());
  y = add_signed(y, 0x20);
  hooks.move_text(2U, static_cast<std::uint32_t>(y));
  hooks.set_text_shadow(0U);
  draw_formatted_string(
      reinterpret_cast<const std::uint8_t*>(kStringFormat),
      special ? kSpecialPortraitTitle : hooks.class_name(record[0x2B]));
  hooks.release_frame();
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr,
      page == 0x19U ? 0x78U : 100U);
  hooks.wait_for_deadline();
}

}  // namespace

StartupLogoDependencies& startup_logo_dependencies() noexcept {
  return dependencies;
}

void reset_startup_logo_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  startup_logo_text_record_index() = 0U;
  if (!native_image_is_mapped()) cd_audio_holder_storage.fill(0U);
}

std::uint32_t& startup_logo_text_record_index() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeTextRecordIndex);
  }
  return text_record_index;
}

void __cdecl render_startup_logo_text() noexcept {
  auto& hooks = startup_logo_dependencies();
  auto& record_index = startup_logo_text_record_index();
  const auto scan = scan_logo_text_records();
  std::array<std::uint8_t, kTextRecordBytes + 1U> record{};
  std::int32_t y = scan.first_y;
  std::uint32_t prefixed = 0U;

  hooks.retain_frame();
  const auto bitmap = hooks.container(
      reinterpret_cast<void*>(kBitmapContainer), nullptr, 0U, 0U, 4U);
  hooks.draw_bitmap(
      0, 0x28, 0x280U, 400,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(bitmap)));

  while (record_index < scan.end_index) {
    hooks.load_record(record.data(), record_index + 800U);
    if (record[0] == 0x3BU) {
      ++record_index;
      break;
    }
    if (record[0] == 0x2FU && record[1] == 0x2FU) {
      ++record_index;
      continue;
    }
    if (record[0] == 0x25U) {
      y = draw_prefixed_logo_line(record.data(), y, prefixed);
    } else {
      y = draw_ordinary_logo_line(record.data(), y, prefixed);
    }
    ++record_index;
  }
  hooks.release_frame();
}

void __cdecl render_startup_logo_page(std::uint32_t page) noexcept {
  if (page >= 0x1AU) return;
  auto& hooks = startup_logo_dependencies();
  const auto page_order = action_record_order_dependencies().order[page];
  auto* const record = action_record(page_order);
  auto* const portrait = storage_pointer(kAvatarPixels);
  auto* const backup = storage_pointer(kAvatarBackup);
  if (record == nullptr || portrait == nullptr || backup == nullptr) return;

  const auto capture = hooks.container(
      reinterpret_cast<void*>(kImageContainer), nullptr, 0U, 0U, 4U);
  hooks.capture_bitmap(
      0, 0, 0xD0U, 0x1B8,
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(capture)));
  (void)hooks.decode_resource(
      reinterpret_cast<void*>(kAvatarResource), nullptr,
      hooks.record_width(record, nullptr), portrait);

  bool special = false;
  if (!hooks.action_record_configuration_is_clear(page_order)) {
    if (page_order == 3U) {
      hooks.fill_pixels(portrait, 0x1400U, 0x1FU);
      special = true;
    } else {
      hooks.gray_pixels(portrait, 0x40, 0x50);
    }
  }

  scroll_logo_portrait(portrait);
  draw_logo_portrait_text(record, special, page);
  blend_logo_portrait(portrait, backup);
}

void __cdecl render_startup_logo_frame(std::uint8_t page) noexcept {
  auto& hooks = startup_logo_dependencies();
  NativeResource resource{};
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 10U);
  hooks.wait_for_deadline();
  if (page < 3U) {
    (void)hooks.open_resource(resource.data(), nullptr, kLogoResource);
    const auto decoded = hooks.container(
        reinterpret_cast<void*>(kImageContainer), nullptr,
        0x6900U, 0U, 4U);
    (void)hooks.decode_resource(
        resource.data(), nullptr, static_cast<std::int32_t>(page + 1U),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(decoded)));
    (void)hooks.close_owned_handle(
        reinterpret_cast<std::uint32_t*>(resource.data()));
  }

  hooks.release_and_fade_palette();
  hooks.retain_frame();
  hooks.refresh_surface();
  const auto title_length = hooks.string_length(
      reinterpret_cast<const char*>(kProductionTitle.data()));
  const std::int32_t title_shadow[4] = {
      0x3F, 0x9F, static_cast<std::int32_t>(title_length * 0x10U + 0x3FU),
      0xBF};
  const std::int32_t title_rectangle[4] = {
      0x40, 0xA0, static_cast<std::int32_t>(title_length * 0x10U + 0x40U),
      0xC0};
  hooks.configure_secondary(4U, 0x15U, 0U);
  hooks.draw_oriented_text(
      title_shadow, 0x10, 0x20,
      reinterpret_cast<const char*>(kProductionTitle.data()), 0U, 1U, 0U);
  hooks.configure_secondary(4U, 0x12U, 0U);
  hooks.draw_oriented_text(
      title_rectangle, 0x10, 0x20,
      reinterpret_cast<const char*>(kProductionTitle.data()), 0U, 1U, 0U);

  const auto author_length = hooks.string_length(kAuthorName.data());
  const std::int32_t author_shadow[4] = {
      0x80, 0xD1, static_cast<std::int32_t>(author_length * 0x20U + 0x80U),
      0x111};
  const std::int32_t author[4] = {
      0x80, 0xD0, static_cast<std::int32_t>(author_length * 0x20U + 0x80U),
      0x110};
  hooks.configure_secondary(4U, 0x18U, 0U);
  hooks.draw_oriented_text(
      author_shadow, 0x20, 0x40, kAuthorName.data(), 0U, 1U, 0U);
  const std::int32_t author_outline[4] = {
      0x7F, 0xD0, static_cast<std::int32_t>(author_length * 0x20U + 0x7FU),
      0x110};
  hooks.configure_secondary(4U, 0x15U, 0U);
  hooks.draw_oriented_text(
      author_outline, 0x20, 0x40, kAuthorName.data(), 0U, 1U, 0U);
  hooks.configure_secondary(4U, 0x12U, 0U);
  hooks.draw_oriented_text(
      author, 0x20, 0x40, kAuthorName.data(), 0U, 1U, 0U);
  if (page < 3U) {
    const auto icon = hooks.container(
        reinterpret_cast<void*>(kImageContainer), nullptr,
        0x6900U, 0U, 4U);
    hooks.draw_bitmap(
        0x120, 0x154, 0x40U, 0x40,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(icon)));
  }
  hooks.release_frame();
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 10U);
  hooks.wait_for_deadline();
  hooks.restore_palette();
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 0xA0U);
  hooks.wait_for_deadline();
  hooks.release_and_fade_palette();
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 10U);
  hooks.wait_for_deadline();
  (void)hooks.close_owned_handle(
      reinterpret_cast<std::uint32_t*>(resource.data()));
}

void __cdecl initialize_startup_logo_layout(std::uint8_t page) noexcept {
  auto& hooks = startup_logo_dependencies();
  NativeResource resource{};
  NativeAudioHolder audio_holder{};

  hooks.construct_resource_holder(resource.data());
  hooks.initialize_audio_holder(audio_holder.data());

  hooks.stop_sound(fixed_global_sound_state());
  (void)hooks.stop_cd_audio(reinterpret_cast<void*>(kCdAudioHolder));
  hooks.select_cd_track(reinterpret_cast<void*>(kCdAudioHolder), 0x10U);
  hooks.sort_action_records();
  hooks.load_palette(0U, 2U);
  hooks.refresh_surface();
  hooks.animate_palette();

  (void)hooks.open_resource(resource.data(), nullptr, kLogoResource);
  const auto title_bitmap = hooks.container(
      reinterpret_cast<void*>(kBitmapContainer), nullptr, 0U, 0U, 4U);
  (void)hooks.decode_resource(
      resource.data(), nullptr, 4,
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(title_bitmap)));
  (void)hooks.close_owned_handle(
      reinterpret_cast<std::uint32_t*>(resource.data()));

  hooks.select_surface(0U);
  hooks.configure_primary(4U, 0x1FU, 0U);
  hooks.render_title();
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 0x78U);
  hooks.wait_for_deadline();

  for (std::uint32_t index = 0U; index < 0x18U; ++index) {
    hooks.set_deadline(
        reinterpret_cast<void*>(0x004B1B18U), nullptr, 10U);
    hooks.wait_for_deadline();
    hooks.render_logo_text();
    hooks.render_logo_page(index);
    if (index == 0x16U) {
      hooks.set_deadline(
          reinterpret_cast<void*>(0x004B1B18U), nullptr, 10U);
      hooks.wait_for_deadline();
      hooks.render_credits();
    }
  }

  hooks.render_logo_frame(page);

  hooks.load_palette(1U, 2U);
  (void)hooks.open_resource(resource.data(), nullptr, kLogoResource);
  const auto final_bitmap = hooks.container(
      reinterpret_cast<void*>(kBitmapContainer), nullptr, 0U, 0U, 4U);
  (void)hooks.decode_resource(
      resource.data(), nullptr, 6,
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(final_bitmap)));
  (void)hooks.close_owned_handle(
      reinterpret_cast<std::uint32_t*>(resource.data()));

  hooks.retain_frame();
  hooks.select_surface(0U);
  hooks.refresh_surface();
  const auto draw_bitmap = hooks.container(
      reinterpret_cast<void*>(kBitmapContainer), nullptr, 0U, 0U, 4U);
  hooks.draw_bitmap(
      0, 0x28, 0x280U, 400,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(draw_bitmap)));
  hooks.release_frame();
  hooks.restore_palette();
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 100U);
  hooks.wait_for_deadline();
  hooks.run_cursor_hold(200U);
  (void)hooks.stop_cd_audio(reinterpret_cast<void*>(kCdAudioHolder));
  hooks.destroy_audio_holder(audio_holder.data());
  hooks.destroy_resource_holder(resource.data());
}

}  // namespace caocao::native
