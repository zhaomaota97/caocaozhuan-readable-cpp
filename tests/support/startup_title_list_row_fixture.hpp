#pragma once

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/title_list_row.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <sstream>
#include <string>
#include <vector>

namespace startup_title_list_row_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation{0};
  std::uint32_t x{0};
  std::uint32_t y{0};
  std::uint32_t width{0};
  std::vector<std::uint8_t> text;
  std::uint8_t action{0};
  std::uint8_t flags{0};
  std::uint8_t state{0};
  std::vector<std::uint8_t> defaults;
  std::vector<std::uint32_t> actions;
  std::vector<std::uint32_t> states;
  std::vector<std::uint32_t> samples;
  std::vector<std::uint32_t> codes;
  std::uint32_t row_step{0};
  std::uint32_t fixed_origin{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  if (text == "-" || text.empty()) return {};
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index < text.size(); index += 2) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return result;
}

inline std::vector<std::uint32_t> parse_values(const std::string& text) {
  if (text == "-" || text.empty()) return {};
  std::vector<std::uint32_t> result;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(',', start);
    result.push_back(parse_hex(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start)));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_bytes(field(line, 5)),
        static_cast<std::uint8_t>(parse_hex(field(line, 6))),
        static_cast<std::uint8_t>(parse_hex(field(line, 7))),
        static_cast<std::uint8_t>(parse_hex(field(line, 8))),
        parse_bytes(field(line, 9)), parse_values(field(line, 10)),
        parse_values(field(line, 11)), parse_values(field(line, 12)),
        parse_values(field(line, 13)), parse_hex(field(line, 14)),
        parse_hex(field(line, 15))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::vector<std::uint8_t>& bytes) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : bytes) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string trace;

inline void append(const char* name, std::initializer_list<std::uint32_t> args) {
  trace += name;
  for (const auto value : args) trace += ':' + hex32(value);
  trace += ';';
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  return caocao::native::string_length_47fc5a(text);
}
inline void __cdecl set_state(std::uint8_t value) noexcept {
  append("state", {value});
}
inline void __cdecl set_color(std::uint8_t value) noexcept {
  append("color", {value});
}
inline void __cdecl set_tail(std::uint8_t value) noexcept {
  append("tail", {value});
}
inline void __cdecl select_surface(std::int32_t surface) noexcept {
  append("select", {static_cast<std::uint32_t>(surface)});
}
inline void __cdecl frame_begin() noexcept { append("frame+", {}); }
inline void __cdecl frame_end() noexcept { append("frame-", {}); }
inline void __cdecl configure(std::uint32_t first, std::uint32_t second,
                              std::uint32_t third) noexcept {
  append("cfg", {first, second, third});
}
inline void __cdecl rectangle(std::int32_t first, std::int32_t second,
                              std::int32_t third, std::int32_t fourth,
                              std::int32_t fifth) noexcept {
  append("rect", {static_cast<std::uint32_t>(first),
                  static_cast<std::uint32_t>(second),
                  static_cast<std::uint32_t>(third),
                  static_cast<std::uint32_t>(fourth),
                  static_cast<std::uint32_t>(fifth)});
}
inline void __cdecl move(std::uint32_t x, std::uint32_t y) noexcept {
  append("move", {x, y});
}
inline std::string current_text;
inline void __cdecl formatted(const void*, std::uint32_t format,
                              const char*) noexcept {
  append("format", {format});
  trace += "text:" + current_text + ';';
}

inline const void* current_list = nullptr;
inline std::vector<std::uint32_t> current_actions;
inline std::vector<std::uint32_t> current_states;
inline std::vector<std::uint32_t> current_samples;
inline std::vector<std::uint32_t> current_codes;
inline std::size_t poll_count = 0;
inline std::size_t code_count = 0;
inline std::size_t state_count = 0;

inline std::size_t row_index(const void* row) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(row);
  const auto base = reinterpret_cast<std::uintptr_t>(current_list);
  return address >= base + 8U ? (address - base - 8U) / 0x18U : 0U;
}

inline std::string text_at(std::uint32_t address) noexcept {
  if (address == 0U) return {};
  const auto* text = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(address));
  std::vector<std::uint8_t> bytes;
  for (std::size_t index = 0; text[index] != '\0'; ++index) {
    bytes.push_back(static_cast<std::uint8_t>(text[index]));
  }
  return hex_bytes(bytes);
}

