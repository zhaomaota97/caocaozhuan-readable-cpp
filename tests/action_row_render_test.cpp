#include <caocao/native/action_row_render.hpp>

#include <caocao/native/action_text_render.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct DrawCall {
  std::string text;
  caocao::native::NativeTextRectangle rectangle{};
  std::uint32_t flags = 0;
  std::uint32_t text_color = 0;
  std::uint32_t shadow_color = 0;
};

struct Trace {
  std::uint32_t identity = 0x12340000U;
  std::uint8_t unit_index = 7;
  std::array<std::uint32_t, 11> widths{};
  std::array<std::uint32_t, 11> styles{};
  std::array<std::uint32_t, 11> action_scores{};
  std::array<std::uint32_t, 11> action_stats{};
  std::array<std::uint32_t, 11> unit_stats{};
  std::array<std::uint8_t, 11> unit_attributes{};
  std::uint32_t unit_value_hp = 0;
  std::uint32_t unit_value_mp = 0;
  std::uint8_t flag_result = 0;
  std::uint16_t record_identity = 0;
  std::uint32_t threshold_result = 0;
  std::uint8_t experience = 0;
  bool selected = false;
  std::uint32_t active_text_color = 0x00112233U;
  std::string events;
  std::vector<DrawCall> draws;
  std::uint32_t prepare_calls = 0;
};

Trace trace;
int checks = 0;

void expect(bool condition) {
  ++checks;
  if (!condition) {
    std::cerr << "failure " << checks << " events=" << trace.events << '\n';
    std::exit(checks);
  }
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << value;
  return stream.str();
}

std::uint32_t __fastcall query_identity(
    void*, void*, std::int32_t action_index) noexcept {
  trace.events += "query/" + std::to_string(action_index) + '/';
  return trace.identity;
}

std::uint8_t __fastcall find_unit(const void*, void*) noexcept {
  trace.events += "find/";
  return trace.unit_index;
}

void __fastcall prepare_row(void*, void*, void* row) noexcept {
  expect(row != nullptr);
  ++trace.prepare_calls;
  trace.events += "prepare/";
}

std::uint8_t __fastcall record_byte(
    const void*, void*, std::uint32_t field) noexcept {
  trace.events += "byte" + hex32(field) + '/';
  if (field == 0x2bU) return 3;
  if (field == 0x2cU) return 12;
  if (field == 0x2dU) return trace.experience;
  return 0;
}

std::uint8_t __fastcall record_flag(
    const void*, void*, std::uint32_t mask) noexcept {
  trace.events += "flag" + hex32(mask) + '/';
  return mask == 0x10U ? trace.flag_result : 0;
}

std::uint16_t __fastcall record_identity(const void*, void*) noexcept {
  trace.events += "identity/";
  return trace.record_identity;
}

const void* __cdecl unit_record(std::uint32_t index) noexcept {
  expect(index == trace.unit_index);
  trace.events += "unit/" + std::to_string(index) + '/';
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(0x5000U));
}

std::uint32_t __fastcall unit_value(
    const void*, void*, std::uint32_t field) noexcept {
  trace.events += "value" + hex32(field) + '/';
  return field == 4U ? trace.unit_value_hp : trace.unit_value_mp;
}

std::uint32_t __fastcall action_score(
    const void*, void*, std::uint32_t column) noexcept {
  trace.events += "score" + std::to_string(column) + '/';
  return trace.action_scores[column];
}

std::uint8_t __fastcall unit_attribute(
    const void*, void*, std::uint32_t column) noexcept {
  trace.events += "attr" + std::to_string(column) + '/';
  return trace.unit_attributes[column];
}

std::uint32_t __fastcall unit_stat(
    const void*, void*, std::uint32_t column) noexcept {
  trace.events += "ustat" + std::to_string(column) + '/';
  return trace.unit_stats[column];
}

std::uint32_t __fastcall action_stat(
    const void*, void*, std::uint32_t column) noexcept {
  trace.events += "astat" + std::to_string(column) + '/';
  return trace.action_stats[column];
}

std::uint8_t* __fastcall copy_nondigit_name(void*, void*) noexcept {
  trace.events += "name/";
  return reinterpret_cast<std::uint8_t*>(const_cast<char*>("Hero"));
}

const char* __cdecl class_text(std::uint32_t index) noexcept {
  trace.events += "class/" + std::to_string(index) + '/';
  return "Caval";
}

std::uint32_t __cdecl threshold(
    std::uint32_t value, std::uint32_t limit) noexcept {
  trace.events += "threshold/" + std::to_string(value) + '/' +
      std::to_string(limit) + '/';
  return trace.threshold_result;
}

