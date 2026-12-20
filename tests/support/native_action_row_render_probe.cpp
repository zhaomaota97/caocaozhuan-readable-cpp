#include <caocao/native/action_row_render.hpp>
#include <caocao/native/action_text_render.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  bool selected = false;
  std::uint32_t unit_index = 0;
  std::uint32_t identity = 0;
  std::uint16_t record_identity = 0;
  std::uint32_t threshold_result = 0;
  std::uint8_t flag_result = 0;
  std::uint8_t experience = 0;
  std::uint32_t style_seed = 0;
  std::uint32_t width_seed = 0;
  std::uint32_t action_score_seed = 0;
  std::uint32_t action_stat_seed = 0;
  std::uint32_t unit_stat_seed = 0;
  std::uint32_t hp = 0;
  std::uint32_t mp = 0;
  std::uint32_t special_window = 0;
  std::int32_t left = 0;
  std::int32_t top = 0;
  std::int32_t right = 0;
  std::int32_t bottom = 0;
};

std::vector<Vector> vectors;
Vector* current = nullptr;
std::string events;
std::uint32_t active_text_color = 0;
const char* class_source = "Caval";
std::uint32_t last_class = 0;

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

std::string hex_text(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  while (*text != '\0') {
    stream << std::setw(2)
           << static_cast<unsigned>(static_cast<unsigned char>(*text++));
  }
  return stream.str();
}

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

std::int32_t signed_number(const std::string& text) {
  return std::bit_cast<std::int32_t>(number(text));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-row vectors");
  std::string line;
  std::getline(stream, line);
  if (line !=
      "case\tselected\tunit_index\tidentity\trecord_identity\t"
      "threshold_result\tflag_result\texperience\tstyle_seed\twidth_seed\t"
      "action_score_seed\taction_stat_seed\tunit_stat_seed\thp\tmp\t"
      "special_window\tleft\ttop\tright\tbottom") {
    throw std::runtime_error("bad action-row vector header");
  }
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 20U) throw std::runtime_error("bad action-row row");
    Vector vector;
    vector.name = fields[0];
    vector.selected = number(fields[1]) != 0U;
    vector.unit_index = number(fields[2]);
    vector.identity = number(fields[3]);
    vector.record_identity = static_cast<std::uint16_t>(number(fields[4]));
    vector.threshold_result = number(fields[5]);
    vector.flag_result = static_cast<std::uint8_t>(number(fields[6]));
    vector.experience = static_cast<std::uint8_t>(number(fields[7]));
    vector.style_seed = number(fields[8]);
    vector.width_seed = number(fields[9]);
    vector.action_score_seed = number(fields[10]);
    vector.action_stat_seed = number(fields[11]);
    vector.unit_stat_seed = number(fields[12]);
    vector.hp = number(fields[13]);
    vector.mp = number(fields[14]);
    vector.special_window = number(fields[15]);
    vector.left = signed_number(fields[16]);
    vector.top = signed_number(fields[17]);
    vector.right = signed_number(fields[18]);
    vector.bottom = signed_number(fields[19]);
    result.push_back(vector);
  }
  return result;
}

std::uint32_t width_for(std::uint32_t column) {
  return current->width_seed + column * 5U;
}

std::uint32_t style_for(std::uint32_t column) {
  return (current->style_seed >> ((column * 2U) & 31U)) & 3U;
}

std::uint8_t attribute_for(std::uint32_t column) {
  constexpr std::array<std::uint8_t, 5> values{2, 3, 4, 1, 5};
  return values[(column - 6U) % values.size()];
}

std::uint32_t __fastcall query_identity(
    void*, void*, std::int32_t action_index) noexcept {
  events += "q:" + hex32(static_cast<std::uint32_t>(action_index)) + '/';
  return current->identity;
}

std::uint8_t __fastcall find_unit(const void*, void*) noexcept {
  events += "f:" + hex32(current->unit_index) + '/';
  return static_cast<std::uint8_t>(current->unit_index);
}

void __fastcall prepare_row(void*, void*, void*) noexcept {
  events += "p/";
}

