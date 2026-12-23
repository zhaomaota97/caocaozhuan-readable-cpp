#include <caocao/native/action_record_order.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/startup_logo.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace {

enum class Event : int {
  stop_sound = 1,
  stop_cd,
  track_16,
  sort,
  palette_0_2,
  refresh,
  animate,
  open_title,
  open_logo,
  decode_4,
  close,
  surface_0,
  primary,
  title,
  wait_120,
  wait_10,
  capture,
  credits,
  open_final,
  decode_6,
  wait_160,
  restore,
  release_fade,
  wait_100,
  cursor_200,
  palette_1_2,
  load_record,
};

std::array<Event, 0x10000> events{};
std::size_t event_count = 0U;
std::array<std::uint8_t, 0x20000> pixels{};

void add(Event event) {
  if (event_count < events.size()) events[event_count++] = event;
}

std::size_t count(Event event) {
  std::size_t total = 0U;
  for (std::size_t index = 0U; index < event_count; ++index) {
    if (events[index] == event) ++total;
  }
  return total;
}

std::size_t position(Event event) {
  for (std::size_t index = 0U; index < event_count; ++index) {
    if (events[index] == event) return index;
  }
  return event_count;
}

void __cdecl load_record(void* destination, std::uint32_t) noexcept {
  add(Event::load_record);
  auto* bytes = static_cast<std::uint8_t*>(destination);
  bytes[0] = 0x3B;
  bytes[1] = 0;
}

std::uint32_t __fastcall container(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      pixels.data() + offset));
}

bool __fastcall open_resource(
    void*, void*, const char*) noexcept {
  const auto opened =
      count(Event::open_title) + count(Event::open_logo) +
      count(Event::open_final);
  add(opened == 0U ? Event::open_title :
      opened == 1U ? Event::open_logo : Event::open_final);
  return true;
}

std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void*) noexcept {
  if (index == 4) add(Event::decode_4);
  if (index == 6) add(Event::decode_6);
  return 0U;
}

std::uint32_t __fastcall close_handle(std::uint32_t*) noexcept {
  add(Event::close);
  return 1U;
}

void __cdecl select_surface(std::uint32_t index) noexcept {
  if (index == 0U) add(Event::surface_0);
}

void __cdecl refresh_surface() noexcept { add(Event::refresh); }
void __cdecl animate_palette() noexcept { add(Event::animate); }
void __cdecl restore_palette() noexcept { add(Event::restore); }
void __cdecl release_and_fade_palette() noexcept { add(Event::release_fade); }

void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  if (state == 4U && color == 0x1FU && tail_color == 0U) {
    add(Event::primary);
  }
}

void __cdecl draw_bitmap(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept {}

void __cdecl capture_bitmap(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    std::uint8_t*) noexcept {
  add(Event::capture);
}

std::uint32_t __cdecl string_length(const char* text) noexcept {
  return text == nullptr ? 0U : static_cast<std::uint32_t>(std::strlen(text));
}

void __cdecl draw_text(
    const std::int32_t*, std::int32_t, std::int32_t, const char*,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}

void __cdecl draw_formatted(
    const char*, const std::uint32_t*, std::uint32_t) noexcept {}

void __cdecl fill_pixels(
    std::uint8_t*, std::uint32_t, std::uint32_t) noexcept {}
void __cdecl gray_pixels(std::uint8_t*, std::int32_t, std::int32_t) noexcept {}

void* __cdecl copy_pixels(
    const void*, void* destination, std::uint32_t) noexcept {
  return destination;
}

void __cdecl blend_pixels(
    std::int32_t, std::int32_t, const std::uint8_t*,
    const std::uint8_t*, std::uint8_t*, std::uint8_t, std::int32_t,
    const std::uint8_t*, std::uint8_t) noexcept {}

const char* __cdecl class_name(std::uint8_t) noexcept { return nullptr; }

void __cdecl retain_frame() noexcept {}
void __cdecl release_frame() noexcept {}

void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  if (amount == 0x78U) add(Event::wait_120);
  if (amount == 10U) add(Event::wait_10);
  if (amount == 0xA0U) add(Event::wait_160);
  if (amount == 100U) add(Event::wait_100);
}

void __cdecl wait_for_deadline() noexcept {}
void __cdecl sort_records() noexcept { add(Event::sort); }

void __cdecl load_palette(
    std::uint32_t index, std::uint32_t mode) noexcept {
  if (index == 0U && mode == 2U) add(Event::palette_0_2);
  if (index == 1U && mode == 2U) add(Event::palette_1_2);
}

