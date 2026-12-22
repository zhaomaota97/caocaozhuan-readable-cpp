#pragma once

#include <caocao/native/dialog_icon_render.hpp>
#include <caocao/native/dialog_surface_blits.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_icon_render_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t receiver_y;
  std::uint32_t bitmap_x;
  std::uint8_t unit;
  std::uint32_t side;
  std::uint32_t action;
  std::uint8_t direction;
  std::uint8_t action_class;
};

inline std::uint32_t parse_hex_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 9> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    Vector vector{};
    vector.name = values[0];
    vector.function = values[1];
    vector.receiver_y = parse_hex_u32(values[2]);
    vector.bitmap_x = parse_hex_u32(values[3]);
    vector.unit = static_cast<std::uint8_t>(parse_hex_u32(values[4]));
    vector.side = parse_hex_u32(values[5]);
    vector.action = parse_hex_u32(values[6]);
    vector.direction = static_cast<std::uint8_t>(parse_hex_u32(values[7]));
    vector.action_class =
        static_cast<std::uint8_t>(parse_hex_u32(values[8]));
    result.push_back(vector);
  }
  return result;
}

namespace detail {

inline const void* icon_address = nullptr;
inline const void* source_address = nullptr;
inline const void* linked_record_address = nullptr;
inline std::uint32_t current_action_class = 0;
inline std::ostringstream trace;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline const std::uint8_t* virtual_pointer(std::uint32_t address) {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

inline std::string container_name(void* container) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(container));
  if (address == 0x004AE4C8U) return "image";
  if (address == 0x004AAB80U) return "unit";
  return "bad";
}

inline bool in_source_region(const void* pointer) {
  const auto relative = reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(source_address);
  return relative < 0x100000U;
}

inline bool in_image_region(const void* pointer) {
  const auto relative = reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(icon_address);
  return relative < 0x60000U;
}

inline std::uintptr_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  trace << "lookup:" << container_name(container) << ":offset="
        << hex32(offset) << ":first=" << hex32(first) << ":count="
        << hex32(count) << ';';
  if (container_name(container) == "image") {
    return reinterpret_cast<std::uintptr_t>(icon_address);
  }
  return reinterpret_cast<std::uintptr_t>(source_address);
}

inline void* __cdecl clear(
    void* destination, std::int32_t value, std::uint32_t bytes) noexcept {
  trace << "clear:destination="
        << (destination == icon_address ? "image" : "bad")
        << ":value=" << hex32(static_cast<std::uint32_t>(value))
        << ":bytes=" << hex32(bytes) << ';';
  return destination;
}

inline void __cdecl magnify(
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  trace << "magnify:source="
        << (in_source_region(source) ? "unit"
                                     : in_image_region(source) ? "image"
                                                               : "bad")
        << ":output=" << (in_image_region(output) ? "image" : "bad")
        << ":width=" << hex32(width) << ":height=" << hex32(height) << ';';
}

inline void __fastcall sound(
    void* state, void*, std::int32_t value, std::int32_t restart) noexcept {
  trace << "sound:state="
        << (reinterpret_cast<std::uintptr_t>(state) == 0x004B69B0U
                ? "global" : "bad")
        << ":value=" << hex32(static_cast<std::uint32_t>(value))
        << ":restart=" << hex32(static_cast<std::uint32_t>(restart)) << ';';
}

inline void __cdecl retain_frame() noexcept { trace << "retain;"; }
inline void __cdecl release_frame() noexcept { trace << "release;"; }

inline void __fastcall refresh_action(
    void* record, void*, std::uint32_t state) noexcept {
  trace << "refresh:record="
        << (record == linked_record_address ? "linked" : "bad")
        << ":state=" << hex32(state) << ';';
}

inline void __fastcall set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  trace << "deadline:timing="
        << (reinterpret_cast<std::uintptr_t>(timing) == 0x004B1B18U
                ? "global" : "bad")
        << ":amount=" << hex32(amount) << ';';
}

inline void __cdecl wait_for_deadline() noexcept { trace << "wait;"; }

inline std::uint32_t __fastcall action_class(
    const void* record, void*) noexcept {
  trace << "action-class:record="
        << (record == linked_record_address ? "linked" : "bad") << ';';
  return current_action_class;
}

inline void __cdecl action_sound(std::uint32_t selector) noexcept {
  trace << "action-sound:selector=" << hex32(selector) << ';';
}

inline std::uint8_t __fastcall linked_record_icon(
    const void* record, void*, std::uint32_t index) noexcept {
  trace << "record-icon:record="
        << (record == linked_record_address ? "linked" : "bad")
        << ":index=" << hex32(index) << ';';
  return static_cast<std::uint8_t>(current_action_class);
}

inline void* __fastcall reset_resource(void* resource, void*) noexcept {
  trace << "reset-resource;";
  return resource;
}