std::uint8_t __fastcall record_byte(
    const void*, void*, std::uint32_t field) noexcept {
  events += "b:" + hex32(field) + '/';
  if (field == 0x2bU) {
    last_class = 3U;
    return 3;
  }
  if (field == 0x2cU) return 12;
  if (field == 0x2dU) return current->experience;
  return 0;
}

std::uint8_t __fastcall record_flag(
    const void*, void*, std::uint32_t mask) noexcept {
  events += "g:" + hex32(mask) + '/';
  return current->flag_result;
}

std::uint16_t __fastcall record_identity(const void*, void*) noexcept {
  events += "i:" + hex32(current->record_identity) + '/';
  return current->record_identity;
}

const void* __cdecl unit_record(std::uint32_t) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(0x5000U));
}

std::uint32_t __fastcall unit_value(
    const void*, void*, std::uint32_t field) noexcept {
  events += "v:" + hex32(field) + '/';
  return field == 4U ? current->hp : current->mp;
}

std::uint32_t __fastcall action_score(
    const void*, void*, std::uint32_t column) noexcept {
  events += "s:" + hex32(column) + '/';
  return current->action_score_seed + (column - 4U) * 3U;
}

std::uint8_t __fastcall unit_attribute(
    const void*, void*, std::uint32_t column) noexcept {
  events += "h:" + hex32(column) + '/';
  return attribute_for(column);
}

std::uint32_t __fastcall unit_stat(
    const void*, void*, std::uint32_t column) noexcept {
  events += "u:" + hex32(column) + '/';
  return current->unit_stat_seed + column;
}

std::uint32_t __fastcall action_stat(
    const void*, void*, std::uint32_t column) noexcept {
  events += "a:" + hex32(column) + '/';
  return current->action_stat_seed + column;
}

std::uint8_t* __fastcall copy_nondigit_name(void*, void*) noexcept {
  events += "n/";
  return reinterpret_cast<std::uint8_t*>(const_cast<char*>("Hero"));
}

const char* __cdecl class_text(std::uint32_t index) noexcept {
  events += "c:" + hex32(index) + '/';
  return class_source;
}

std::uint32_t __cdecl threshold(
    std::uint32_t value, std::uint32_t limit) noexcept {
  events += "t:" + hex32(value) + ':' + hex32(limit) + '/';
  return current->threshold_result;
}

char* __cdecl copy_string(char* output, const char* source) noexcept {
  return caocao::native::string_copy_47fc7d(output, source);
}

std::uint8_t* __cdecl copy_fixed_string(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  events += "x/";
  return caocao::native::copy_c_string_481190(output, source);
}

std::uint32_t __stdcall set_text_color(
    void*, std::uint32_t color) noexcept {
  events += "z:" + hex32(color) + '/';
  const auto previous = active_text_color;
  active_text_color = color;
  return previous;
}

std::intptr_t __stdcall send_message(
    void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (message == 0x102cU) {
    events += "m:102c:" + hex32(static_cast<std::uint32_t>(wparam)) + '/';
    return current->selected ? 2 : 1;
  }
  if (message == 0x1019U) {
    auto* const style = reinterpret_cast<std::uint32_t*>(lparam);
    style[1] = style_for(static_cast<std::uint32_t>(wparam));
    events += "m:1019:" + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
        hex32(style[0]) + ':' + hex32(style[1]) + '/';
    return 1;
  }
  if (message == 0x101dU) {
    events += "m:101d:" + hex32(static_cast<std::uint32_t>(wparam)) + '/';
    return static_cast<std::intptr_t>(
        width_for(static_cast<std::uint32_t>(wparam)));
  }
  std::abort();
}

std::uint32_t __fastcall global_mode(const void*, void*) noexcept {
  return 1;
}

std::uint32_t __stdcall get_text_color(void*) noexcept {
  return active_text_color;
}

std::uint32_t __fastcall virtual_query(void*, void*, std::uint32_t) noexcept {
  std::abort();
}

