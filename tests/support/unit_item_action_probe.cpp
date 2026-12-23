#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_item_action.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace caocao::native;
namespace {

struct Row {
  std::string name;
  std::array<std::uint32_t, 26> value{};
};

struct State {
  const Row* row{};
  void* object{};
  std::uint8_t* unit{};
  std::uint8_t* action{};
  std::array<std::uint8_t, 0x10000> storage{};
  std::array<std::uint8_t, 0x3000> requirements{};
  std::uint16_t coordinates{};
  std::string trace;
  std::string tints;
  std::uint32_t action_class_reads{};
  std::uint32_t unit_class_reads{};
  std::uint32_t requirement_reads{};
  std::uint32_t action_level_reads{};
  std::uint32_t retain_count{};
  std::uint32_t release_count{};
  std::uint32_t draw_count{};
  std::uint32_t tint_count{};
  std::uint32_t image_count{};
  std::uint32_t deadline_count{};
  std::uint32_t pump_count{};
};

State state;

std::string hex(std::uint32_t value, int width) {
  std::ostringstream out;
  out << std::hex << std::nouppercase << std::setfill('0')
      << std::setw(width) << value;
  return out.str();
}

void event(const std::string& text) {
  if (!state.trace.empty()) state.trace += '/';
  state.trace += text;
}

std::string identity(const void* pointer, const void* base,
                     std::uint32_t stride) {
  if (pointer == nullptr) return "none:0";
  const auto delta = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(base));
  return hex(delta / stride, 8) + ':' + hex(delta % stride, 8);
}

std::vector<Row> load(const char* path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors");
  std::string line;
  std::getline(input, line);
  std::vector<Row> rows;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    Row row;
    std::istringstream fields(line);
    if (!std::getline(fields, row.name, '\t')) {
      throw std::runtime_error("bad vector");
    }
    std::string cell;
    for (auto& value : row.value) {
      if (!std::getline(fields, cell, '\t')) {
        throw std::runtime_error("bad vector");
      }
      value = static_cast<std::uint32_t>(std::stoull(cell, nullptr, 16));
    }
    rows.push_back(std::move(row));
  }
  if (rows.empty()) throw std::runtime_error("empty vectors");
  return rows;
}

std::uint8_t byte(std::size_t index) {
  return static_cast<std::uint8_t>(state.row->value[index]);
}

std::uint8_t __fastcall select_unit(
    void*, void*, std::uint32_t source, std::uint32_t range,
    std::uint32_t interaction, std::uint32_t class_index) noexcept {
  event("select:" + hex(source, 2) + ':' + hex(range, 2) + ':' +
        hex(interaction, 2) + ':' + hex(class_index, 2));
  return byte(3);
}

std::uint32_t __fastcall action_record_index(
    const void*, void*) noexcept {
  event("action-index");
  return state.row->value[4];
}

std::uint32_t __cdecl availability(
    std::uint32_t item, std::uint32_t unit, int) noexcept {
  event("availability:" + hex(item, 2) + ':' + hex(unit, 2));
  return state.row->value[5];
}

void __fastcall render_effect(void*, void*, char effect) noexcept {
  event("render:" + hex(static_cast<std::uint8_t>(effect), 2));
}

std::uint8_t __fastcall action_class(const void*, void*) noexcept {
  ++state.action_class_reads;
  return byte(6);
}

std::uint8_t __fastcall unit_action_class(const void*, void*) noexcept {
  ++state.unit_class_reads;
  return byte(7);
}

std::uint8_t __fastcall class_table_byte(
    const void*, void*, std::int32_t index) noexcept {
  event("class-byte:" + std::to_string(index) + ':' +
        (index == 5 ? hex(byte(8), 2) : hex(byte(9), 2)));
  return index == 5 ? byte(8) : byte(9);
}