char* __cdecl copy_string(char* output, const char* source) noexcept {
  return caocao::native::string_copy_47fc7d(output, source);
}

std::uint8_t* __cdecl copy_fixed_string(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  return caocao::native::copy_c_string_481190(output, source);
}

std::uint32_t __stdcall set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  expect(device_context == reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x6000U)));
  trace.events += "set/" + hex32(color) + '/';
  const auto previous = trace.active_text_color;
  trace.active_text_color = color;
  return previous;
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  expect(window == reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x7000U)));
  if (message == 0x102cU) {
    trace.events += "select/" + std::to_string(wparam) + '/';
    return trace.selected ? 2 : 1;
  }
  if (message == 0x1019U) {
    auto* const style = reinterpret_cast<std::uint32_t*>(lparam);
    expect(style[0] == 1U);
    style[1] = trace.styles[wparam];
    trace.events += "style/" + std::to_string(wparam) + '/';
    return 1;
  }
  if (message == 0x101dU) {
    trace.events += "width/" + std::to_string(wparam) + '/';
    return static_cast<std::intptr_t>(trace.widths[wparam]);
  }
  std::abort();
}

std::uint32_t __fastcall global_mode(const void*, void*) noexcept {
  return 1;
}

std::uint32_t __stdcall get_text_color(void*) noexcept {
  return trace.active_text_color;
}

std::uint32_t __fastcall virtual_query(
    void*, void*, std::uint32_t) noexcept {
  std::abort();
}

void __cdecl draw_text(
    void*, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags, std::uint32_t text_color,
    std::uint32_t shadow_color, void*) noexcept {
  expect(count == -1);
  trace.draws.push_back({text, *rectangle, flags, text_color, shadow_color});
}

caocao::native::SendMessageEntry install_hooks() {
  const auto previous_send_message =
      caocao::native::get_send_message_entry();
  auto& hooks = caocao::native::action_row_render_dependencies();
  hooks.query_identity = &query_identity;
  hooks.find_unit = &find_unit;
  hooks.prepare_row = &prepare_row;
  hooks.record_byte = &record_byte;
  hooks.record_flag = &record_flag;
  hooks.record_identity = &record_identity;
  hooks.unit_record = &unit_record;
  hooks.unit_value = &unit_value;
  hooks.action_score = &action_score;
  hooks.unit_attribute = &unit_attribute;
  hooks.unit_stat = &unit_stat;
  hooks.action_stat = &action_stat;
  hooks.copy_nondigit_name = &copy_nondigit_name;
  hooks.class_text = &class_text;
  hooks.threshold = &threshold;
  hooks.copy_string = &copy_string;
  hooks.copy_fixed_string = &copy_fixed_string;
  hooks.set_text_color = &set_text_color;

  auto& text_hooks = caocao::native::action_text_render_dependencies();
  text_hooks.global_mode_is_one = &global_mode;
  text_hooks.get_text_color = &get_text_color;
  text_hooks.virtual_query = &virtual_query;
  text_hooks.draw_text = &draw_text;
  caocao::native::set_send_message_entry(&send_message);
  return previous_send_message;
}

void reset_trace() {
  trace = {};
  trace.widths = {10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60};
  trace.styles = {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2};
  trace.action_scores = {0, 0, 0, 0, 500, 250, 66, 67, 68, 69, 70};
  trace.action_stats = {0, 0, 0, 0, 0, 0, 71, 72, 73, 74, 75};
  trace.unit_stats = {0, 0, 0, 0, 0, 0, 61, 62, 63, 64, 65};
  trace.unit_attributes = {0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3};
  trace.unit_value_hp = 45;
  trace.unit_value_mp = 21;
  trace.experience = 34;
  trace.active_text_color = 0x00112233U;
}

