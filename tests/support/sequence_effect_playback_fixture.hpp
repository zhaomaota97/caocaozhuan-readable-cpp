#pragma once

#include <caocao/native/lzss.hpp>
#include <caocao/native/sequence_effect_command.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sequence_effect_playback_test_support {

struct Vector {
  std::string name;
  std::string entry;
  std::uint8_t mode{0U};
  std::uint8_t orient{0U};
  std::uint8_t icon{0U};
  std::uint32_t value{0U};
  bool open_succeeds{false};
  std::uint32_t first_class{0U};
  std::uint32_t second_class{0U};
};

struct Context {
  const Vector* vector{nullptr};
  void* scene{nullptr};
  void* receiver{nullptr};
  void* first{nullptr};
  void* second{nullptr};
  void* first_record{nullptr};
  void* second_record{nullptr};
  void* resource{nullptr};
  void* effect_container{nullptr};
  void* unit_container{nullptr};
  void* deadline_object{nullptr};
  void* sound_state{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string block_id(const void* pointer) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto scene = reinterpret_cast<std::uintptr_t>(context().scene);
  if (pointer == nullptr) return "other";
  if (pointer == context().resource) return "resource";
  if (pointer == context().effect_container) return "effect-container";
  if (pointer == context().unit_container) return "unit-container";
  if (pointer == context().deadline_object) return "deadline";
  if (pointer == context().sound_state) return "sound";
  if (address >= scene && address < scene + 0x400U) {
    const auto offset = static_cast<std::uint32_t>(address - scene);
    if (offset == 0U) return "receiver";
    if (offset == 0x100U) return "first";
    if (offset == 0x200U) return "second";
    if (offset == 0x300U) return "first-record";
    if (offset == 0x350U) return "second-record";
    return "scene+" + hex32(offset);
  }
  constexpr std::uintptr_t kEffect = 0x50000000U;
  constexpr std::uintptr_t kUnit = 0x51000000U;
  if (address >= kEffect && address < kEffect + 0x100000U)
    return "effect+" + hex32(static_cast<std::uint32_t>(address - kEffect));
  if (address >= kUnit && address < kUnit + 0x100000U)
    return "unit+" + hex32(static_cast<std::uint32_t>(address - kUnit));
  return "other";
}

inline void* __fastcall initialize_state(void* state, void*) noexcept {
  context().resource = state;
  context().trace += "init=" + block_id(state) + ';';
  return state;
}

inline std::uint8_t __fastcall action_icon(
    const std::uint32_t* record, void*, std::uint32_t selector) noexcept {
  context().trace += "icon=" +
      block_id(record) + ':' + hex32(selector) + ';';
  return context().vector->icon;
}

inline bool __fastcall open_resource(
    void* resource, void*, const char* path) noexcept {
  context().trace += "open=" +
      block_id(resource) + ':' + path + ';';
  return context().vector->open_succeeds;
}

inline std::uint32_t __fastcall container(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  context().trace += "container=" + block_id(object) + ':' +
      hex32(offset) + ':' + hex32(first_index) + ':' +
      hex32(count) + ';';
  if (object == context().effect_container)
    return 0x50000000U + offset;
  if (object == context().unit_container)
    return 0x51000000U + offset;
  return 0x52000000U + offset;
}

inline std::uint32_t __cdecl decode_resource(
    void* resource, std::int32_t index,
    std::uint8_t* output) noexcept {
  context().trace += "decode=" + block_id(resource) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      block_id(output) + ';';
  return 1U;
}

inline std::uint32_t __fastcall close_resource(
    std::uint32_t* resource) noexcept {
  context().trace += "close=" + block_id(resource) + ';';
  return 1U;
}

inline std::uint32_t __fastcall release_state(
    std::uint32_t* state) noexcept {
  context().trace += "release-state=" + block_id(state) + ';';
  return 1U;
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept {
  context().trace += "reverse=" + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(rows)) + ':' +
      block_id(reinterpret_cast<const void*>(source)) + ':' +
      block_id(reinterpret_cast<const void*>(destination)) + ';';
}

inline void __cdecl magnify(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  context().trace += "magnify=" + block_id(pixels) + ':' +
      block_id(output) + ':' + hex32(width) + ':' +
      hex32(height) + ';';
}

inline void __fastcall prepare_prelude(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  context().trace += "prelude=" + block_id(receiver) + ':' +
      block_id(first) + ':' + block_id(second) + ':' +
      hex32(value) + ';';
}

inline void __fastcall prepare_real_prelude(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  caocao::native::prepare_sequence_effect_targets(
      receiver, nullptr, first, second, value);
}

inline std::uint32_t __fastcall action_class(
    const void* object, void*) noexcept {
  const auto result = object == context().first_record
      ? context().vector->first_class
      : object == context().second_record
          ? context().vector->second_class : 0xFFFFFFFFU;
  context().trace += "class=" + block_id(object) + ':' +
      hex32(result) + ';';
  return result;
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release-frame;";
}

inline void __fastcall draw_bitmap(
    void* receiver, void*, const void* bitmap,
    std::uint32_t include_backdrop) noexcept {
  context().trace += "draw=" + block_id(receiver) + ':' +
      block_id(bitmap) + ':' + hex32(include_backdrop) + ';';
}

inline void __fastcall play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  context().trace += "sound=" + block_id(state) + ':' +
      hex32(static_cast<std::uint32_t>(sound)) + ':' +
      hex32(static_cast<std::uint32_t>(restart)) + ';';
}

inline void __cdecl copy_bytes(
    void* destination, const void* source,
    std::uint32_t size) noexcept {
  context().trace += "copy=" + block_id(destination) + ':' +
      block_id(source) + ':' + hex32(size) + ';';
}