std::uint8_t __fastcall requirement_byte(
    const void* pointer, void*, std::int32_t index) noexcept {
  ++state.requirement_reads;
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto req_base = reinterpret_cast<std::uintptr_t>(
      state.requirements.data());
  const auto row_delta = static_cast<std::uint32_t>(address - req_base);
  const auto row = row_delta / 0x46U;
  if (row != state.row->value[25]) return 0x7FU;
  const auto family = static_cast<std::int32_t>(byte(7));
  const auto value = index == family - 1 ? byte(23) :
      (index == family ? byte(24) : 0U);
  event("requirement:" + std::to_string(row) + ':' +
        std::to_string(index) + ':' + hex(value, 2));
  return static_cast<std::uint8_t>(value);
}

std::uint8_t __fastcall action_level(const void*, void*) noexcept {
  ++state.action_level_reads;
  return byte(22);
}

void __fastcall probe_increment_action_value(
    void* action, void*, std::uint8_t field,
    std::int32_t amount) noexcept {
  event("increment:" + std::to_string(field) + ':' +
        std::to_string(amount));
  store_incremented_action_value(
      action, nullptr, field, amount,
      action_value_display_dependencies());
}

std::uint32_t __fastcall score_limit_500(const void*, void*) noexcept {
  event("score-500");
  return state.row->value[12];
}

std::uint32_t __fastcall score_limit_250(const void*, void*) noexcept {
  event("score-250");
  return state.row->value[13];
}

void __fastcall apply_limit_500(
    void* unit, void*, std::uint32_t limit) noexcept {
  event("apply-500:" + hex(limit, 8));
  auto* const values = static_cast<std::uint32_t*>(unit);
  values[4] = std::min(state.row->value[12], limit);
}

void __fastcall apply_limit_250(
    void* unit, void*, std::uint32_t limit) noexcept {
  event("apply-250:" + hex(limit, 8));
  auto* const values = static_cast<std::uint32_t*>(unit);
  values[5] = std::min(state.row->value[13], limit);
}

std::uint16_t __fastcall action_word(const void*, void*) noexcept {
  event("word:" + hex(state.row->value[14], 4));
  return static_cast<std::uint16_t>(state.row->value[14]);
}

void __fastcall transition(
    void*, void*, std::uint32_t value, std::uint32_t action,
    std::uint32_t first, std::uint32_t second) noexcept {
  event("transition:" + hex(value, 4) + ':' + hex(action, 2) + ':' +
        hex(first, 8) + ':' + hex(second, 8));
}

bool __fastcall open_resource(void*, void*, const char*) noexcept {
  event("open");
  return state.row->value[21] != 0U;
}

std::uint32_t __fastcall container_at(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      state.storage.data() + offset));
}

std::uint8_t __fastcall action_icon(
    const void*, void*, std::uint32_t) noexcept {
  event("icon:" + hex(byte(15), 2));
  return byte(15);
}

std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void*) noexcept {
  event("decode:" + hex(static_cast<std::uint32_t>(index), 2));
  return 1U;
}

void __cdecl copy_bytes_entry(
    void* destination, const void* source,
    std::uint32_t size) noexcept {
  event("copy:" + hex(size, 4));
  std::memmove(destination, source, size);
}

void __fastcall store_progress(
    void* action, void*, std::uint32_t value) noexcept {
  event("progress:" + hex(value, 2));
  static_cast<std::uint8_t*>(action)[0x2B] =
      static_cast<std::uint8_t>(value);
}

std::uint32_t __fastcall close_resource(void*) noexcept {
  event("close");
  return 0U;
}

std::uint32_t __fastcall destroy_resource(void*) noexcept {
  event("destroy");
  return 0U;
}

std::uintptr_t __fastcall unit_coordinates(const void*, void*) noexcept {
  return static_cast<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(
      &state.coordinates));
}

std::uint64_t __cdecl tile_origin(std::uint16_t) noexcept {
  event("origin");
  return static_cast<std::uint64_t>(state.row->value[17]) |
      (static_cast<std::uint64_t>(state.row->value[18]) << 32U);
}