void run_row(std::uint32_t action_index = 9) {
  alignas(4) std::array<std::uint8_t, 0x2c> row{};
  alignas(4) std::array<std::uint8_t, 0x60> object{};
  constexpr std::array<std::uint32_t, 11> columns{
      0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  std::memcpy(row.data() + 0x08U, &action_index, sizeof(action_index));
  const auto left = static_cast<std::int32_t>(100);
  const auto top = static_cast<std::int32_t>(20);
  const auto right = static_cast<std::int32_t>(999);
  const auto bottom = static_cast<std::int32_t>(40);
  const auto device_context = static_cast<std::uintptr_t>(0x6000U);
  const auto window = static_cast<std::uintptr_t>(0x7000U);
  std::memcpy(row.data() + 0x18U, &device_context, sizeof(device_context));
  std::memcpy(row.data() + 0x1cU, &left, sizeof(left));
  std::memcpy(row.data() + 0x20U, &top, sizeof(top));
  std::memcpy(row.data() + 0x24U, &right, sizeof(right));
  std::memcpy(row.data() + 0x28U, &bottom, sizeof(bottom));
  std::memcpy(object.data() + 0x10U, &window, sizeof(window));
  object[0x14] = 11;
  const auto column_pointer = reinterpret_cast<std::uintptr_t>(
      columns.data());
  std::memcpy(object.data() + 0x18U, &column_pointer,
              sizeof(column_pointer));
  caocao::native::render_action_row_47a64f(
      object.data(), nullptr, row.data());
}

void test_all_columns_selected() {
  reset_trace();
  trace.selected = true;
  run_row();
  expect(trace.prepare_calls == 1);
  expect(trace.draws.size() == 11);
  const std::array<std::string, 11> expected{
      "Hero", "Caval", "12", "34", " 45/500", " 21/250",
      "61", "62", "63", "64", "65"};
  const std::array<std::uint32_t, 11> expected_flags{
      0x8024, 0x8026, 0x8025, 0x8024, 0x8024,
      0x8026, 0x8025, 0x8024, 0x8024, 0x8026, 0x8025};
  auto expected_left = 100;
  for (std::size_t index = 0; index < trace.draws.size(); ++index) {
    const auto& draw = trace.draws[index];
    expect(draw.text == expected[index]);
    expect(draw.flags == expected_flags[index]);
    expect(draw.text_color == 0x00112233U);
    expect(draw.shadow_color == 0x00ffffffU);
    expect(draw.rectangle.left == expected_left + 5);
    expect(draw.rectangle.right ==
           expected_left - 5 + static_cast<std::int32_t>(trace.widths[index]));
    expect(draw.rectangle.top == 20 && draw.rectangle.bottom == 40);
    expected_left = draw.rectangle.right + 5;
  }
  expect(trace.events.find("threshold/") == std::string::npos);
}

void test_unselected_colors_and_restore() {
  reset_trace();
  trace.selected = false;
  trace.threshold_result = 1;
  trace.record_identity = 0x00ad;
  trace.flag_result = 1;
  trace.unit_attributes = {0, 0, 0, 0, 0, 0, 2, 3, 4, 1, 5};
  run_row();
  const std::array<std::uint32_t, 11> expected_colors{
      0x00112233U, 0x80, 0x00112233U, 0x00112233U, 0x80,
      0x00112233U, 0x80, 0x00112233U, 0xff0000U, 0x80, 0xff0000U};
  for (std::size_t index = 0; index < trace.draws.size(); ++index) {
    expect(trace.draws[index].text_color == expected_colors[index]);
  }
  expect(trace.active_text_color == 0x00112233U);
  expect(trace.events.find("threshold/3/12/") != std::string::npos);
  expect(trace.events.find("flag10/") != std::string::npos);
  expect(trace.events.find("flag4/") != std::string::npos);
  expect(trace.events.find("attr6/attr6/") == std::string::npos);
  expect(trace.events.find("attr7/") != std::string::npos);
  expect(trace.events.find("attr7/attr7/") != std::string::npos);
  expect(trace.events.find("attr8/attr8/") != std::string::npos);
}

void test_missing_unit_branches() {
  reset_trace();
  trace.selected = true;
  trace.unit_index = 0xffU;
  run_row();
  expect(trace.draws.size() == 11);
  expect(trace.draws[4].text == "500/500");
  expect(trace.draws[5].text == "250/250");
  expect(trace.draws[6].text == "71");
  expect(trace.draws[10].text == "75");
  expect(trace.events.find("score4/score4/") != std::string::npos);
  expect(trace.events.find("score5/score5/") != std::string::npos);
  expect(trace.events.find("unit/") == std::string::npos);
}

void test_max_experience_text() {
  reset_trace();
  trace.selected = true;
  trace.experience = 0xffU;
  run_row();
  expect(trace.draws[3].text == "MAX");
}

void test_class_color_cutoffs() {
  reset_trace();
  trace.threshold_result = 1;
  trace.record_identity = 0x00aeU;
  run_row();
  expect(trace.draws[1].text_color == 0x00112233U);

  reset_trace();
  trace.threshold_result = 0;
  trace.record_identity = 1;
  run_row();
  expect(trace.draws[1].text_color == 0x00112233U);
}

}  // namespace

int main() {
  const auto previous_send_message = install_hooks();
  test_all_columns_selected();
  test_unselected_colors_and_restore();
  test_missing_unit_branches();
  test_max_experience_text();
  test_class_color_cutoffs();
  caocao::native::set_send_message_entry(previous_send_message);
  caocao::native::reset_action_row_render_dependencies();
  caocao::native::reset_action_text_render_dependencies();
  return 0;
}
