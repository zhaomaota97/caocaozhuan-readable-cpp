#pragma once

#include <caocao/native/dialog_display.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_display_test_support {

constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kActionIdentityTable = 0x004A1B68U;
constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kActionState = 0x004B0770U;
constexpr std::uintptr_t kDialogWindow = 0x004B6930U;
constexpr std::uintptr_t kTextCursor = 0x00492F38U;

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t action_index{};
  std::uint32_t flags{};
  std::uint32_t global_mode{};
  std::uint32_t width{};
  std::uint32_t height{};
  std::uint32_t camera_x{};
  std::uint32_t camera_y{};
  std::uint32_t viewport_x{};
  std::uint32_t viewport_y{};
  std::uint32_t unit_index{};
  std::uint32_t unit_state{};
  std::uint32_t coordinate{};
  std::uint32_t status_class{};
  std::uint32_t status_x{};
  std::uint32_t status_y{};
  std::uint32_t fixed_zero{};
  std::uint32_t action_mode{};
  std::uint32_t action_flags{};
  std::uint32_t record_width{};
  std::uint32_t lookup_null{};
  std::uint32_t status_null{};
  std::uint32_t special_prev_match{};
  std::uint32_t record_prev_match{};
  std::uint32_t initial_special_flip{};
  std::uint32_t initial_record_flip{};
  std::vector<std::uint8_t> text;
  std::vector<std::uint8_t> consume;
};