inline bool __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  const std::string resource_path(path);
  trace << "open-resource:path="
        << (resource_path == "UNIT_SPC.E5" || resource_path == "UNIT_ATK.E5"
                ? resource_path
                : "bad")
        << ';';
  return true;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void* output) noexcept {
  trace << "decode-resource:index=" << hex32(static_cast<std::uint32_t>(index))
        << ":output=" << (in_image_region(output) ? "image" : "bad") << ';';
  return 1U;
}

inline std::uint32_t __fastcall close_resource(void*, void*) noexcept {
  trace << "close-resource;";
  return 0U;
}

inline std::uint32_t __fastcall destroy_resource(void*, void*) noexcept {
  trace << "destroy-resource;";
  return 0U;
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  trace << "reverse-rows:width=" << hex32(width) << ":rows="
        << hex32(static_cast<std::uint32_t>(rows)) << ":source="
        << (in_image_region(reinterpret_cast<const void*>(source))
                ? "image" : "bad")
        << ":destination="
        << (in_image_region(reinterpret_cast<const void*>(destination))
                ? "image" : "bad")
        << ';';
}

inline std::uint32_t __fastcall select_track(
    void* bridge_state, void*, std::uint32_t track) noexcept {
  trace << "select-track:state="
        << (reinterpret_cast<std::uintptr_t>(bridge_state) == 0x004B69B8U
                ? "bridge" : "bad")
        << ":track=" << hex32(track) << ';';
  return 0U;
}

inline void __cdecl configure(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t mode) noexcept {
  trace << "configure:" << hex32(surface) << ':' << hex32(color) << ':'
        << hex32(mode) << ';';
}

inline void __cdecl surface_draw(
    std::int32_t x, std::int32_t y, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept {
  trace << "surface-draw:x=" << hex32(static_cast<std::uint32_t>(x))
        << ":y=" << hex32(static_cast<std::uint32_t>(y)) << ';';
}

inline void __cdecl copy(
    const void*, void*, std::uint32_t bytes) noexcept {
  trace << "copy:bytes=" << hex32(bytes) << ';';
}

inline caocao::native::DialogSurfaceBlitDependencies surface_dependencies() {
  return {&configure, &lookup, &surface_draw, &copy};
}

inline caocao::native::DialogIconRenderDependencies dependencies() {
  return {&lookup, &clear, &magnify, &sound, &retain_frame, &release_frame,
          &caocao::native::draw_dialog_bitmap,
          &caocao::native::blit_clamped_dialog_bitmap};
}

inline std::uint32_t dispatch_index = 0U;

inline void __fastcall dispatch_entry(
    void* receiver, void*, void* state, const void* overlay) noexcept {
  const auto state_offset = reinterpret_cast<std::uintptr_t>(state) -
      reinterpret_cast<std::uintptr_t>(receiver);
  const auto overlay_offset = reinterpret_cast<std::uintptr_t>(overlay) -
      reinterpret_cast<std::uintptr_t>(receiver);
  trace << "dispatch:index=" << hex32(dispatch_index) << ":state="
        << (state_offset == 4U ? "front" : "back") << ":overlay="
        << (overlay_offset == 0x30U ? "back" : "front") << ';';
}

#define CAOCAO_DISPATCH_PROBE(number)                                      \
  inline void __fastcall dispatch_entry_##number(                          \
      void* receiver, void* unused_edx, void* state,                       \
      const void* overlay) noexcept {                                      \
    dispatch_index = number;                                               \
    dispatch_entry(receiver, unused_edx, state, overlay);                  \
  }

CAOCAO_DISPATCH_PROBE(0)
CAOCAO_DISPATCH_PROBE(1)
CAOCAO_DISPATCH_PROBE(2)
CAOCAO_DISPATCH_PROBE(3)
CAOCAO_DISPATCH_PROBE(4)
CAOCAO_DISPATCH_PROBE(5)
CAOCAO_DISPATCH_PROBE(6)
CAOCAO_DISPATCH_PROBE(7)
CAOCAO_DISPATCH_PROBE(8)
CAOCAO_DISPATCH_PROBE(9)
CAOCAO_DISPATCH_PROBE(10)
CAOCAO_DISPATCH_PROBE(11)
CAOCAO_DISPATCH_PROBE(12)
CAOCAO_DISPATCH_PROBE(13)
CAOCAO_DISPATCH_PROBE(14)
CAOCAO_DISPATCH_PROBE(15)

#undef CAOCAO_DISPATCH_PROBE