inline void __cdecl initialize_row(
    void* row, std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t text, std::uint8_t action,
    std::uint8_t flags) noexcept {
  auto& record = *static_cast<caocao::native::TitleListRowRecord*>(row);
  record.x = static_cast<std::uint32_t>(x) << 3U;
  record.y = static_cast<std::uint32_t>(y);
  record.width = width << 3U;
  record.height = height;
  record.text = text;
  record.action = action;
  record.flags = flags;
  append("init", {static_cast<std::uint32_t>(record.x), record.y, record.width,
                  record.height, action, flags});
  trace += "text:" + text_at(text) + ';';
}

inline void __fastcall render_row(void* row_object, void*) noexcept {
  const auto& row =
      *static_cast<const caocao::native::TitleListRowRecord*>(row_object);
  append("render-row", {row.x, row.y, row.width, row.height, row.action,
                        row.flags, row.state});
  trace += "text:" + text_at(row.text) + ';';
}

inline std::uint8_t __fastcall interact_row(void* row, void*) noexcept {
  const auto index = row_index(row);
  const auto result = index < current_actions.size()
                          ? static_cast<std::uint8_t>(current_actions[index])
                          : 0xFFU;
  append("interact", {static_cast<std::uint32_t>(index), result});
  return result;
}

inline std::uint8_t __fastcall row_state(const void* row, void*) noexcept {
  const auto index = row_index(row);
  const auto result = index < current_states.size()
                          ? static_cast<std::uint8_t>(current_states[index])
                          : 0U;
  append("row-state", {static_cast<std::uint32_t>(index), result});
  return result;
}

inline void __fastcall poll_cursor(void*, void*) noexcept {
  append("poll", {static_cast<std::uint32_t>(poll_count)});
  ++poll_count;
}

inline std::uint32_t sample_component(std::size_t index,
                                      std::size_t component) noexcept {
  const auto position = index * 2U + component;
  return position < current_samples.size() ? current_samples[position] : 0U;
}

inline std::uint32_t __cdecl cursor_x(const void*) noexcept {
  return sample_component(poll_count == 0U ? 0U : poll_count - 1U, 0U);
}

inline std::uint32_t __cdecl cursor_y(const void*) noexcept {
  return sample_component(poll_count == 0U ? 0U : poll_count - 1U, 1U);
}

inline std::uint32_t __fastcall interaction_code(void*, void*) noexcept {
  const auto result = code_count < current_codes.size()
                          ? current_codes[code_count]
                          : 0U;
  append("code", {result});
  ++code_count;
  return result;
}

inline void __fastcall show_cursor(void*) noexcept { append("show", {}); }
inline void __cdecl play_sound(std::int32_t sound,
                               std::int32_t restart) noexcept {
  append("sound", {static_cast<std::uint32_t>(sound),
                   static_cast<std::uint32_t>(restart)});
}
inline std::uint8_t* __cdecl overlay() noexcept { return nullptr; }
inline void __cdecl capture(std::int32_t x, std::int32_t y,
                            std::uint32_t width, std::int32_t height,
                            std::uint8_t* bitmap) noexcept {
  append("capture", {static_cast<std::uint32_t>(x),
                     static_cast<std::uint32_t>(y), width,
                     static_cast<std::uint32_t>(height),
                     bitmap == nullptr ? 0U : 1U});
}
inline void __cdecl bitmap(std::int32_t x, std::int32_t y,
                           std::uint32_t width, std::int32_t height,
                           const std::uint8_t* source) noexcept {
  append("bitmap", {static_cast<std::uint32_t>(x),
                    static_cast<std::uint32_t>(y), width,
                    static_cast<std::uint32_t>(height),
                    source == nullptr ? 0U : 1U});
}
inline void __cdecl wait_end() noexcept { append("wait-end", {}); }
inline void __cdecl start_delay(std::int32_t amount) noexcept {
  append("delay", {static_cast<std::uint32_t>(amount)});
}
inline void __cdecl wait_delay() noexcept { append("wait-delay", {}); }

inline std::array<std::uint8_t, 0x134> make_list(
    const Vector& vector, std::vector<std::vector<char>>& storage,
    std::vector<const char*>& pointers) {
  std::array<std::uint8_t, 0x134> list{};
  list[0] = vector.flags;
  list[1] = vector.state;

  storage.clear();
  pointers.clear();
  std::size_t start = 0;
  while (start < vector.text.size()) {
    std::size_t end = start;
    while (end < vector.text.size() && vector.text[end] != 0U) ++end;
    storage.emplace_back(
        reinterpret_cast<const char*>(vector.text.data() + start),
        reinterpret_cast<const char*>(vector.text.data() + end));
    storage.back().push_back('\0');
    if (end == vector.text.size()) break;
    start = end + 1U;
  }
  for (const auto& text : storage) pointers.push_back(text.data());
  const auto table = reinterpret_cast<std::uint32_t>(pointers.data());
  std::memcpy(list.data() + 4, &table, sizeof(table));
  const auto count = std::min<std::size_t>(vector.defaults.size(), 12U);
  std::copy_n(vector.defaults.begin(), count, list.begin() + 0x128);
  return list;
}