inline std::uint32_t parse_hex32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_hex_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  result.reserve(value.size() / 2U);
  for (std::size_t index = 0U; index + 1U < value.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(std::stoul(
        value.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::array<std::string, 29> fields{};
    for (auto& field : fields) {
      if (!(row >> field)) return {};
    }
    Vector vector{};
    vector.name = fields[0];
    vector.function = fields[1];
    vector.action_index = parse_hex32(fields[2]);
    vector.flags = parse_hex32(fields[3]);
    vector.global_mode = parse_hex32(fields[4]);
    vector.width = parse_hex32(fields[5]);
    vector.height = parse_hex32(fields[6]);
    vector.camera_x = parse_hex32(fields[7]);
    vector.camera_y = parse_hex32(fields[8]);
    vector.viewport_x = parse_hex32(fields[9]);
    vector.viewport_y = parse_hex32(fields[10]);
    vector.unit_index = parse_hex32(fields[11]);
    vector.unit_state = parse_hex32(fields[12]);
    vector.coordinate = parse_hex32(fields[13]);
    vector.status_class = parse_hex32(fields[14]);
    vector.status_x = parse_hex32(fields[15]);
    vector.status_y = parse_hex32(fields[16]);
    vector.fixed_zero = parse_hex32(fields[17]);
    vector.action_mode = parse_hex32(fields[18]);
    vector.action_flags = parse_hex32(fields[19]);
    vector.record_width = parse_hex32(fields[20]);
    vector.lookup_null = parse_hex32(fields[21]);
    vector.status_null = parse_hex32(fields[22]);
    vector.special_prev_match = parse_hex32(fields[23]);
    vector.record_prev_match = parse_hex32(fields[24]);
    vector.initial_special_flip = parse_hex32(fields[25]);
    vector.initial_record_flip = parse_hex32(fields[26]);
    vector.text = parse_hex_bytes(fields[27]);
    vector.consume = parse_hex_bytes(fields[28]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 64> text{};
  std::uint16_t coordinate{};
  std::array<std::uint32_t, 2> metadata{};
  std::array<std::uint8_t, 32> resource{};
  std::array<std::uint8_t, 0x100> arrow{};
  std::array<std::uint8_t, 0x100> saved{};
  const std::uint8_t* saved_pixels = nullptr;
  std::array<std::uint8_t, 8> name{0x41U, 0x42U, 0x43U, 0x00U};
  std::uint32_t render_index{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uintptr_t record_pointer(const Vector& vector) {
  return kActionIdentityTable + vector.action_index * 0x48U;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (address == record_pointer(*current.vector)) return "record";
  if (address == kActionIdentityTable +
      current.vector->action_index * 0x48U) return "identity";
  if (address >= kUnitRecordTable && address < kUnitRecordTable +
      0x73U * kUnitRecordStride &&
      (address - kUnitRecordTable) % kUnitRecordStride == 0U) {
    return "unit:" + hex8(static_cast<std::uint32_t>(
        (address - kUnitRecordTable) / kUnitRecordStride));
  }
  if (pointer == current.text.data()) return "text";
  if (pointer == &current.coordinate) return "coordinate";
  if (pointer == current.metadata.data()) return "metadata";
  if (pointer == current.resource.data()) return "resource";
  if (pointer == current.arrow.data()) return "arrow";
  if (pointer == current.saved.data()) return "saved";
  if (pointer == current.name.data()) return "name";
  if (address == kActionState) return "action-state";
  if (address == kDialogWindow) return "dialog";
  if (address == kTextCursor) return "text-cursor";
  if (address == kCamera) return "camera";
  return hex32(address);
}

inline bool is_numeric_label(
    const std::string& text, const void* pointer) noexcept {
  return text == hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::string text_prefix() {
  const auto* current = context().vector;
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0U; index < 8U; ++index) {
    stream << std::setw(2) << unsigned(index < current->text.size()
        ? current->text[index] : 0U);
  }
  return stream.str();
}

inline const std::uint8_t* __cdecl capture_lookup_record(
    std::uint32_t action_index) noexcept {
  auto& current = context();
  const auto* result = current.vector->lookup_null != 0U ? nullptr
      : reinterpret_cast<const std::uint8_t *>(record_pointer(*current.vector));
  current.events += "lookup:index=" + hex32(action_index) + ":result=" +
      (result == nullptr ? std::string("null") : std::string("record")) + ";";
  return result;
}

inline std::uint32_t __fastcall capture_camera_width(
    const void* object, void*) noexcept {
  context().events += "camera-width:" + label(object) + ":result=" +
      hex32(context().vector->width) + ";";
  return context().vector->width;
}

inline std::uint32_t __fastcall capture_camera_height(
    const void* object, void*) noexcept {
  context().events += "camera-height:" + label(object) + ":result=" +
      hex32(context().vector->height) + ";";
  return context().vector->height;
}

inline std::uint32_t __fastcall capture_camera_origin_x(
    const void* object, void*) noexcept {
  context().events += "camera-x:" + label(object) + ":result=" +
      hex32(context().vector->camera_x) + ";";
  return context().vector->camera_x;
}

inline std::uint32_t __fastcall capture_camera_origin_y(
    const void* object, void*) noexcept {
  context().events += "camera-y:" + label(object) + ":result=" +
      hex32(context().vector->camera_y) + ";";
  return context().vector->camera_y;
}

inline std::uint32_t __fastcall capture_viewport_x(
    const void* object, void*) noexcept {
  context().events += "viewport-x:" + label(object) + ":result=" +
      hex32(context().vector->viewport_x) + ";";
  return context().vector->viewport_x;
}

inline std::uint32_t __fastcall capture_viewport_y(
    const void* object, void*) noexcept {
  context().events += "viewport-y:" + label(object) + ":result=" +
      hex32(context().vector->viewport_y) + ";";
  return context().vector->viewport_y;
}

inline std::uint8_t __fastcall capture_unit_index(
    const std::uint16_t* identity, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(identity);
  const auto expected = kActionIdentityTable +
      context().vector->action_index * 0x48U;
  context().events += "unit-index:" +
      (address == expected ? std::string("identity") : label(identity)) + ":result=" +
      hex8(context().vector->unit_index) + ";";
  return static_cast<std::uint8_t>(context().vector->unit_index);
}

inline std::uint8_t __fastcall capture_unit_state(
    const void* record, void*) noexcept {
  context().events += "unit-state:" + label(record) + ":result=" +
      hex8(context().vector->unit_state) + ";";
  return static_cast<std::uint8_t>(context().vector->unit_state);
}

inline const std::uint8_t* __fastcall capture_unit_coordinates(
    const void* record, void*) noexcept {
  context().events += "unit-coordinates:" + label(record) + ":result=coordinate;";
  return reinterpret_cast<const std::uint8_t *>(&context().coordinate);
}

inline const std::uint32_t* __cdecl capture_status_coordinates(
    const void* record) noexcept {
  auto& current = context();
  const auto* result = current.vector->status_null != 0U ? nullptr
      : current.metadata.data();
  current.events += "status-coordinates:" + label(record) + ":result=" +
      label(result) + ";";
  return result;
}

inline std::uint32_t __cdecl capture_status_class(
    const void* record) noexcept {
  context().events += "status-class:" + label(record) + ":result=" +
      hex8(context().vector->status_class) + ";";
  return context().vector->status_class;
}

inline bool __cdecl capture_global_mode() noexcept {
  context().events += "global-mode:result=" +
      hex32(context().vector->global_mode) + ";";
  return context().vector->global_mode != 0U;
}

inline bool __fastcall capture_fixed_zero(
    const void* object, void*) noexcept {
  context().events += "fixed-zero:" + label(object) + ":result=" +
      hex32(context().vector->fixed_zero) + ";";
  return context().vector->fixed_zero != 0U;
}

inline std::uint8_t __fastcall capture_action_mode(
    const void* object, void*) noexcept {
  context().events += "action-mode:" + label(object) + ":result=" +
      hex8(context().vector->action_mode) + ";";
  return static_cast<std::uint8_t>(context().vector->action_mode);
}

inline std::uint16_t __cdecl capture_action_flags(
    const void* object) noexcept {
  (void)object;
  context().events += "action-flags:action-state:result=" +
      hex32(context().vector->action_flags) + ";";
  return static_cast<std::uint16_t>(context().vector->action_flags);
}

inline void __cdecl capture_drain() noexcept { context().events += "drain;"; }
inline void __cdecl capture_retain() noexcept { context().events += "retain;"; }
inline void __cdecl capture_release() noexcept { context().events += "release;"; }

inline void __cdecl capture_text_state(std::uint32_t value) noexcept {
  context().events += "text-state:" + hex32(value) + ";";
}

inline void __cdecl capture_text_tail(std::uint32_t value) noexcept {
  context().events += "text-tail:" + hex32(value) + ";";
}

inline void __cdecl capture_text_color(std::uint32_t value) noexcept {
  context().events += "text-color:" + hex32(value) + ";";
}

inline void __cdecl capture_move_text(
    std::uint32_t x, std::int32_t y) noexcept {
  context().events += "move-text:x=" + hex32(x) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ";";
}

inline void __fastcall capture_dialog(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  context().events += "dialog:" + label(object) + ":x=" + hex32(x) + ":y=" +
      hex32(y) + ":width=" + hex32(width) + ":height=" + hex32(height) +
      ":style=" + hex32(style) + ";";
}

inline void __fastcall capture_background(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  context().events += "background:" + label(object) + ":x=" + hex32(x) +
      ":y=" + hex32(y) + ":width=" + hex32(width) + ":height=" +
      hex32(height) + ":style=" + hex32(style) + ":mode=" + hex32(mode) + ";";
}

inline void __fastcall capture_top_layer(void* object, void*) noexcept {
  context().events += "top-layer:" + label(object) + ";";
}

inline void __cdecl capture_fill(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  context().events += "fill:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":mode=" +
      hex32(static_cast<std::uint32_t>(mode)) + ":color=" + hex32(color) + ";";
}

inline void __cdecl capture_configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().events += "configure:" + hex32(state) + ":" + hex32(color) + ":" +
      hex32(tail) + ";";
}

inline const std::uint8_t* __fastcall capture_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  context().events += "container:" + label(container) + ":offset=" +
      hex32(offset) + ":first=" + hex32(first_index) + ":count=" +
      hex32(count) + ":result=resource;";
  return context().resource.data();
}

inline void __cdecl capture_copy(
    const void* source, void* destination, std::uint32_t count) noexcept {
  auto destination_label = label(destination);
  if (is_numeric_label(destination_label, destination)) destination_label = "arrow";
  context().events += "copy:source=" + label(source) + ":destination=" +
      destination_label + ":count=" + hex32(count) + ";";
}

inline void __cdecl capture_reverse_vertical(
    std::uint8_t* pixels, std::uint32_t width,
    std::uint32_t height) noexcept {
  auto pixels_label = label(pixels);
  if (is_numeric_label(pixels_label, pixels)) pixels_label = "arrow";
  context().events += "reverse-vertical:" + pixels_label + ":" +
      hex32(width) + ":" + hex32(height) + ";";
}

inline void __cdecl capture_reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  auto destination_label = label(reinterpret_cast<const void *>(destination));
  if (is_numeric_label(
          destination_label, reinterpret_cast<const void *>(destination))) {
    destination_label = "arrow";
  }
  context().events += "reverse-rows:" + hex32(width) + ":" +
      hex32(static_cast<std::uint32_t>(rows)) + ":" +
      label(reinterpret_cast<const void *>(source)) + ":" +
      destination_label + ";";
}

inline void __cdecl capture_blit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels) noexcept {
  auto pixels_label = label(pixels);
  if (pixels == context().saved_pixels) pixels_label = "saved";
  if (is_numeric_label(pixels_label, pixels)) pixels_label = "arrow";
  context().events += "blit:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":pixels=" + pixels_label + ";";
}

inline void __cdecl capture_capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  context().saved_pixels = pixels;
  if (pixels == reinterpret_cast<std::uint8_t *>(kTextCursor)) {
    context().events += "capture-overlaps-text;";
  }
  const auto& vector = *context().vector;
  if (vector.function == "map" &&
      (vector.unit_index == 0xFFU || vector.unit_state != 2U)) {
    context().events += "capture-unpositioned:width=" + hex32(width) +
        ":height=" + hex32(static_cast<std::uint32_t>(height)) +
        ":pixels=saved;";
    return;
  }
  context().events += "capture:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":pixels=saved;";
}