inline caocao::native::DialogIconActionDependencies action_dependencies() {
  return {&lookup, &magnify, &sound, &retain_frame, &release_frame,
          &caocao::native::draw_dialog_bitmap,
          &caocao::native::blit_clamped_dialog_bitmap, &refresh_action,
          &set_deadline, &wait_for_deadline, &action_class, &action_sound,
          &linked_record_icon, &reset_resource, &open_resource,
          &decode_resource, &close_resource, &destroy_resource,
          &reverse_rows, &select_track, "UNIT_SPC.E5", "UNIT_ATK.E5",
          {{&dispatch_entry_0, &dispatch_entry_1, &dispatch_entry_2,
            &dispatch_entry_3, &dispatch_entry_4, &dispatch_entry_5,
            &dispatch_entry_6, &dispatch_entry_7, &dispatch_entry_8,
            &dispatch_entry_9, &dispatch_entry_10, &dispatch_entry_11,
            &dispatch_entry_12, &dispatch_entry_13, &dispatch_entry_14,
            &dispatch_entry_15}}};
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + offset) = value;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  alignas(4) std::array<std::uint8_t, 0x84> receiver{};
  alignas(4) std::array<std::uint8_t, 0x84> dispatch_state{};
  alignas(4) std::array<std::uint8_t, 0x28> header{};
  alignas(4) std::array<std::uint8_t, 0x28> overlay{};
  receiver.fill(0xA5U);
  dispatch_state.fill(0xA5U);
  header.fill(0xA5U);
  overlay.fill(0xA5U);
  detail::store_u32(receiver.data(), 0x80U, vector.receiver_y);
  detail::store_u32(header.data(), 0x20U, vector.bitmap_x);
  header[0x0DU] = vector.unit;
  detail::store_u32(header.data(), 4U,
                    static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(
                            detail::virtual_pointer(0x11000000U))));
  header[0x0EU] = vector.direction;
  detail::store_u32(dispatch_state.data(), 0x80U, vector.receiver_y);
  detail::store_u32(dispatch_state.data(), 0x24U, vector.bitmap_x);
  detail::store_u32(dispatch_state.data(), 4U,
                    static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(
                            detail::virtual_pointer(0x11000000U))));
  dispatch_state[0x0DU] = vector.unit;
  dispatch_state[0x0EU] = vector.direction;

  detail::icon_address = detail::virtual_pointer(0x20000000U);
  detail::source_address = detail::virtual_pointer(0x10004000U);
  detail::linked_record_address = detail::virtual_pointer(0x11000000U);
  detail::current_action_class = vector.action_class;
  detail::trace.str({});
  detail::trace.clear();
  caocao::native::dialog_surface_blit_dependencies() =
      detail::surface_dependencies();
  caocao::native::dialog_icon_render_dependencies() = detail::dependencies();
  caocao::native::dialog_icon_action_dependencies() =
      detail::action_dependencies();
  if (vector.function == "43D8D") {
    caocao::native::draw_empty_dialog_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "43CE6") {
    caocao::native::draw_dialog_icon_variant_zero(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44243") {
    caocao::native::draw_dialog_icon_variant_eleven(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44CCF") {
    caocao::native::toggle_dialog_icon_state_record(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44BBF") {
    caocao::native::animate_alternating_dialog_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44DAD") {
    caocao::native::animate_dialog_icon_short_step(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44939") {
    caocao::native::animate_dialog_icon_action_short_step(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44A7C") {
    caocao::native::animate_dialog_icon_action_long_step(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "43DFF") {
    caocao::native::draw_loaded_unit_special_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "43F51") {
    caocao::native::draw_reversed_loaded_unit_special_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "440F1") {
    caocao::native::draw_overlay_loaded_unit_special_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "442EA") {
    caocao::native::draw_large_unit_attack_icon(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44496") {
    caocao::native::animate_unit_attack_frames(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "446D1") {
    caocao::native::animate_repeated_unit_attack_sequence(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "44EEA") {
    caocao::native::animate_detailed_unit_special_attack_sequence(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else if (vector.function == "445943") {
    caocao::native::animate_mixed_unit_icon_sequence(
        receiver.data(), nullptr, header.data(), overlay.data());
  } else {
    caocao::native::dispatch_dialog_icon_action(
        dispatch_state.data(), nullptr, vector.side, vector.action);
  }
  caocao::native::reset_dialog_icon_render_dependencies();
  caocao::native::reset_dialog_icon_action_dependencies();
  caocao::native::reset_dialog_surface_blit_dependencies();
  detail::icon_address = nullptr;
  detail::source_address = nullptr;
  detail::linked_record_address = nullptr;
  detail::current_action_class = 0U;
  return "case=" + vector.name + "|result=00000000|x=" +
      detail::hex32(vector.function == "448524"
                        ? detail::load_u32(dispatch_state.data(), 0x24U)
                        : detail::load_u32(header.data(), 0x20U)) +
      "|direction=" + detail::hex32(header[0x0EU]) + "|events=" +
      detail::trace.str();
}

}  // namespace dialog_icon_render_test_support