inline void __cdecl add_tint(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height, std::uint32_t tint) noexcept {
  context().trace += "tint=" + block_id(pixels) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(tint) + ';';
}

inline void __fastcall blit_bitmap(
    void* receiver, void*, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap) noexcept {
  const auto scene = reinterpret_cast<std::uintptr_t>(context().scene);
  context().trace += "blit=" + block_id(receiver) + ':' +
      hex32(static_cast<std::uint32_t>(
          static_cast<std::uintptr_t>(x) - scene)) + ':' +
      hex32(static_cast<std::uint32_t>(
          static_cast<std::uintptr_t>(y))) + ':' +
      hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      block_id(pixels) + ':' + block_id(bitmap) + ';';
}

inline void __fastcall set_deadline(
    void* deadline, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + block_id(deadline) + ':' +
      hex32(amount) + ';';
}

inline void __cdecl wait() noexcept {
  context().trace += "wait;";
}

inline void __fastcall refresh_image(
    void* object, void*, std::uint32_t requested_state) noexcept {
  context().trace += "image-refresh=" + block_id(object) + ':' +
      hex32(requested_state) + ';';
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(
      static_cast<std::uint8_t*>(object) + offset,
      &value, sizeof(value));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string mode;
    std::string orient;
    std::string icon;
    std::string value;
    std::string open;
    std::string first_class;
    std::string second_class;
    row >> vector.name >> vector.entry >> mode >> orient >> icon >> value >>
        open >> first_class >> second_class;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.mode = static_cast<std::uint8_t>(parse_u32(mode));
    vector.orient = static_cast<std::uint8_t>(parse_u32(orient));
    vector.icon = static_cast<std::uint8_t>(parse_u32(icon));
    vector.value = parse_u32(value);
    vector.open_succeeds = parse_u32(open) != 0U;
    vector.first_class = parse_u32(first_class);
    vector.second_class = parse_u32(second_class);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("empty vector file");
  return vectors;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 0x400> scene{};
  std::array<std::uint8_t, 8> effect_container{};
  std::array<std::uint8_t, 8> unit_container{};
  std::array<std::uint8_t, 8> deadline{};
  std::array<std::uint8_t, 8> sound{};
  caocao::native::LzssInputState resource{};

  context().scene = scene.data();
  context().receiver = scene.data();
  context().first = scene.data() + 0x100;
  context().second = scene.data() + 0x200;
  context().first_record = scene.data() + 0x300;
  context().second_record = scene.data() + 0x350;
  context().effect_container = effect_container.data();
  context().unit_container = unit_container.data();
  context().deadline_object = deadline.data();
  context().sound_state = sound.data();

  const auto first_record = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().first_record));
  const auto second_record = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().second_record));
  store_u32(context().first, 4U, first_record);
  store_u32(context().second, 4U, second_record);
  static_cast<std::uint8_t*>(context().first)[0x0DU] = vector.icon;
  static_cast<std::uint8_t*>(context().second)[0x0DU] = vector.icon;
  static_cast<std::uint8_t*>(context().first)[0x0EU] = vector.orient;
  const auto scene_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene.data()));
  store_u32(context().first, 0x20U, scene_base + 0x120U);
  store_u32(context().second, 0x20U, scene_base + 0x220U);
  store_u32(context().receiver, 0x80U, 0x40U);

  caocao::native::sequence_effect_playback_dependencies() = {
      &action_icon,
      &initialize_state,
      &open_resource,
      &container,
      &decode_resource,
      &close_resource,
      &release_state,
      &reverse_rows,
      &magnify,
      &prepare_real_prelude,
      &action_class,
      &retain_frame,
      &draw_bitmap,
      &play_sound,
      &copy_bytes,
      &add_tint,
      &blit_bitmap,
      &release_frame,
      &set_deadline,
      &wait,
      &refresh_image,
      effect_container.data(),
      unit_container.data(),
      "UNIT_SPC.E5",
      deadline.data(),
      sound.data(),
  };
  if (vector.entry == "prelude") {
    caocao::native::prepare_sequence_effect_targets(
        context().receiver, nullptr, context().first,
        context().second, vector.value);
  } else if (vector.entry == "explosion") {
    caocao::native::apply_sequence_effect_explosion_mode(
        context().receiver, nullptr, context().first,
        context().second, vector.value, vector.mode);
  } else if (vector.entry == "mode-two") {
    caocao::native::apply_sequence_effect_movement_mode_two(
        context().receiver, nullptr, context().first,
        context().second, vector.value);
  } else if (vector.entry == "mode-three") {
    caocao::native::apply_sequence_effect_movement_mode_three(
        context().receiver, nullptr, context().first,
        context().second, vector.value);
  } else if (vector.entry == "mode-four") {
    caocao::native::apply_sequence_effect_movement_mode_four(
        context().receiver, nullptr, context().first,
        context().second, vector.value);
  } else if (vector.entry == "clear-zero") {
    caocao::native::apply_sequence_effect_clear_mode_zero(
        context().receiver, nullptr, context().first,
        context().second, vector.value);
  } else if (vector.entry == "clear-one") {
    caocao::native::apply_sequence_effect_clear_mode_one(
        context().receiver, nullptr, context().first,
        context().second, vector.value);
  } else if (vector.entry == "clear-two") {
    caocao::native::apply_sequence_effect_clear_mode_two(
        context().receiver, nullptr, context().first, context().second);
  } else {
    throw std::runtime_error("unknown sequence effect entry: " + vector.entry);
  }
  const auto trace = context().trace;
  caocao::native::reset_sequence_effect_playback_dependencies();
  return "name=" + vector.name + " trace=" + trace +
      " first-x=scene+00000120 second-x=scene+00000220" +
      " receiver-y=" + hex32(0x40U);
}

}  // namespace sequence_effect_playback_test_support
