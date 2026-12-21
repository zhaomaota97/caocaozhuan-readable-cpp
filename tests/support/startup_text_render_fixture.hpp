#pragma once

#include <caocao/native/startup_text_render.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_text_render_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t rect_left = 0;
  std::uint32_t rect_top = 0;
  std::uint32_t rect_right = 0;
  std::uint32_t rect_bottom = 0;
  std::uint32_t half_width = 0;
  std::uint32_t height = 0;
  std::uint32_t center_horizontal = 0;
  std::uint32_t top_left = 0;
  std::uint32_t length = 0;
  std::uint32_t text_length = 0;
  std::uint32_t size_width = 0;
  std::uint32_t size_height = 0;
  std::uint32_t allocate_ok = 0;
  std::uint32_t dib_ok = 0;
  std::uint32_t heap_retry = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::array<std::uint8_t, 0x30> bitmap_info{};
  std::array<std::uint8_t, 0x400> bits{};
  char text[2] = {'T', '\0'};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::hex;
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 16U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), parse_word(fields[10]), parse_word(fields[11]),
        parse_word(fields[12]), parse_word(fields[13]), parse_word(fields[14]),
        parse_word(fields[15]),
    });
  }
  return vectors;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* fixed_pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline const char* pointer_label(const void* pointer) {
  if (pointer == context().text) return "user";
  if (pointer == context().bitmap_info.data()) return "info";
  if (pointer == context().bits.data()) return "bits";
  switch (pointer_value(pointer)) {
    case 0x11111111U: return "screen-dc";
    case 0x22222222U: return "compatible-dc";
    case 0x33333333U: return "font";
    case 0x44444444U: return "old-font";
    case 0x55555555U: return "dib";
    case 0x66666666U: return "bits";
    case 0x0048B6CCU: return "gb2312";
    case 0x00486EF0U: return "allocation-format";
    case 0U: return "null";
    default: return "other";
  }
}

inline void log(
    const char* name, const std::vector<std::uint32_t>& values = {}) {
  auto& current = context();
  current.trace += name;
  for (const auto value : values) {
    current.trace.push_back(':');
    current.trace += hex32(value);
  }
  current.trace.push_back(';');
}

inline void log_pointer(const char* name, const void* pointer) {
  context().trace += name;
  context().trace.push_back(':');
  context().trace += pointer_label(pointer);
  context().trace.push_back(';');
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  log("string-length");
  context().trace += ':';
  context().trace += pointer_value(text) == pointer_value(context().text)
                          ? "user"
                          : "other";
  context().trace += ':';
  context().trace += hex32(context().vector->text_length);
  context().trace.push_back(';');
  return context().vector->text_length;
}

inline void* __stdcall get_dc(void*) noexcept {
  log("get-dc");
  return fixed_pointer(0x11111111U);
}

inline void* __stdcall create_compatible_dc(void* device_context) noexcept {
  log_pointer("create-compatible-dc", device_context);
  return fixed_pointer(0x22222222U);
}

inline void* __stdcall create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  auto& current = context();
  current.trace += "create-font:";
  current.trace += hex32(std::bit_cast<std::uint32_t>(height));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(width));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(escapement));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(orientation));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(weight));
  for (const auto value : {italic, underline, strike_out, character_set,
                           output_precision, clip_precision, quality,
                           pitch_and_family}) {
    current.trace.push_back(':');
    current.trace += hex32(value);
  }
  current.trace.push_back(':');
  current.trace += pointer_label(face_name);
  current.trace.push_back(';');
  return fixed_pointer(0x33333333U);
}

inline void* __stdcall select_object(
    void* device_context, void* object) noexcept {
  auto& current = context();
  current.trace += "select:";
  current.trace += pointer_label(device_context);
  current.trace.push_back(':');
  current.trace += pointer_label(object);
  current.trace.push_back(';');
  return fixed_pointer(0x44444444U);
}

inline std::int32_t __stdcall get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    StartupTextSize* size) noexcept {
  auto& current = context();
  current.trace += "extent:";
  current.trace += pointer_label(device_context);
  current.trace.push_back(':');
  current.trace += pointer_label(text);
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(count));
  current.trace.push_back(';');
  size->width = std::bit_cast<std::int32_t>(current.vector->size_width);
  size->height = std::bit_cast<std::int32_t>(current.vector->size_height);
  return 1;
}

inline std::uint32_t __cdecl swap_heap_retry(std::uint32_t value) noexcept {
  const auto result = context().vector->heap_retry;
  auto& current = context();
  current.trace += "heap-swap:";
  current.trace += hex32(value);
  current.trace.push_back(':');
  current.trace += hex32(result);
  current.trace.push_back(';');
  return result;
}

inline void* __cdecl allocate(std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "allocate:";
  current.trace += hex32(size);
  current.trace.push_back(':');
  if (current.vector->allocate_ok == 0U) {
    current.trace += "null;";
    return nullptr;
  }
  current.trace += "info;";
  return current.bitmap_info.data();
}

