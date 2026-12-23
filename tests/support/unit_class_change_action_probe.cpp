#include <caocao/native/action_record_state.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_class_change_action.hpp>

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
struct Row { std::string name; std::array<std::uint32_t, 23> v{}; };
struct State {
  const Row* row{};
  std::uint32_t object{};
  std::uint8_t* item{};
  std::uint8_t* unit{};
  std::uint8_t* action{};
  std::string trace;
};
State state;

std::string hex(std::uint32_t x, int width) {
  std::ostringstream out;
  out << std::hex << std::nouppercase << std::setfill('0') << std::setw(width) << x;
  return out.str();
}
void event(const std::string& text) {
  if (!state.trace.empty()) state.trace += '/';
  state.trace += text;
}
std::string identity(const std::uint8_t* p, const std::uint8_t* base, std::uint32_t stride) {
  if (!p) return "none:0";
  const auto delta = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)) -
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(base));
  return hex(delta / stride, 8) + ':' + hex(delta % stride, 8);
}
std::string yes(bool value) { return value ? "1" : "0"; }
bool same_upper(std::uint32_t value, std::uint32_t expected) {
  return (value & 0xFFFFFF00U) == (expected & 0xFFFFFF00U);
}

std::vector<Row> load(const char* path) {
  std::ifstream in(path);
  const char* message = "bad";
  if (in.good() == false) throw std::runtime_error(message);
  std::string line;
  std::getline(in, line);
  std::vector<Row> rows;
  while (std::getline(in, line)) {
    if (line.empty()) continue;
    Row row;
    std::istringstream fields(line);
    if (!std::getline(fields, row.name, '\t')) throw std::runtime_error(message);
    std::string cell;
    for (auto& value : row.v) {
      if (!std::getline(fields, cell, '\t')) throw std::runtime_error(message);
      value = static_cast<std::uint32_t>(std::stoull(cell, nullptr, 16));
    }
    rows.push_back(std::move(row));
  }
  return rows;
}

std::uint32_t action_value(std::uint32_t offset) {
  switch (offset) {
    case 0x15: return state.row->v[8];
    case 0x16: return state.row->v[9];
    case 0x17: return state.row->v[10];
    case 0x18: return state.row->v[11];
    case 0x19: return state.row->v[12];
    case 0x21: return state.row->v[13];
    case 0x22: return state.row->v[14];
    case 0x23: return state.row->v[15];
    case 0x24: return state.row->v[16];
    case 0x25: return state.row->v[17];
    default: return 0;
  }
}
std::uint32_t unit_value(std::uint32_t offset) {
  switch (offset) {
    case 0x18: return state.row->v[18];
    case 0x19: return state.row->v[19];
    case 0x1A: return state.row->v[20];
    case 0x1B: return state.row->v[21];
    case 0x1C: return state.row->v[22];
    default: return 0;
  }
}

std::uint8_t __fastcall select_unit(void* window, void*, std::uint32_t source,
    std::uint32_t interaction, std::uint32_t mode, std::uint32_t classes) noexcept {
  event(std::string("window:") + yes(window == window_layout_object()));
  const auto base = state.object & 0xFFFFFF00U;
  const bool parent = (source & 0xFFFFFF00U) == 0 &&
      (interaction & 0xFFFFFF00U) == base && (classes & 0xFFFFFF00U) == 0;
  (void)parent;
  event("select-args:" + hex(source & 0xFF, 2) + ':' +
      hex(interaction & 0xFF, 2) + ':' + hex(mode, 2) + ':' +
      hex(classes & 0xFF, 2));
  event(std::string("select-high:") + yes(same_upper(source, state.object)) +
      ':' + yes(same_upper(interaction, state.object)) + ':' +
      yes((classes & 0xFFFFFF00U) == 0));
  event("select:" + hex(source & 0xFF, 2) + ':' + hex(interaction & 0xFF, 2) +
      ':' + hex(mode, 2) + ':' + hex(classes & 0xFF, 2));
  return static_cast<std::uint8_t>(state.row->v[4]);
}
std::uint32_t __cdecl availability(std::uint32_t item, std::uint32_t unit,
    int suppress) noexcept {
  const bool parent = (item & 0xFFFFFF00U) == (state.object & 0xFFFFFF00U) &&
      (unit & 0xFFFFFF00U) == (state.object & 0xFFFFFF00U);
  (void)parent;
  event("avail-args:" + hex(item & 0xFF, 2) + ':' + hex(unit & 0xFF, 2));
  event(std::string("avail-high:") + yes(same_upper(item, state.object)) +
      ':' + yes(state.unit && same_upper(
          unit, static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(state.unit)))));
  event("avail:" + hex(item & 0xFF, 2) + ':' + hex(unit & 0xFF, 2) + ':' +
      std::to_string(suppress));
  return state.row->v[6];
}

