#pragma once

#include <caocao/native/action_unit_frame_animation.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_frame_animation_test_support {

struct Vector {
  std::string name;
  std::uint8_t actor, selected;
  std::uint16_t actor_packed, selected_packed;
  std::uint32_t camera_x, camera_y;
  std::uint8_t actor_default_set, actor_class_two_or_four;
  std::uint32_t action_value, slot84, slot254, flag604;
  std::uint32_t offset_x, offset_y, unit_class, score, actor_class;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 18> fields{};
    std::size_t start = 0;
    for (auto& field : fields) {
      const auto end = line.find('\t', start);
      field = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0], static_cast<std::uint8_t>(parse32(fields[1])),
        static_cast<std::uint8_t>(parse32(fields[2])),
        static_cast<std::uint16_t>(parse32(fields[3])),
        static_cast<std::uint16_t>(parse32(fields[4])),
        parse32(fields[5]), parse32(fields[6]),
        static_cast<std::uint8_t>(parse32(fields[7])),
        static_cast<std::uint8_t>(parse32(fields[8])),
        parse32(fields[9]), parse32(fields[10]), parse32(fields[11]),
        parse32(fields[12]), parse32(fields[13]), parse32(fields[14]),
        parse32(fields[15]), parse32(fields[16]), parse32(fields[17]),
    });
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex8(std::uint32_t value) {
  return hex32(value).substr(6);
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint16_t actor_packed = 0, selected_packed = 0;
  std::array<std::uint8_t, 0x620> receiver{};
  const std::uint8_t* scratch = nullptr;
};

inline Context& context() { static Context value; return value; }
inline void event(const std::string& text) { context().events += text + ';'; }
inline std::string image_id(const void* pointer) {
  return hex32(pointer_value(pointer) - 0x61000000U);
}
inline std::string pixel_id(const std::uint8_t* pixels) {
  return pixels == context().scratch ? "stack" : image_id(pixels);
}

inline std::uint32_t __fastcall actor_default_set(const void*, void*) noexcept {
  event("actor-default:" + hex8(context().vector->actor_default_set));
  return context().vector->actor_default_set;
}

inline std::uint32_t __fastcall actor_class_two_or_four(
    const void*, void*) noexcept {
  event("actor-class24:" + hex8(context().vector->actor_class_two_or_four));
  return context().vector->actor_class_two_or_four;
}

inline std::uintptr_t __fastcall coordinates(
    const void* object, void*) noexcept {
  if (pointer_value(object) == 0x004A1000U) {
    event("coordinates:actor");
    return reinterpret_cast<std::uintptr_t>(&context().actor_packed);
  }
  event("coordinates:selected");
  return reinterpret_cast<std::uintptr_t>(&context().selected_packed);
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  event("camera-x:" + hex32(context().vector->camera_x));
  return context().vector->camera_x;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  event("camera-y:" + hex32(context().vector->camera_y));
  return context().vector->camera_y;
}

inline std::uint32_t __fastcall action_value(const void*, void*) noexcept {
  event("action-value:" + hex32(context().vector->action_value));
  return context().vector->action_value;
}

inline std::uint32_t __cdecl saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto result = second < first ? first - second : 0U;
  event("subtract:" + hex32(first) + ":" + hex32(second) + ":" +
        hex32(result));
  return result;
}

inline std::uint32_t __fastcall unit_class(const void*, void*) noexcept {
  event("class:" + hex32(context().vector->unit_class));
  return context().vector->unit_class;
}

inline std::uint32_t __fastcall action_score(const void*, void*) noexcept {
  event("score:" + hex32(context().vector->score));
  return context().vector->score;
}

inline std::uint32_t __cdecl actor_class(std::uint32_t unit) noexcept {
  event("actor-class-code:" + hex8(unit) + ":" +
        hex32(context().vector->actor_class));
  return context().vector->actor_class;
}

inline void __fastcall set_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  const auto unit = static_cast<std::uint32_t>(
      (pointer_value(object) - 0x004B2C50U) / 0x24U);
  event("set-bits:" + hex8(unit) + ":" + hex32(bits));
}

inline void __fastcall increment_frame(void*, void*) noexcept {
  event("increment-frame");
}

inline void __fastcall deadline(void*, void*, std::uint32_t amount) noexcept {
  event("deadline:" + hex32(amount));
}

inline void __cdecl wait() noexcept { event("wait"); }
inline void __cdecl retain() noexcept { event("retain"); }
inline void __cdecl release() noexcept { event("release"); }

inline std::uint32_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  const auto name = pointer_value(container) == 0x004AE4C8U
      ? "image" : "sprite";
  event("lookup:" + std::string(name) + ":" + hex32(offset) + ":" +
        hex32(first) + ":" + hex32(count));
  return 0x61000000U + offset;
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  event("capture:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" + image_id(pixels));
}