std::uint16_t* __cdecl camera_relative(
    std::uint16_t* output, std::uint32_t) noexcept {
  output[0] = static_cast<std::uint16_t>(state.row->value[19]);
  event("relative");
  return output;
}

void __fastcall play_sound(
    void*, void*, std::int32_t sound, std::int32_t restart) noexcept {
  event("sound:" + std::to_string(sound) + ':' +
        std::to_string(restart));
}

void __cdecl retain_frame() noexcept { ++state.retain_count; }
void __cdecl draw_tile(std::int32_t, std::int32_t) noexcept {
  ++state.draw_count;
}

void __cdecl tint_image(
    std::uint8_t*, std::int32_t, std::int32_t,
    std::uint8_t tint) noexcept {
  ++state.tint_count;
  if (!state.tints.empty()) state.tints += ',';
  state.tints += hex(tint, 2);
}

void __cdecl render_image(
    std::int32_t, std::int32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, const std::uint8_t*) noexcept {
  ++state.image_count;
}

void __cdecl release_frame() noexcept { ++state.release_count; }
void __fastcall set_deadline(void*, void*, std::uint32_t) noexcept {
  ++state.deadline_count;
  event("deadline");
}
void __cdecl pump_entry() noexcept { ++state.pump_count; }

const void* __fastcall action_name(void* action, void*) noexcept {
  event("name");
  return static_cast<const std::uint8_t*>(action) + 0x37U;
}

std::uint32_t __cdecl title_action(
    std::uint32_t mode, const void* format,
    const void* text, const void* detail) noexcept {
  const auto format_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format));
  if (format_address == 0x0048B698U) {
    const auto text_delta = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(text) -
        reinterpret_cast<std::uintptr_t>(state.action));
    event("title-main:" + hex(mode, 2) + ':' +
          hex(text_delta, 8) + ':' + hex(byte(7), 2));
  } else {
    event("title-requirement:" + hex(mode, 2));
  }
  return 1U;
}

std::uintptr_t __fastcall identity(void* object) noexcept {
  return reinterpret_cast<std::uintptr_t>(object);
}

void __fastcall prepare_movement(void*, void*) noexcept {
  event("movement-image");
}