inline caocao::native::TitleListRowRecord make_row(
    const Vector& vector, std::vector<std::uint8_t>& text) {
  text = vector.text;
  text.push_back(0);
  caocao::native::TitleListRowRecord row{};
  row.x = vector.x;
  row.y = vector.y;
  row.width = vector.width;
  row.height = 0x13U;
  row.text = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text.data()));
  row.action = vector.action;
  row.flags = vector.flags;
  row.state = vector.state;
  return row;
}

inline std::string run_render(const Vector& vector) {
  using namespace caocao::native;
  std::vector<std::uint8_t> text;
  auto row = make_row(vector, text);
  current_text = hex_bytes(vector.text);
  trace.clear();
  auto& hooks = title_list_row_render_dependencies();
  hooks = {
      &string_length, &set_state, &set_color, &set_tail, &select_surface,
      &frame_begin, &configure, &rectangle, &move, &formatted, &frame_end,
  };
  render_title_list_row_473c61(&row, nullptr);
  reset_title_list_row_render_dependencies();
  return trace + "state-field:" + hex32(row.state);
}

inline std::string run_draw_rows(const Vector& vector) {
  using namespace caocao::native;
  std::vector<std::vector<char>> storage;
  std::vector<const char*> pointers;
  auto list = make_list(vector, storage, pointers);
  current_list = list.data();
  trace.clear();
  auto& hooks = title_list_row_sequence_dependencies();
  hooks = {&frame_begin, &initialize_row, &render_row, &frame_end};
  draw_title_list_rows_4740e5(
      list.data(), nullptr, static_cast<std::int32_t>(vector.x),
      static_cast<std::int32_t>(vector.y), vector.row_step,
      static_cast<std::uint8_t>(vector.fixed_origin));
  reset_title_list_row_sequence_dependencies();
  current_list = nullptr;
  return trace;
}

inline std::string run_process_rows(const Vector& vector) {
  using namespace caocao::native;
  std::vector<std::vector<char>> storage;
  std::vector<const char*> pointers;
  auto list = make_list(vector, storage, pointers);
  current_list = list.data();
  current_actions = vector.actions;
  trace.clear();
  auto& hooks = title_list_row_interaction_dependencies();
  hooks = {&interact_row};
  const auto result = process_title_list_rows_4741df(list.data(), nullptr);
  reset_title_list_row_interaction_dependencies();
  current_list = nullptr;
  return trace + "result:" + hex32(result);
}

inline std::string run_has_state(const Vector& vector) {
  using namespace caocao::native;
  std::vector<std::vector<char>> storage;
  std::vector<const char*> pointers;
  auto list = make_list(vector, storage, pointers);
  current_list = list.data();
  current_states = vector.states;
  trace.clear();
  auto& hooks = title_list_row_state_dependencies();
  hooks = {&row_state};
  const auto result = title_list_has_row_state_474237(list.data(), nullptr);
  reset_title_list_row_state_dependencies();
  current_list = nullptr;
  return trace + "result:" + hex32(result);
}

inline std::string run_interaction(const Vector& vector) {
  using namespace caocao::native;
  std::vector<std::uint8_t> text;
  auto row = make_row(vector, text);
  current_list = nullptr;
  current_samples = vector.samples;
  current_codes = vector.codes;
  poll_count = 0;
  code_count = 0;
  trace.clear();
  auto& hooks = title_list_row_pointer_dependencies();
  hooks = {
      &poll_cursor, &interaction_code, &cursor_x, &cursor_y, &show_cursor,
      &play_sound, &frame_begin, &overlay, &capture, &configure,
      &rectangle, &bitmap, &wait_end, &start_delay, &wait_delay, &render_row,
      &frame_end,
  };
  const auto result = process_title_row_interaction_473e33(&row, nullptr);
  reset_title_list_row_pointer_dependencies();
  return trace + "result:" + hex32(result) + "state-field:" + hex32(row.state);
}

inline std::string run(const Vector& vector) {
  switch (vector.operation) {
    case 0x00473C61U: return run_render(vector);
    case 0x004740E5U: return run_draw_rows(vector);
    case 0x004741DFU: return run_process_rows(vector);
    case 0x00474237U: return run_has_state(vector);
    case 0x00473E33U: return run_interaction(vector);
    default: return {};
  }
}

}  // namespace startup_title_list_row_test_support