inline void __cdecl free_block(void* block) noexcept {
  auto& current = context();
  current.trace += "free:";
  current.trace += pointer_label(block);
  current.trace.push_back(':');
  current.trace += hex_bytes(current.bitmap_info.data(),
                             current.bitmap_info.size());
  current.trace.push_back(';');
}

inline void* __stdcall create_dib(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  auto& current = context();
  current.trace += "create-dib:";
  current.trace += pointer_label(device_context);
  current.trace.push_back(':');
  current.trace += hex_bytes(static_cast<const std::uint8_t*>(bitmap_info),
                             current.bitmap_info.size());
  current.trace.push_back(':');
  current.trace += hex32(usage);
  current.trace.push_back(':');
  current.trace += hex32(pointer_value(section));
  current.trace.push_back(':');
  current.trace += hex32(offset);
  current.trace.push_back(':');
  if (current.vector->dib_ok == 0U) {
    current.trace += "null;";
    return nullptr;
  }
  current.trace += "dib;";
  *bits = current.bits.data();
  return fixed_pointer(0x55555555U);
}

inline std::uint32_t __stdcall set_bk_color(
    void* device_context, std::uint32_t color) noexcept {
  auto& current = context();
  current.trace += "set-bk:";
  current.trace += pointer_label(device_context);
  current.trace.push_back(':');
  current.trace += hex32(color);
  current.trace.push_back(';');
  return 1;
}

inline std::uint32_t __stdcall set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  auto& current = context();
  current.trace += "set-text:";
  current.trace += pointer_label(device_context);
  current.trace.push_back(':');
  current.trace += hex32(color);
  current.trace.push_back(';');
  return 0;
}

inline std::int32_t __stdcall text_out(
    void* device_context, std::int32_t x, std::int32_t y,
    const char* text, std::int32_t count) noexcept {
  auto& current = context();
  current.trace += "text-out:";
  current.trace += pointer_label(device_context);
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(x));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(y));
  current.trace.push_back(':');
  current.trace += pointer_label(text);
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(count));
  current.trace.push_back(';');
  return 1;
}

inline void __cdecl reverse_rows(
    std::uint8_t* bytes, std::uint32_t width, std::uint32_t rows) noexcept {
  auto& current = context();
  current.trace += "reverse:";
  current.trace += pointer_label(bytes);
  current.trace.push_back(':');
  current.trace += hex32(width);
  current.trace.push_back(':');
  current.trace += hex32(rows);
  current.trace.push_back(';');
}

inline void __cdecl draw_masked(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  auto& current = context();
  const auto count = (width / 8U) * std::bit_cast<std::uint32_t>(height);
  std::uint32_t sum = 0;
  for (std::uint32_t index = 0; index < count; ++index) {
    sum += bitmap[index];
  }
  current.trace += "masked:";
  current.trace += hex32(std::bit_cast<std::uint32_t>(x));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(y));
  current.trace.push_back(':');
  current.trace += hex32(width);
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(height));
  current.trace.push_back(':');
  current.trace += pointer_label(bitmap);
  current.trace.push_back(':');
  current.trace += hex32(sum);
  current.trace.push_back(';');
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  log_pointer("delete-object", object);
  return 1;
}

inline std::int32_t __stdcall delete_dc(void* device_context) noexcept {
  log_pointer("delete-dc", device_context);
  return 1;
}

inline std::int32_t __stdcall release_dc(
    void* window, void* device_context) noexcept {
  (void)window;
  log_pointer("release-dc", device_context);
  return 1;
}

inline void __cdecl allocation_error(const char* format) noexcept {
  log_pointer("allocation-error", format);
}

inline void install_dependencies() {
  startup_text_render_dependencies() = {
      &string_length,
      &get_dc,
      &create_compatible_dc,
      &create_font,
      &select_object,
      &get_text_extent,
      &swap_heap_retry,
      &allocate,
      &free_block,
      &create_dib,
      &set_bk_color,
      &set_text_color,
      &text_out,
      &reverse_rows,
      &draw_masked,
      &delete_object,
      &delete_dc,
      &release_dc,
      &allocation_error,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.bitmap_info.fill(0x5AU);
  current.bits.fill(0xA5U);
  current.text[0] = 'T';
  current.text[1] = '\0';
  install_dependencies();

  const std::int32_t rectangle[4] = {
      std::bit_cast<std::int32_t>(vector.rect_left),
      std::bit_cast<std::int32_t>(vector.rect_top),
      std::bit_cast<std::int32_t>(vector.rect_right),
      std::bit_cast<std::int32_t>(vector.rect_bottom),
  };
  draw_splash_text_41e9b4(
      rectangle, std::bit_cast<std::int32_t>(vector.half_width),
      std::bit_cast<std::int32_t>(vector.height), current.text,
      vector.center_horizontal, vector.top_left, vector.length);

  reset_startup_text_render_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace startup_text_render_test_support