std::uint8_t __fastcall read_byte(const void* object, void*, std::uint32_t offset) noexcept {
  std::uint32_t value = 0;
  const char* kind = "unknown";
  if (object == state.item) { value = state.row->v[7]; kind = "item"; }
  else if (object == state.action) { value = action_value(offset); kind = "action"; }
  else if (object == state.unit) { value = unit_value(offset); kind = "unit"; }
  if (object == state.item) return static_cast<std::uint8_t>(value);
  event(std::string("read:") + kind + ':' + hex(offset, 2) + ':' + hex(value, 2));
  return static_cast<std::uint8_t>(value);
}
std::uint8_t __fastcall selector(const void* object, void*, std::uint32_t offset,
    std::uint32_t dbl) noexcept {
  event(std::string("sel-parent:") + yes(object == state.action));
  auto value = action_value(offset);
  if (dbl) value = static_cast<std::uint8_t>(value << 1);
  event("selector:" + hex(offset, 2) + ':' + hex(dbl, 8) + ':' + hex(value, 2));
  return static_cast<std::uint8_t>(value);
}
void __fastcall store(void* object, void*, std::uint32_t offset, std::uint32_t value) noexcept {
  event(std::string("store-parent:") + yes(object == state.action));
  event("store:" + hex(offset, 2) + ':' + hex(value, 2));
  if (object == state.action) static_cast<std::uint8_t*>(object)[offset] =
      static_cast<std::uint8_t>(value);
}

void __fastcall render(void* object, void*, char effect) noexcept {
  event(std::string("render-parent:") +
      yes(reinterpret_cast<std::uintptr_t>(object) == state.object));
  event("render:" + hex(static_cast<std::uint8_t>(effect), 2));
}
std::uint32_t __cdecl sum(std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  const auto result = saturating_byte_sum(first, second, limit);
  event("sum:" + hex(first, 2) + ':' + hex(second, 2) + ':' + hex(limit, 2) +
      ':' + hex(result, 2));
  return result;
}
void __fastcall direction(void* object, void*, std::uint8_t index,
    std::int32_t enabled) noexcept {
  event(std::string("dir-parent:") + yes(object == state.unit));
  event("direction:" + hex(index, 2) + ':' + std::to_string(enabled));
  action_set_direction_state(object, nullptr, index, enabled);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    reset_unit_class_change_action_dependencies();
    auto& hooks = unit_class_change_action_dependencies();
    hooks.select_unit = &select_unit;
    hooks.check_availability = &availability;
    hooks.read_byte = &read_byte;
    hooks.query_selector = &selector;
    hooks.store_byte = &store;
    hooks.render_effect = &render;
    hooks.saturating_sum = &sum;
    hooks.set_direction = &direction;
    for (const auto& row : load(argv[1])) {
      const auto byte = [&](std::size_t index) {
        return static_cast<std::uint8_t>(row.v[index]);
      };
      std::array<std::uint8_t, 0x20> item{};
      std::array<std::uint8_t, 0x20> object{};
      for (std::size_t i = 0; i < object.size(); ++i) object[i] = 0x5a + i * 3;
      object[0] = byte(0); object[1] = byte(1); object[2] = byte(2); object[0x18] = byte(3);
      *reinterpret_cast<std::uint8_t**>(&object[0x14]) = item.data();
      item[0x15] = byte(7);
      auto* unit = byte(4) == 0xff ? nullptr : differential_unit_record(byte(4));
      auto* action = differential_action_record(row.v[5]);
      if (unit) {
        const auto action_index = row.v[5];
        std::memcpy(unit, &action_index, sizeof(action_index));
        unit[0x18] = byte(18); unit[0x19] = byte(19); unit[0x1a] = byte(20);
        unit[0x1b] = byte(21); unit[0x1c] = byte(22);
      }
      action[0x15] = byte(8); action[0x16] = byte(9); action[0x17] = byte(10);
      action[0x18] = byte(11); action[0x19] = byte(12); action[0x21] = byte(13);
      action[0x22] = byte(14); action[0x23] = byte(15); action[0x24] = byte(16);
      action[0x25] = byte(17);

      state = {&row, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object.data())),
          item.data(), unit, action, {}};
      prepare_unit_class_change_action(object.data(), nullptr);
      std::string head;
      for (std::size_t i = 0; i < 8; ++i) head += hex(object[i], 2);
      for (std::size_t i = 0x18; i < 0x20; ++i) head += hex(object[i], 2);
      std::string unit_bytes;
      for (std::size_t i = 0; unit && i < 5; ++i) unit_bytes += hex(unit[0x18 + i], 2);
      std::string action_bytes;
      for (std::size_t i = 0x15; i <= 0x25; ++i) action_bytes += hex(action[i], 2);
      std::cout << "case=" << row.name << "|object=" << head << "|unit="
          << identity(unit, differential_unit_record(0), 0x24) << ':' << unit_bytes
          << "|action=" << identity(action, differential_action_record(0), 0x48)
          << ':' << action_bytes << "|trace=" << state.trace << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