void __cdecl draw_text(
    void*, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags, std::uint32_t text_color,
    std::uint32_t shadow_color, void*) noexcept {
  if (count != -1) std::abort();
  events += "d:" + hex_text(text) + ':' + hex32(flags) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->left)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ':' +
      hex32(text_color) + ':' + hex32(shadow_color) + '/';
}

std::string run(Vector& vector) {
  current = &vector;
  events.clear();
  active_text_color = 0x00112233U;
  last_class = 0;

  alignas(4) std::array<std::uint8_t, 0x2c> row{};
  alignas(4) std::array<std::uint8_t, 0x60> object{};
  alignas(4) std::array<std::uint8_t, 0x20> vtable{};
  constexpr std::array<std::uint32_t, 11> columns{
      0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  const auto prepare_address = reinterpret_cast<std::uintptr_t>(&prepare_row);
  std::memcpy(vtable.data() + 0x18U, &prepare_address, sizeof(prepare_address));
  const auto vtable_address = reinterpret_cast<std::uintptr_t>(vtable.data());
  const auto window = static_cast<std::uintptr_t>(0x7000U);
  const auto device_context = static_cast<std::uintptr_t>(0x6000U);
  const auto column_address = reinterpret_cast<std::uintptr_t>(columns.data());
  const auto action_index = static_cast<std::int32_t>(9);
  std::memcpy(object.data(), &vtable_address, sizeof(vtable_address));
  std::memcpy(object.data() + 0x10U, &window, sizeof(window));
  object[0x14] = 11;
  std::memcpy(object.data() + 0x18U, &column_address, sizeof(column_address));
  std::memcpy(object.data() + 0x3cU, &vector.special_window,
              sizeof(vector.special_window));

  std::memcpy(row.data() + 0x08U, &action_index, sizeof(action_index));
  std::memcpy(row.data() + 0x18U, &device_context, sizeof(device_context));
  std::memcpy(row.data() + 0x1cU, &vector.left, sizeof(vector.left));
  std::memcpy(row.data() + 0x20U, &vector.top, sizeof(vector.top));
  std::memcpy(row.data() + 0x24U, &vector.right, sizeof(vector.right));
  std::memcpy(row.data() + 0x28U, &vector.bottom, sizeof(vector.bottom));

  caocao::native::render_action_row_47a64f(
      object.data(), nullptr, row.data());
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  auto& row_hooks = caocao::native::action_row_render_dependencies();
  row_hooks.query_identity = &query_identity;
  row_hooks.find_unit = &find_unit;
  row_hooks.prepare_row = &prepare_row;
  row_hooks.record_byte = &record_byte;
  row_hooks.record_flag = &record_flag;
  row_hooks.record_identity = &record_identity;
  row_hooks.unit_record = &unit_record;
  row_hooks.unit_value = &unit_value;
  row_hooks.action_score = &action_score;
  row_hooks.unit_attribute = &unit_attribute;
  row_hooks.unit_stat = &unit_stat;
  row_hooks.action_stat = &action_stat;
  row_hooks.copy_nondigit_name = &copy_nondigit_name;
  row_hooks.class_text = &class_text;
  row_hooks.threshold = &threshold;
  row_hooks.copy_string = &copy_string;
  row_hooks.copy_fixed_string = &copy_fixed_string;
  row_hooks.set_text_color = &set_text_color;

  auto& text_hooks = caocao::native::action_text_render_dependencies();
  text_hooks.global_mode_is_one = &global_mode;
  text_hooks.get_text_color = &get_text_color;
  text_hooks.virtual_query = &virtual_query;
  text_hooks.draw_text = &draw_text;
  const auto previous_send = caocao::native::get_send_message_entry();
  caocao::native::set_send_message_entry(&send_message);

  try {
    vectors = load_vectors(argv[1]);
    for (auto& vector : vectors) std::cout << run(vector) << '\n';
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    caocao::native::set_send_message_entry(previous_send);
    return 1;
  }

  caocao::native::set_send_message_entry(previous_send);
  caocao::native::reset_action_row_render_dependencies();
  caocao::native::reset_action_text_render_dependencies();
  return 0;
}