inline std::int32_t __fastcall capture_record_width(
    const void* record, void*) noexcept {
  context().events += "record-width:" + label(record) + ":result=" +
      hex32(context().vector->record_width) + ";";
  return static_cast<std::int32_t>(context().vector->record_width);
}

inline void __cdecl capture_cached_name(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept {
  context().events += "cached-name:x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":index=" + hex32(index) + ";";
}

inline std::uint8_t* __fastcall capture_nondigit_name(
    void* record, void*) noexcept {
  context().events += "nondigit-name:" + label(record) + ":result=name;";
  return context().name.data();
}

inline void __cdecl capture_formatted(
    const void* ignored, const void* format,
    const std::uint8_t* value) noexcept {
  context().events += "formatted:" + label(ignored) + ":" + label(format) + ":" +
      label(value) + ";";
}

inline std::int32_t __cdecl capture_render(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  auto& current = context();
  const auto& consume = current.vector->consume;
  const auto consumed = consume.empty() ? 1U :
      consume[current.render_index % consume.size()];
  const auto offset = static_cast<std::size_t>(text - current.text.data());
  std::ostringstream prefix;
  prefix << std::hex << std::setfill('0');
  for (std::size_t index = 0U; index < 8U; ++index) {
    prefix << std::setw(2) << unsigned(
        offset + index < current.vector->text.size()
            ? current.vector->text[offset + index] : 0U);
  }
  current.events += "render:x=" + hex32(x) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":prefix=" + prefix.str() +
      ":interactive=" + hex32(static_cast<std::uint32_t>(interactive)) +
      ":consumed=" + hex32(consumed) + ";";
  ++current.render_index;
  return static_cast<std::int32_t>(consumed);
}

inline void __fastcall capture_pump(void* object, void*) noexcept {
  context().events += "pump:" + label(object) + ";";
}

inline void __cdecl capture_delay(std::int32_t value) noexcept {
  context().events += "delay:" + hex32(static_cast<std::uint32_t>(value)) + ";";
}

inline void __cdecl capture_hover() noexcept { context().events += "hover;"; }

inline std::intptr_t __stdcall capture_send(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  context().events += "send:window=" + label(window) + ":message=" +
      hex32(message) + ":wparam=" +
      hex32(static_cast<std::uint32_t>(wparam)) + ":lparam=" +
      hex32(static_cast<std::uint32_t>(lparam)) + ";";
  return 0;
}

inline caocao::native::DialogDisplayDependencies dependencies() {
  return {
      &capture_lookup_record,
      &capture_camera_width,
      &capture_camera_height,
      &capture_camera_origin_x,
      &capture_camera_origin_y,
      &capture_viewport_x,
      &capture_viewport_y,
      &capture_unit_index,
      &capture_unit_state,
      &capture_unit_coordinates,
      &capture_status_coordinates,
      &capture_status_class,
      &capture_global_mode,
      &capture_fixed_zero,
      &capture_action_mode,
      &capture_action_flags,
      &capture_drain,
      &capture_retain,
      &capture_release,
      &capture_text_state,
      &capture_text_tail,
      &capture_text_color,
      &capture_move_text,
      &capture_dialog,
      &capture_background,
      &capture_top_layer,
      &capture_fill,
      &capture_configure,
      &capture_lookup_container,
      &capture_copy,
      &capture_reverse_vertical,
      &capture_reverse_rows,
      &capture_blit,
      &capture_capture,
      &capture_record_width,
      &capture_cached_name,
      &capture_nondigit_name,
      &capture_formatted,
      &capture_render,
      &capture_pump,
      &capture_delay,
      &capture_hover,
      &capture_send,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.coordinate = static_cast<std::uint16_t>(vector.coordinate);
  current.metadata = {vector.status_x, vector.status_y};
  current.render_index = 0U;
  current.saved_pixels = nullptr;
  current.text.fill(0U);
  for (std::size_t index = 0U; index < vector.text.size(); ++index) {
    current.text[index] = vector.text[index];
  }

  using namespace caocao::native;
  reset_dialog_display_dependencies();
  dialog_display_dependencies() = dependencies();
  auto& state = dialog_display_global_state();
  reset_dialog_display_global_state();
  state.previous_special_record = vector.special_prev_match != 0U
      ? record_pointer(vector) : 0U;
  state.previous_record = vector.record_prev_match != 0U
      ? record_pointer(vector) : 0U;
  state.special_flip = vector.initial_special_flip;
  state.record_flip = vector.initial_record_flip;

  std::uint32_t result = 0U;
  if (vector.function == "map") {
    result = display_map_dialog(
        current.text.data(), vector.action_index, vector.flags);
  } else {
    result = display_dialog_text(
        current.text.data(), vector.action_index, vector.flags);
  }

  const auto special_previous = static_cast<std::uint32_t>(
      state.previous_special_record);
  const auto record_previous = static_cast<std::uint32_t>(
      state.previous_record);
  const auto special_flip = state.special_flip;
  const auto record_flip = state.record_flip;
  reset_dialog_display_dependencies();
  reset_dialog_display_global_state();

  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events + "state=" +
      hex32(special_previous) + ":" + hex32(special_flip) + ":" +
      hex32(record_previous) + ":" + hex32(record_flip);
}

}  // namespace dialog_display_test_support
