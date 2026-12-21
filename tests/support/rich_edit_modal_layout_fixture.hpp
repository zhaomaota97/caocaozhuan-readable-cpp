#pragma once

#include <caocao/native/rich_edit_modal_layout.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace rich_edit_modal_layout_test_support {

constexpr std::uint32_t kWindow = 0x10001000U;
constexpr std::uint32_t kBody = 0x10002000U;
constexpr std::array<std::uint32_t, 3> kChildren{
    0x10003000U, 0x10004000U, 0x10005000U};
constexpr std::uint32_t kParent = 0x10006000U;
constexpr std::uint32_t kDeviceContext = 0x20000001U;
constexpr std::uint32_t kFont = 0x20000002U;
constexpr std::uint32_t kPreviousFont = 0x20000003U;

struct Vector {
  std::string name;
  std::string text_hex;
  std::string caption_hex;
  std::unordered_map<std::string, std::uint32_t> values;

  std::uint32_t operator[](const char* field) const {
    const auto found = values.find(field);
    if (found == values.end()) throw std::runtime_error(field);
    return found->second;
  }
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open modal-layout vectors");
  std::string header;
  if (!std::getline(stream, header)) return {};
  std::istringstream header_row(header);
  std::vector<std::string> fields;
  std::string field;
  while (header_row >> field) fields.push_back(field);

  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> columns(fields.size());
    for (auto& column : columns) {
      if (!(row >> column)) throw std::runtime_error("short modal-layout row");
    }
    Vector vector;
    vector.name = columns[0];
    vector.text_hex = columns[1];
    vector.caption_hex = columns[2];
    for (std::size_t index = 3; index < fields.size(); ++index) {
      vector.values.emplace(fields[index], parse_hex(columns[index]));
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex_bytes(const std::uint8_t* bytes,
                             std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::vector<std::uint8_t> decode_hex(const std::string& text,
                                             bool append_zero) {
  if (text.size() % 2U != 0U) throw std::runtime_error("odd hex string");
  std::vector<std::uint8_t> bytes;
  bytes.reserve(text.size() / 2U + (append_zero ? 1U : 0U));
  for (std::size_t index = 0; index < text.size(); index += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  if (append_zero && (bytes.empty() || bytes.back() != 0U)) bytes.push_back(0);
  return bytes;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

namespace detail {

inline std::string events;
inline const Vector* current = nullptr;
inline std::size_t extent_index = 0;
inline std::vector<std::uint8_t> text_storage;
inline std::vector<std::uint8_t> caption_storage;

inline std::uint32_t word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::string string_hex(const char* text) noexcept {
  return text == nullptr ? std::string("null")
                         : hex_bytes(reinterpret_cast<const std::uint8_t*>(text),
                                     std::strlen(text));
}

inline int child_index(std::uint32_t handle) noexcept {
  for (std::size_t index = 0; index < kChildren.size(); ++index) {
    if (kChildren[index] == handle) return static_cast<int>(index);
  }
  return -1;
}

inline caocao::native::RichEditModalRectangle rectangle_for(
    std::uint32_t handle) noexcept {
  const auto& v = *current;
  if (handle == kWindow) {
    return {static_cast<std::int32_t>(v["window_left"]),
            static_cast<std::int32_t>(v["window_top"]),
            static_cast<std::int32_t>(v["window_right"]),
            static_cast<std::int32_t>(v["window_bottom"])};
  }
  if (handle == kBody) {
    return {static_cast<std::int32_t>(v["body_left"]),
            static_cast<std::int32_t>(v["body_top"]),
            static_cast<std::int32_t>(v["body_right"]),
            static_cast<std::int32_t>(v["body_bottom"])};
  }
  const auto index = child_index(handle);
  if (index >= 0) {
    const std::array<const char*, 3> widths{
        "button_width_0", "button_width_1", "button_width_2"};
    const std::array<const char*, 3> lefts{
        "button_left_0", "button_left_1", "button_left_2"};
    const auto left = static_cast<std::int32_t>(v[lefts[index]]);
    const auto top = static_cast<std::int32_t>(v["button_top"]);
    return {left, top, left + static_cast<std::int32_t>(v[widths[index]]),
            top + static_cast<std::int32_t>(v["button_height"])};
  }
  return {};
}

inline void* __stdcall get_dc(void* window) noexcept {
  events += "dc:" + hex32(word(window)) + ':' + hex32(kDeviceContext) + ';';
  return pointer(kDeviceContext);
}

inline std::int32_t __stdcall get_device_caps(void* device_context,
                                               std::int32_t index) noexcept {
  const auto result = (*current)["device_caps"];
  events += "caps:" + hex32(word(device_context)) + ':' + hex32(index) + ':' +
            hex32(result) + ';';
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall mul_div(std::int32_t number,
                                      std::int32_t numerator,
                                      std::int32_t denominator) noexcept {
  const auto result = (*current)["font_height"];
  events += "mul:" + hex32(number) + ':' + hex32(numerator) + ':' +
            hex32(denominator) + ':' + hex32(result) + ';';
  return static_cast<std::int32_t>(result);
}

inline void* __stdcall create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  (void)width; (void)escapement; (void)orientation; (void)weight; (void)italic;
  (void)underline; (void)strike_out; (void)character_set;
  (void)output_precision; (void)clip_precision; (void)quality;
  (void)pitch_and_family;
  events += "font:" + hex32(height) + ':' + string_hex(face_name) + ';';
  return pointer(kFont);
}

inline void* __stdcall select_object(void* device_context,
                                     void* object) noexcept {
  events += "select:" + hex32(word(device_context)) + ':' + hex32(word(object)) +
            ':' + hex32(kPreviousFont) + ';';
  return pointer(kPreviousFont);
}

inline std::int32_t __stdcall get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    caocao::native::RichEditModalSize* size) noexcept {
  const auto index = extent_index++;
  const auto width_field = index == 0 ? "measure_width_0"
      : index == 1 ? "measure_width_1"
      : index == 2 ? "measure_width_2" : "measure_width_3";
  const auto height_field = index == 0 ? "measure_height_0"
      : index == 1 ? "measure_height_1"
      : index == 2 ? "measure_height_2" : "measure_height_3";
  size->cx = static_cast<std::int32_t>((*current)[width_field]);
  size->cy = static_cast<std::int32_t>((*current)[height_field]);
  events += "extent:" + hex32(index) + ':' + hex32(word(device_context)) + ':' +
            hex_bytes(reinterpret_cast<const std::uint8_t*>(text),
                      static_cast<std::size_t>(count)) + ':' + hex32(count) +
            ':' + hex32(size->cx) + ':' + hex32(size->cy) + ';';
  return 1;
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  events += "delete:" + hex32(word(object)) + ';';
  return 1;
}

inline std::int32_t __stdcall release_dc(void* window,
                                          void* device_context) noexcept {
  events += "release:" + hex32(word(window)) + ':' +
            hex32(word(device_context)) + ';';
  return 1;
}

inline void* __stdcall get_dlg_item(void* window,
                                    std::int32_t identifier) noexcept {
  const auto result = identifier == 0x534 ? kBody : 0U;
  events += "control:" + hex32(word(window)) + ':' + hex32(identifier) + ':' +
            hex32(result) + ';';
  return pointer(result);
}

inline std::int32_t __stdcall get_window_rectangle(
    void* window, caocao::native::RichEditModalRectangle* rectangle) noexcept {
  const auto result = rectangle_for(word(window));
  *rectangle = result;
  events += "wrect:" + hex32(word(window)) + ':' + hex32(result.left) + ':' +
            hex32(result.top) + ':' + hex32(result.right) + ':' +
            hex32(result.bottom) + ';';
  return 1;
}

inline std::int32_t __stdcall screen_to_client(
    void* window, caocao::native::RichEditModalPoint* point) noexcept {
  const auto input_x = point->x;
  const auto input_y = point->y;
  point->x -= static_cast<std::int32_t>((*current)["screen_x"]);
  point->y -= static_cast<std::int32_t>((*current)["screen_y"]);
  events += "s2c:" + hex32(word(window)) + ':' + hex32(input_x) + ':' +
            hex32(input_y) + ':' + hex32(point->x) + ':' + hex32(point->y) + ';';
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  events += "pos:" + hex32(word(window)) + ':' + hex32(word(insert_after)) + ':' +
            hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
            hex32(height) + ':' + hex32(flags) + ';';
  return 1;
}

inline std::int32_t __stdcall get_window_long(void* window,
                                               std::int32_t index) noexcept {
  std::uint32_t result = 0;
  if (word(window) == kBody) result = (*current)["body_style"];
  else {
    const auto child = child_index(word(window));
    if (child >= 0 && (((*current)["child_style_mask"] >> child) & 1U) != 0U) {
      result = 1;
    }
  }
  events += "getstyle:" + hex32(word(window)) + ':' + hex32(index) + ':' +
            hex32(result) + ';';
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  events += "setstyle:" + hex32(word(window)) + ':' + hex32(index) + ':' +
            hex32(value) + ';';
  return 0;
}

inline std::int32_t __stdcall set_window_text(void* window,
                                               const char* text) noexcept {
  events += "text:" + hex32(word(window)) + ':' + string_hex(text) + ';';
  return 1;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, caocao::native::RichEditModalRectangle* rectangle) noexcept {
  *rectangle = {0, 0, static_cast<std::int32_t>((*current)["client_width"]),
                static_cast<std::int32_t>((*current)["client_height"])};
  events += "client:" + hex32(word(window)) + ':' + hex32(rectangle->left) +
            ':' + hex32(rectangle->top) + ':' + hex32(rectangle->right) + ':' +
            hex32(rectangle->bottom) + ';';
  return 1;
}

inline void* __stdcall get_window(void* window,
                                  std::uint32_t command) noexcept {
  const auto handle = word(window);
  std::uint32_t result = 0;
  if (command == 2U) {
    if (handle == kBody && (*current)["child_count"] != 0U) result = kChildren[0];
  } else if (command == 3U) {
    const auto index = child_index(handle);
    if (index >= 0 && static_cast<std::uint32_t>(index + 1) <
                          (*current)["child_count"]) {
      result = kChildren[static_cast<std::size_t>(index + 1)];
    }
  }
  events += "getwin:" + hex32(handle) + ':' + hex32(command) + ':' +
            hex32(result) + ';';
  return pointer(result);
}

inline std::int32_t __stdcall get_class_name(
    void* window, char* class_name, std::int32_t capacity) noexcept {
  const auto child = child_index(word(window));
  const bool button = child >= 0 &&
      (((*current)["class_mask"] >> child) & 1U) != 0U;
  const char* source = button ? "BUTTON" : "STATIC";
  std::size_t count = std::strlen(source);
  if (count >= static_cast<std::size_t>(capacity)) count = capacity - 1U;
  std::memcpy(class_name, source, count);
  class_name[count] = '\0';
  events += "class:" + hex32(word(window)) + ':' +
            hex_bytes(reinterpret_cast<const std::uint8_t*>(class_name),
                      count) + ';';
  return static_cast<std::int32_t>(count);
}

inline std::int32_t __cdecl compare_class_name(const char* left,
                                                const char* right) noexcept {
  return caocao::native::compare_case_insensitive_481750(
      reinterpret_cast<const std::uint8_t*>(left),
      reinterpret_cast<const std::uint8_t*>(right), nullptr);
}

inline void* __stdcall set_focus(void* window) noexcept {
  events += "focus:" + hex32(word(window)) + ';';
  return nullptr;
}

inline void* __stdcall get_parent(void* window) noexcept {
  events += "parent:" + hex32(word(window)) + ':' + hex32(kParent) + ';';
  return pointer(kParent);
}

inline void __cdecl center_window(void* window, void* anchor) noexcept {
  events += "center:" + hex32(word(window)) + ':' + hex32(word(anchor)) + ';';
}

inline caocao::native::RichEditModalLayoutDependencies test_dependencies() {
  return {&get_dc, &get_device_caps, &mul_div, &create_font, &select_object,
          &get_text_extent, &delete_object, &release_dc, &get_dlg_item,
          &get_window_rectangle, &screen_to_client, &set_window_position,
          &get_window_long, &set_window_long, &set_window_text,
          &get_client_rectangle, &get_window, &get_class_name,
          &compare_class_name, &set_focus, &get_parent, &center_window};
}

inline std::string run(const Vector& vector) {
  events.clear();
  current = &vector;
  extent_index = 0;
  text_storage = decode_hex(vector.text_hex, true);
  caption_storage = vector.caption_hex.empty() || vector.caption_hex == "none"
      ? std::vector<std::uint8_t>{}
      : decode_hex(vector.caption_hex, true);

  alignas(8) std::array<std::uint8_t, 0x20> receiver{};
  const auto text = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text_storage.data()));
  const auto caption = caption_storage.empty() ? 0U : static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(caption_storage.data()));
  std::memcpy(receiver.data() + 0x04U, &kWindow, sizeof(kWindow));
  const auto style = vector["style"];
  std::memcpy(receiver.data() + 0x0cU, &style, sizeof(style));
  std::memcpy(receiver.data() + 0x10U, &text, sizeof(text));
  std::memcpy(receiver.data() + 0x14U, &caption, sizeof(caption));

  using namespace caocao::native;
  reset_rich_edit_modal_layout_dependencies();
  rich_edit_modal_layout_dependencies() = test_dependencies();
  layout_rich_edit_modal_46f335(receiver.data(), nullptr);
  reset_rich_edit_modal_layout_dependencies();
  current = nullptr;
  return "name=" + vector.name + " events=" + events;
}

}  // namespace detail

using ::rich_edit_modal_layout_test_support::hex32;
using ::rich_edit_modal_layout_test_support::load_vectors;
using detail::run;

}  // namespace rich_edit_modal_layout_test_support
