#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_record_effect.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace caocao::native;
namespace {

struct Row { std::string name; std::array<std::uint32_t, 11> value{}; };
struct State {
  const Row* row{};
  std::uint8_t* record{};
  std::string trace;
  std::array<std::uint8_t, 2> image_marker{};
  std::uint32_t image_call{};
};
State state;

std::string hex(std::uint32_t value, int width) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') <<
      std::setw(width) << value;
  return output.str();
}
std::string yes(bool value) { return value ? "1" : "0"; }
void event(const std::string& text) {
  if (!state.trace.empty()) state.trace += '/';
  state.trace += text;
}

std::vector<Row> load(const char* path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vector file");
  std::vector<Row> rows;
  std::string line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    Row row;
    std::istringstream fields(line);
    if (!std::getline(fields, row.name, '\t')) throw std::runtime_error("bad row");
    std::string cell;
    for (auto& value : row.value) {
      if (!std::getline(fields, cell, '\t')) throw std::runtime_error("bad row");
      value = static_cast<std::uint32_t>(std::stoul(cell, nullptr, 16));
    }
    rows.push_back(std::move(row));
  }
  return rows;
}

bool __cdecl configuration_is_clear(std::uint32_t index) noexcept {
  const auto actual = differential_action_record(index);
  event("clear:" + yes(actual == state.record) + ':' + yes(state.row->value[3]));
  return state.row->value[3] != 0;
}
void* __fastcall read_coordinate(void* record, void*, std::uint8_t* output,
    std::uint32_t selector) noexcept {
  const auto packed = state.row->value[8U + selector];
  output[0] = static_cast<std::uint8_t>(packed);
  output[1] = static_cast<std::uint8_t>(packed >> 8U);
  output[2] = static_cast<std::uint8_t>(packed >> 16U);
  event("coord:" + yes(record == state.record) + ':' + hex(selector, 8) + ':' +
      hex(packed & 0xffffffU, 6));
  return output;
}
void __fastcall clear_direction(void* record, void*, std::uint32_t selector) noexcept {
  event("direction:" + yes(record == state.record) + ':' + hex(selector & 0xffU, 2));
}
void __fastcall update_gauge(void* gauge, void*, std::uint32_t packed) noexcept {
  event("gauge:" + yes(gauge == reinterpret_cast<void*>(0x004B0770U)) + ':' +
      hex(packed & 0xffffffU, 6));
}
void __fastcall set_configuration(void* record, void*, std::uint32_t value) noexcept {
  event("config:" + yes(record == state.record) + ':' + hex(value & 0xffU, 2));
}
std::uint32_t __cdecl read_amount() noexcept {
  event("amount:" + hex(state.row->value[4] & 0xffU, 2));
  return state.row->value[4];
}
std::uint32_t __cdecl add_clamped(std::uint32_t value, std::uint32_t amount,
    std::uint32_t limit) noexcept {
  event("add:" + hex(value, 8) + ':' + hex(amount, 8) + ':' + hex(limit, 8) +
      ':' + hex(state.row->value[5] & 0xffU, 2));
  return state.row->value[5];
}
std::uint32_t __cdecl subtract_clamped(std::uint32_t value,
    std::uint32_t amount) noexcept {
  event("subtract:" + hex(value, 8) + ':' + hex(amount, 8) + ':' +
      hex(state.row->value[6] & 0xffU, 2));
  return state.row->value[6];
}
void* __fastcall select_image(void* context, void*) noexcept {
  const auto index = state.image_call++ & 1U;
  event("image:" + yes(context == reinterpret_cast<void*>(0x004AE4C8U)) + ':' +
      std::to_string(index));
  return &state.image_marker[index];
}
std::string image_identity(void* image) {
  if (image == &state.image_marker[0]) return "0";
  if (image == &state.image_marker[1]) return "1";
  return "other";
}
void __cdecl format_text(void* format, std::uint32_t zero, void* output) noexcept {
  event("format:" + yes(format == reinterpret_cast<void*>(0x0048BB60U)) + ':' +
      hex(zero, 8) + ':' + image_identity(output));
}
void __cdecl append_identifier(void* output, std::uint32_t index,
    std::uint32_t zero) noexcept {
  event("identifier:" + image_identity(output) + ':' + hex(index, 8) + ':' +
      hex(zero, 8));
}
std::uint8_t __fastcall read_class(void* record, void*) noexcept {
  event("class:" + yes(record == state.record) + ':' + hex(state.row->value[7] & 0xffU, 2));
  return static_cast<std::uint8_t>(state.row->value[7]);
}
void __fastcall reset_status(void* record, void*, std::uint32_t value) noexcept {
  event("reset:" + yes(record == state.record) + ':' + hex(value & 0xffU, 2));
}
void __fastcall store_amount(void* record, void*, std::uint32_t value) noexcept {
  event("store-amount:" + yes(record == state.record) + ':' + hex(value & 0xffU, 2));
}
void __fastcall store_class(void* record, void*, std::uint32_t value) noexcept {
  event("store-class:" + yes(record == state.record) + ':' + hex(value & 0xffU, 2));
}
void __fastcall set_growth_availability(void* record, void*,
    std::uint32_t selector, std::uint32_t enabled) noexcept {
  event("growth:" + yes(record == state.record) + ':' + hex(selector, 8) + ':' +
      hex(enabled, 8));
}

void install_hooks() {
  reset_unit_record_effect_dependencies();
  auto& hooks = unit_record_effect_dependencies();
  hooks.configuration_is_clear = &configuration_is_clear;
  hooks.read_coordinate = &read_coordinate;
  hooks.clear_direction = &clear_direction;
  hooks.update_gauge = &update_gauge;
  hooks.set_configuration = &set_configuration;
  hooks.read_amount = &read_amount;
  hooks.add_clamped = &add_clamped;
  hooks.subtract_clamped = &subtract_clamped;
  hooks.select_image = &select_image;
  hooks.format_text = &format_text;
  hooks.append_identifier = &append_identifier;
  hooks.read_class = &read_class;
  hooks.reset_status = &reset_status;
  hooks.store_amount = &store_amount;
  hooks.store_class = &store_class;
  hooks.set_growth_availability = &set_growth_availability;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install_hooks();
    for (const auto& row : load(argv[1])) {
      const auto index = row.value[0];
      state.row = &row;
      state.record = index < 0x200U ? differential_action_record(index) : nullptr;
      state.trace.clear();
      state.image_call = 0;
      apply_unit_record_effect(index, static_cast<std::int32_t>(row.value[1]), row.value[2]);
      std::cout << "case=" << row.name << "|calls=" << state.trace << '\n';
    }
    reset_unit_record_effect_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