void __cdecl render_title() noexcept { add(Event::title); }
void __cdecl render_credits() noexcept { add(Event::credits); }

std::uint8_t __cdecl action_record_flags() noexcept { return 0U; }
std::uint8_t __cdecl action_record_mode() noexcept { return 0U; }

std::uint32_t __fastcall stop_cd(void*) noexcept {
  add(Event::stop_cd);
  return 0U;
}

void __fastcall select_track(
    void*, void*, std::uint32_t track, std::uint32_t) noexcept {
  if (track == 0x10U) add(Event::track_16);
}

void __fastcall stop_sound(void*) noexcept { add(Event::stop_sound); }

void __cdecl cursor_hold(std::uint32_t amount) noexcept {
  if (amount == 200U) add(Event::cursor_200);
}

}  // namespace

int main() {
  using namespace caocao::native;
  reset_startup_logo_dependencies();
  reset_action_record_order_dependencies();
  reset_dialog_support_dependencies();
  object_table_storage().fill(0U);
  dialog_support_dependencies().action_record_byte_11 = &action_record_flags;
  dialog_support_dependencies().action_record_byte_06 = &action_record_mode;
  auto& dependencies = startup_logo_dependencies();
  dependencies.load_record = &load_record;
  dependencies.container = &container;
  dependencies.open_resource = &open_resource;
  dependencies.decode_resource = &decode_resource;
  dependencies.close_owned_handle = &close_handle;
  dependencies.release_owned_handle = &close_handle;
  dependencies.select_surface = &select_surface;
  dependencies.refresh_surface = &refresh_surface;
  dependencies.configure_primary = &configure_surface;
  dependencies.configure_secondary = &configure_surface;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.capture_bitmap = &capture_bitmap;
  dependencies.string_length = &string_length;
  dependencies.draw_oriented_text = &draw_text;
  dependencies.draw_formatted = &draw_formatted;
  dependencies.fill_pixels = &fill_pixels;
  dependencies.gray_pixels = &gray_pixels;
  dependencies.copy_pixels = &copy_pixels;
  dependencies.blend_pixels = &blend_pixels;
  dependencies.class_name = &class_name;
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait_for_deadline = &wait_for_deadline;
  dependencies.animate_palette = &animate_palette;
  dependencies.restore_palette = &restore_palette;
  dependencies.release_and_fade_palette = &release_and_fade_palette;
  dependencies.sort_action_records = &sort_records;
  dependencies.load_palette = &load_palette;
  dependencies.render_title = &render_title;
  dependencies.render_credits = &render_credits;
  dependencies.stop_cd_audio = &stop_cd;
  dependencies.select_cd_track = &select_track;
  dependencies.stop_sound = &stop_sound;
  dependencies.run_cursor_hold = &cursor_hold;

  __try {
    initialize_startup_logo_layout(0U);
  } __except (1) {
    return static_cast<int>(
        200U + (event_count == 0U ? 0U :
                static_cast<unsigned>(events[event_count - 1U])));
  }

  if (count(Event::title) != 1U) return 20;
  if (count(Event::credits) != 1U) return 21;
  if (count(Event::capture) != 0x30U) {
    return static_cast<int>(
        100U + count(Event::capture) * 100U +
        count(Event::load_record));
  }
  if (count(Event::palette_0_2) != 1U) return 23;
  if (count(Event::palette_1_2) != 1U) return 24;
  if (count(Event::decode_4) != 1U) return 25;
  if (count(Event::decode_6) != 1U) return 26;
  if (count(Event::wait_100) != 25U) return 27;
  if (count(Event::cursor_200) != 1U) return 28;
  if (count(Event::stop_sound) != 1U) return 29;
  if (count(Event::stop_cd) != 2U) return 30;
  if (count(Event::track_16) != 1U) return 31;
  if (count(Event::primary) != 1U) return 32;
  if (count(Event::open_title) != 1U) return 33;
  if (count(Event::open_logo) != 1U) return 35;
  if (count(Event::open_final) != 1U) return 34;

  if (!(position(Event::palette_0_2) < position(Event::refresh)) ||
      !(position(Event::refresh) < position(Event::animate)) ||
      !(position(Event::animate) < position(Event::title)) ||
      !(position(Event::title) < position(Event::credits)) ||
      !(position(Event::credits) < position(Event::palette_1_2)) ||
      !(position(Event::palette_1_2) < position(Event::cursor_200)) ||
      !(position(Event::cursor_200) < event_count)) {
    return 11;
  }

  reset_startup_logo_dependencies();
  reset_action_record_order_dependencies();
  reset_dialog_support_dependencies();
  return 0;
}