void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh-map");
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    reset_unit_item_action_dependencies();
    auto& hooks = unit_item_action_dependencies();
    hooks.select_unit = &select_unit;
    hooks.action_record_index = &action_record_index;
    hooks.check_availability = &availability;
    hooks.render_effect = &render_effect;
    hooks.action_class = &action_class;
    hooks.unit_action_class = &unit_action_class;
    hooks.class_table_byte = &class_table_byte;
    hooks.requirement_byte = &requirement_byte;
    hooks.action_level = &action_level;
    hooks.increment_action_value = &probe_increment_action_value;
    hooks.score_limit_500 = &score_limit_500;
    hooks.score_limit_250 = &score_limit_250;
    hooks.apply_limit_500 = &apply_limit_500;
    hooks.apply_limit_250 = &apply_limit_250;
    hooks.action_word = &action_word;
    hooks.transition = &transition;
    hooks.open_resource = &open_resource;
    hooks.container_at = &container_at;
    hooks.action_icon = &action_icon;
    hooks.decode_resource = &decode_resource;
    hooks.copy = &copy_bytes_entry;
    hooks.store_action_progress = &store_progress;
    hooks.close_resource = &close_resource;
    hooks.destroy_resource = &destroy_resource;
    hooks.unit_coordinates = &unit_coordinates;
    hooks.tile_origin = &tile_origin;
    hooks.camera_relative_tile = &camera_relative;
    hooks.play_sound = &play_sound;
    hooks.retain_frame = &retain_frame;
    hooks.draw_tile = &draw_tile;
    hooks.tint_image = &tint_image;
    hooks.render_image = &render_image;
    hooks.release_frame = &release_frame;
    hooks.set_deadline = &set_deadline;
    hooks.pump = &pump_entry;
    hooks.action_name_text = &action_name;
    hooks.title_action = &title_action;
    hooks.identity = &identity;
    hooks.prepare_movement_image = &prepare_movement;
    hooks.refresh_map = &refresh_map;
    hooks.unit_special_resource = "UNIT_SPC.E5";
    static const void* names[] = {
        reinterpret_cast<const void*>(0x100U),
        reinterpret_cast<const void*>(0x200U),
        reinterpret_cast<const void*>(0x300U),
        reinterpret_cast<const void*>(0x400U),
        reinterpret_cast<const void*>(0x500U),
        reinterpret_cast<const void*>(0x600U),
        reinterpret_cast<const void*>(0x700U),
        reinterpret_cast<const void*>(0x800U),
    };
    hooks.action_names = names;
    hooks.requirement_rows = state.requirements.data();

    for (const auto& row : load(argv[1])) {
      std::array<std::uint8_t, 0x20> object{};
      object[0] = static_cast<std::uint8_t>(row.value[0]);
      object[1] = static_cast<std::uint8_t>(row.value[1]);
      object[2] = static_cast<std::uint8_t>(row.value[2]);
      object[0x18] = static_cast<std::uint8_t>(row.value[1] >> 8U);

      const auto selected = static_cast<std::uint8_t>(row.value[3]);
      auto* unit = selected == 0xFFU ? nullptr :
          differential_unit_record(selected);
      auto* action = differential_action_record(row.value[4]);
      if (unit != nullptr) {
        std::memset(unit, 0, 0x24U);
        std::memcpy(unit, &row.value[4], sizeof(row.value[4]));
      }
      std::memset(action, 0, 0x48U);
      *reinterpret_cast<std::uint32_t*>(action + 0x1C) = row.value[10];
      action[0x20] = static_cast<std::uint8_t>(row.value[11]);
      action[0x2B] = static_cast<std::uint8_t>(row.value[6]);

      state = {};
      state.row = &row;
      state.object = object.data();
      state.unit = unit;
      state.action = action;
      state.coordinates = static_cast<std::uint16_t>(row.value[16]);
      state.requirements[0x10 + static_cast<std::size_t>(
          row.value[23] % 8U)] = 1U;
      state.requirements[0x10 + static_cast<std::size_t>(
          row.value[24] % 8U)] = 1U;
      event("init");
      prepare_unit_item_action(object.data(), nullptr);

      const auto* const unit_base = differential_unit_record(0);
      const auto* const action_base = differential_action_record(0);
      std::cout << "case=" << row.name << "|object="
                << hex(object[0], 2) << hex(object[1], 2)
                << hex(object[2], 2) << hex(object[3], 2)
                << ':' << hex(object[0x18], 2)
                << "|unit=" << identity(unit, unit_base, 0x24)
                << ':';
      if (unit != nullptr) {
        std::cout << hex(*reinterpret_cast<std::uint32_t*>(unit), 8)
                  << ':' << hex(*reinterpret_cast<std::uint32_t*>(unit + 8), 8)
                  << ':' << hex(*reinterpret_cast<std::uint32_t*>(unit + 0x10), 8)
                  << ':' << hex(*reinterpret_cast<std::uint32_t*>(unit + 0x14), 8);
      }
      auto* const reported_action = unit == nullptr ? nullptr : action;
      std::cout << "|action=" << identity(reported_action, action_base, 0x48)
                << ':' << hex(*reinterpret_cast<std::uint32_t*>(action + 0x1C), 8)
                << ':' << hex(action[0x20], 2) << ':' << hex(action[0x2B], 2)
                << "|counts=" << state.action_class_reads << ','
                << state.unit_class_reads << ',' << state.requirement_reads << ','
                << state.action_level_reads << ',' << state.retain_count << ','
                << state.release_count << ',' << state.draw_count << ','
                << state.tint_count << ',' << state.image_count << ','
                << state.deadline_count << ','
                << state.pump_count
                << "|tints=" << state.tints << "|trace=" << state.trace << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