inline void __cdecl draw_map_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t state) noexcept {
  event("map-bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        image_id(pixels) + ":" + hex32(state));
}

inline void __cdecl tile(std::int32_t x, std::int32_t y) noexcept {
  event("tile:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)));
}

inline void __cdecl map_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit) noexcept {
  event("map-unit:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex8(unit));
}

inline void __cdecl render(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit,
    const std::uint8_t* pixels) noexcept {
  event("render:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex8(unit) + ":" + pixel_id(pixels));
}

inline void __fastcall sound(
    void*, void*, std::int32_t id, std::int32_t restart) noexcept {
  event("sound:" + hex32(static_cast<std::uint32_t>(id)) + ":" +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline void __cdecl copy(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  context().scratch = static_cast<const std::uint8_t*>(destination);
  event("copy:" + image_id(source) + ":" + hex32(bytes));
}

inline void __cdecl tint(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t amount) noexcept {
  event("tint:" + pixel_id(pixels) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex8(amount));
}

inline void __cdecl adjust(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t blue, std::uint8_t green, std::uint8_t red) noexcept {
  event("adjust:" + pixel_id(pixels) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex8(blue) + ":" + hex8(green) + ":" +
        hex8(red));
}

inline void __cdecl select(std::uint8_t unit, std::uint8_t mode) noexcept {
  event("select:" + hex8(unit) + ":" + hex8(mode));
}

inline void __cdecl label(
    std::uint32_t unit, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow) noexcept {
  event("label:" + hex8(unit) + ":" + hex32(value) + ":" + hex8(color) +
        ":" + hex8(shadow));
}

inline void __fastcall preview(void*, void*, std::uint32_t frame) noexcept {
  event("preview:" + hex32(frame));
}

inline void store_u32(
    std::uint8_t* object, std::size_t offset, std::uint32_t value) {
  object[offset] = static_cast<std::uint8_t>(value);
  object[offset + 1] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.actor_packed = vector.actor_packed;
  current.selected_packed = vector.selected_packed;
  current.scratch = nullptr;
  current.receiver.fill(0xA5);
  current.receiver[0] = vector.actor;
  current.receiver[1] = vector.selected;
  store_u32(current.receiver.data(), 0x0C, 0x004A1000U);
  store_u32(current.receiver.data(), 0x84, vector.slot84);
  store_u32(current.receiver.data(), 0x254, vector.slot254);
  store_u32(current.receiver.data(), 0x604, vector.flag604);
  store_u32(current.receiver.data(), 0x60C, vector.offset_x);
  store_u32(current.receiver.data(), 0x610, vector.offset_y);
  auto& dependencies =
      caocao::native::action_unit_frame_animation_dependencies();
  dependencies.actor_default_set = actor_default_set;
  dependencies.actor_class_two_or_four = actor_class_two_or_four;
  dependencies.coordinates_render_campaign_transition_second_page = coordinates;
  dependencies.camera_x_animate_action_unit_frames = camera_x;
  dependencies.camera_y_animate_action_unit_frames = camera_y;
  dependencies.action_value_animate_action_unit_frames = action_value;
  dependencies.saturating_subtract_calculate_action_growth_4089cb_with_dependencies = saturating_subtract;
  dependencies.unit_class_action_panel_initialize_dependencies = unit_class;
  dependencies.action_score_action_unit_frame_animation_dependencies = action_score;
  dependencies.unit_class_code = actor_class;
  dependencies.set_bits_action_restore_unit_dependencies = set_bits;
  dependencies.increment_record_frame = increment_frame;
  dependencies.set_deadline = deadline;
  dependencies.wait_animate_action_unit_frames = wait;
  dependencies.retain_frame = retain;
  dependencies.release_frame = release;
  dependencies.lookup_container_render_map_region = lookup;
  dependencies.capture_surface_animate_action_unit_frames = capture;
  dependencies.draw_map_bitmap = draw_map_bitmap;
  dependencies.draw_tile = tile;
  dependencies.draw_map_unit = map_unit;
  dependencies.render_image = render;
  dependencies.play_sound = sound;
  dependencies.copy_preview_action_special_image = copy;
  dependencies.tint_animate_action_unit_frames = tint;
  dependencies.adjust_action_unit_frame_animation_dependencies = adjust;
  dependencies.select_unit_render_action_panel = select;
  dependencies.draw_label = label;
  dependencies.update_preview = preview;
  caocao::native::animate_action_unit_frames(
      current.receiver.data(), nullptr);
  caocao::native::reset_action_unit_frame_animation_dependencies();
  std::string result{'n', 'a', 'm', 'e', '='};
  result += vector.name;
  result += ' ';
  result.append({'e', 'v', 'e', 'n', 't', 's', '='});
  result += current.events;
  return result;
}

}  // namespace action_unit_frame_animation_test_support
