#include <caocao/native/action_command_handlers.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_command_dispatch.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string case_name;
  std::uint32_t address = 0;
  std::uint32_t setup = 0;
  std::uint32_t version = 0;
  std::uint32_t mode = 0;
  std::uint32_t dde_present = 0;
  std::uint32_t first_result = 0;
  std::uint32_t second_result = 0;
};

struct FakeRuntime {
  std::uint32_t record_base = 0;
  std::uint32_t record_end = 0;
  std::vector<std::uint32_t> freed;
  std::vector<std::string> dde_payloads;
  std::vector<std::uint32_t> virtual_8_results;
  std::size_t virtual_8_index = 0;
  std::uint32_t virtual_10_result = 0;
  std::uint32_t virtual_c_result = 0;
  std::uint32_t dde_present = 0;
  std::uint8_t area_count_result = 0;
  std::vector<std::array<std::uint32_t, 6>> area_calls;
  std::uint32_t search_result = 0;
  std::vector<std::array<std::uint32_t, 3>> search_calls;
  std::uint8_t target_result = 0;
  std::vector<std::array<std::uint32_t, 3>> target_calls;
  std::uint32_t status_result = 0;
  std::vector<std::array<std::uint32_t, 3>> status_calls;
  std::uint32_t resets = 0;
  std::uint32_t runtime_result = 0;
  std::vector<std::pair<std::uint32_t, std::string>> runtime_calls;
  std::vector<std::pair<std::string, std::array<std::uint32_t, 2>>>
      display_calls;
  std::vector<std::string> notice_calls;
  std::vector<std::string> dialog_calls;
  std::uint32_t rectangle_result = 0;
  std::vector<std::array<std::uint32_t, 5>> rectangle_calls;
  std::size_t call_main_slot_1 = 0;
  std::size_t call_main_slot_2 = 0;
  std::size_t clear_fake_runtime = 0;
  std::size_t finalize_fake_runtime = 0;
  std::size_t restore_fake_runtime = 0;
  std::vector<std::uint32_t> scenario_modes;
  std::vector<std::uint32_t> indexed_releases;
  std::vector<std::uint32_t> fixed_releases;
  std::vector<std::string> fixed_applied_texts;
  std::vector<std::string> fixed_copied_texts;
  std::size_t cleanup_main = 0;
  std::size_t render_main = 0;
  std::size_t fade_main = 0;
  std::vector<std::array<std::uint32_t, 2>> fixed_snapshot_slot_1;
  std::vector<std::array<std::uint32_t, 2>> window_snapshot;
  std::vector<std::uint32_t> runtime_modes_main;
  std::vector<std::array<std::uint32_t, 2>> sound_snapshot;
  std::vector<std::array<std::uint32_t, 2>> fixed_snapshot_slot_2;
  std::vector<std::array<std::uint32_t, 2>> pause_pairs;
  std::vector<std::array<std::uint32_t, 2>> action_bytes_snapshot;
  std::uint8_t mode = 0;
};

FakeRuntime fake;
std::array<std::uint8_t, 12> fake_occupants{};

std::uint8_t __cdecl fake_map_width() noexcept { return 4; }
std::uint8_t __cdecl fake_map_height() noexcept { return 3; }
std::uintptr_t __cdecl fake_map_base() noexcept {
  return reinterpret_cast<std::uintptr_t>(fake_occupants.data());
}

void __cdecl free_block(std::uint32_t block) noexcept {
  fake.freed.push_back(block);
}

std::uint32_t __fastcall virtual_8(void*, void*) noexcept {
  if (fake.virtual_8_index >= fake.virtual_8_results.size()) {
    std::exit(20);
  }
  return fake.virtual_8_results[fake.virtual_8_index++];
}

std::uint32_t __fastcall virtual_c(void*, void*) noexcept {
  return fake.virtual_c_result;
}

std::uint32_t __fastcall virtual_10(void*, void*) noexcept {
  return fake.virtual_10_result;
}

std::uint32_t __cdecl dde_available() noexcept {
  return fake.dde_present;
}

std::uint8_t __cdecl count_area(
    std::uint32_t selector, std::uint32_t filter,
    std::uint32_t x_begin, std::uint32_t y_begin,
    std::uint32_t x_end, std::uint32_t y_end) noexcept {
  fake.area_calls.push_back(
      {selector & 0xffU, filter & 0xffU, x_begin & 0xffU, y_begin & 0xffU,
       x_end & 0xffU, y_end & 0xffU});
  return fake.area_count_result;
}

std::uint32_t __cdecl search_actions(
    std::uint32_t first, std::uint32_t second,
    std::int32_t direct) noexcept {
  fake.search_calls.push_back(
      {first, second, static_cast<std::uint32_t>(direct)});
  return fake.search_result;
}

std::uint8_t __cdecl target_matches(
    std::uint32_t selector, std::uint8_t x,
    std::uint8_t y) noexcept {
  fake.target_calls.push_back({selector, x, y});
  return fake.target_result;
}

std::uint32_t __cdecl configure_status(
    std::uint16_t identifier, std::uint16_t first,
    std::uint16_t second) noexcept {
  fake.status_calls.push_back({identifier, first, second});
  return fake.status_result;
}

void __cdecl reset_status_objects() noexcept {
  ++fake.resets;
}

std::uint32_t __cdecl runtime_text(
    std::uint32_t level, const char* text) noexcept {
  fake.runtime_calls.emplace_back(
      level, level == 1U ? std::string("<fixed>") : std::string(text));
  return fake.runtime_result;
}

std::uint32_t __cdecl display_text(
    const std::uint8_t* text, std::uint32_t first,
    std::uint32_t second) noexcept {
  fake.display_calls.emplace_back(
      reinterpret_cast<const char*>(text),
      std::array<std::uint32_t, 2>{first, second});
  return 0U;
}

void __cdecl notice_text(const char* text) noexcept {
  fake.notice_calls.emplace_back(text);
}

void __cdecl dialog_text(const char* text) noexcept {
  fake.dialog_calls.emplace_back(text);
}

std::uint32_t __cdecl rectangle_match(
    std::uint32_t selector, std::uint8_t first_x, std::uint8_t first_y,
    std::uint8_t second_x, std::uint8_t second_y) noexcept {
  fake.rectangle_calls.push_back(
      {selector, first_x, first_y, second_x, second_y});
  return fake.rectangle_result;
}

void __cdecl call_main_slot_1() noexcept { ++fake.call_main_slot_1; }
void __cdecl call_main_slot_2() noexcept { ++fake.call_main_slot_2; }
void __cdecl clear_fake_runtime() noexcept { ++fake.clear_fake_runtime; }
void __cdecl finalize_fake_runtime() noexcept { ++fake.finalize_fake_runtime; }
void __cdecl restore_fake_runtime() noexcept { ++fake.restore_fake_runtime; }

void __cdecl scenario_mode(std::uint32_t value) noexcept {
  fake.scenario_modes.push_back(value);
}

void __cdecl indexed_release(std::uint32_t value) noexcept {
  fake.indexed_releases.push_back(value);
}

void __cdecl fixed_release(std::uint32_t value) noexcept {
  fake.fixed_releases.push_back(value);
}

void __cdecl fixed_apply_text(const char* text) noexcept {
  fake.fixed_applied_texts.emplace_back(text);
}

std::uint8_t* __cdecl fixed_copy_text(const std::uint8_t* source) noexcept {
  fake.fixed_copied_texts.emplace_back(
      reinterpret_cast<const char*>(source));
  return const_cast<std::uint8_t*>(source);
}

void __cdecl cleanup_main() noexcept { ++fake.cleanup_main; }
void __cdecl render_main() noexcept { ++fake.render_main; }
void __cdecl fade_main() noexcept { ++fake.fade_main; }

void __cdecl fixed_snapshot_slot_1(std::uint32_t first, std::uint32_t second) noexcept {
  fake.fixed_snapshot_slot_1.push_back({first, second});
}

void __cdecl window_snapshot(std::uint32_t first, std::uint32_t second) noexcept {
  fake.window_snapshot.push_back({first, second});
}

void __cdecl runtime_mode_install_handler_probe_dependencies(std::uint32_t value) noexcept {
  fake.runtime_modes_main.push_back(value);
}

void __cdecl sound_snapshot(std::uint32_t first, std::uint32_t second) noexcept {
  fake.sound_snapshot.push_back({first, second});
}

void __cdecl fixed_snapshot_slot_2(std::uint32_t first, std::uint32_t second) noexcept {
  fake.fixed_snapshot_slot_2.push_back({first, second});
}

void __cdecl pause_pair(
    std::uint32_t first, std::uint32_t second) noexcept {
  fake.pause_pairs.push_back({first, second});
}

void __cdecl action_install_handler_probe_dependencies(std::uint32_t first, std::uint32_t second) noexcept {
  fake.action_bytes_snapshot.push_back({first, second});
}

void install_handler_probe_dependencies() {
  caocao::native::reset_action_command_handler_dependencies();
  auto& hooks = caocao::native::action_command_handler_dependencies();
  hooks.search_actions = &search_actions;
  hooks.target_matches = &target_matches;
  hooks.configure_status = &configure_status;
  hooks.reset_status_objects = &reset_status_objects;
  hooks.runtime_text = &runtime_text;
  hooks.display_text = &display_text;
  hooks.transform_notice_text = &notice_text;
  hooks.transform_dialog_text = &dialog_text;
  hooks.target_rectangle_matches = &rectangle_match;
  hooks.call_fixed_action_command_handler_dependencies_slot_1 = &call_main_slot_1;
  hooks.call_fixed_action_command_handler_dependencies_slot_2 = &call_main_slot_2;
  hooks.clear_fixed_action_command_handler_dependencies = &clear_fake_runtime;
  hooks.apply_fixed_4b3d08_text = &fixed_apply_text;
  hooks.set_scenario_mode_action_command_handler_dependencies = &scenario_mode;
  hooks.release_fixed_action_command_handler_dependencies_slot_1 = &indexed_release;
  hooks.release_fixed_action_command_handler_dependencies_slot_2 = &fixed_release;
  hooks.finalize_fixed_action_command_handler_dependencies = &finalize_fake_runtime;
  hooks.restore_fixed = &restore_fake_runtime;
  hooks.copy_text_to_fixed = &fixed_copy_text;
  hooks.cleanup_inactive_units = &cleanup_main;
  hooks.render_status_action_command_handler_dependencies = &render_main;
  hooks.fade_palette = &fade_main;
  hooks.configure_fixed = &fixed_snapshot_slot_1;
  hooks.apply_fixed_window_value = &window_snapshot;
  hooks.select_runtime_mode = &runtime_mode_install_handler_probe_dependencies;
  hooks.select_fixed_direct_sound_action_command_handler_dependencies = &sound_snapshot;
  hooks.apply_fixed_4b3c80_pair = &fixed_snapshot_slot_2;
  hooks.build_pause_pair = &pause_pair;
  hooks.apply_action_record_byte_action_command_handler_dependencies = &action_install_handler_probe_dependencies;
}

std::uint32_t __cdecl selected_command(void*) noexcept {
  return fake.virtual_10_result;
}

std::uint32_t __cdecl fallback_command(void*) noexcept {
  return fake.virtual_c_result;
}

void __cdecl dde_send(const char* payload) noexcept {
  fake.dde_payloads.emplace_back(payload);
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) std::exit(1);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::vector<std::string> values;
    std::string value;
    while (std::getline(fields, value, '\t')) values.push_back(value);
    if (values.size() != 8U) std::exit(2);
    Vector vector;
    vector.case_name = values[0];
    vector.address = static_cast<std::uint32_t>(std::stoul(values[1], nullptr, 0));
    vector.setup = static_cast<std::uint32_t>(std::stoul(values[2], nullptr, 0));
    vector.version = static_cast<std::uint32_t>(std::stoul(values[3], nullptr, 0));
    vector.mode = static_cast<std::uint32_t>(std::stoul(values[4], nullptr, 0));
    vector.dde_present =
        static_cast<std::uint32_t>(std::stoul(values[5], nullptr, 0));
    vector.first_result =
        static_cast<std::uint32_t>(std::stoul(values[6], nullptr, 0));
    vector.second_result =
        static_cast<std::uint32_t>(std::stoul(values[7], nullptr, 0));
    result.push_back(vector);
  }
  return result;
}

void store_u16(void* object, std::size_t offset, std::uint16_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t address(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string hex_bytes(const std::string& value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto byte : value) {
    output << std::setw(2)
           << static_cast<unsigned>(static_cast<std::uint8_t>(byte));
  }
  return output.str();
}

std::string offset_text(std::uint32_t value) {
  if (value == 0U) return "null";
  if (value >= fake.record_base && value < fake.record_end) {
    return hex8(value - fake.record_base);
  }
  return "other";
}

void write_magic(std::array<std::uint8_t, 0x400>& record,
                 std::uint32_t version, std::uint32_t mode) {
  record[0] = 'E';
  record[1] = 'E';
  record[2] = 'X';
  record[3] = 0;
  record[4] = static_cast<std::uint8_t>(version);
  record[5] = static_cast<std::uint8_t>(mode);
}

void append_record(std::array<std::uint8_t, 0x400>& record,
                   std::size_t offset, std::uint16_t type,
                   const char* payload, std::uint16_t length) {
  store_u16(record.data(), offset, type);
  store_u16(record.data(), offset + 2, length);
  if (length != 0U) std::memcpy(record.data() + offset + 4, payload, length);
}

void setup_load_vector(const Vector& vector,
                       std::array<std::uint8_t, 0x2100>& object,
                       std::array<std::uint8_t, 0x400>& record) {
  fake.record_base = address(record.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(record.size());
  fake.dde_present = vector.dde_present;
  store_u32(object.data(), 0x20, fake.record_base + 0x300U);

  switch (vector.setup) {
    case 0:
      break;
    case 1:
      write_magic(record, 0, 0);
      store_u32(record.data(), 0x10, 17);
      store_u32(object.data(), 0x08, 3);
      break;
    case 2:
      write_magic(record, 1, 1);
      append_record(record, 0x06, 1, "RUN", 4);
      append_record(record, 0x0e, 0, nullptr, 0);
      store_u32(record.data(), 0x12, 9);
      break;
    case 3:
      write_magic(record, 1, 1);
      append_record(record, 0x06, 1, "RUN", 4);
      append_record(record, 0x0e, 0, nullptr, 0);
      store_u32(record.data(), 0x12, 9);
      break;
    case 4:
      write_magic(record, 1, 3);
      break;
    case 5:
      write_magic(record, 2, 0);
      break;
    case 6:
      write_magic(record, 0, 1);
      append_record(record, 0x06, 7, "XYZ", 3);
      append_record(record, 0x0d, 1, "FIRE", 5);
      append_record(record, 0x16, 0, nullptr, 0);
      store_u32(record.data(), 0x1a, 4);
      break;
    default:
      std::exit(3);
  }
}

void setup_reload_vector(const Vector& vector,
                         std::array<std::uint8_t, 0x2100>& object,
                         std::array<std::uint8_t, 0x400>& sequence) {
  fake.record_base = address(sequence.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(sequence.size());
  fake.virtual_c_result = vector.setup == 1 ? 1U : 0U;
  store_u32(object.data(), 0x00, 0x00486590U);
  store_u32(object.data(), 0x10, vector.setup <= 1 ? 0x12345678U : 0xffffU);
  switch (vector.setup) {
    case 2:
      store_u32(object.data(), 0x28, 0);
      break;
    case 3:
      store_u32(object.data(), 0x28, 1);
      store_u32(object.data(), 0x2c, 1);
      break;
    default:
      if (vector.setup >= 4) {
        store_u32(object.data(), 0x20, address(sequence.data()));
        store_u32(object.data(), 0x28, 1);
        store_u32(sequence.data(), 0x00, 0x20);
        store_u16(sequence.data(), 0x20,
                  vector.setup == 7 ? 0U : 1U);
        store_u16(sequence.data(), 0x40, 0);
        store_u16(sequence.data(), 0x42, 7);
        fake.virtual_8_results = {vector.first_result, vector.second_result};
      }
      break;
  }
}

void setup_state_vector(const Vector& vector,
                        std::array<std::uint8_t, 0x2100>& object,
                        std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  fake.virtual_8_results = {
      vector.first_result, vector.second_result, vector.dde_present};
  fake.virtual_10_result = vector.mode;
  store_u16(storage.data(), 0x40, 7);
  store_u32(object.data(), 0x20, address(storage.data()));
  store_u32(object.data(), 0x0c, address(storage.data() + 0x40));

  if (vector.address == 0x0041084EU) {
    store_u32(object.data(), 0x14, vector.setup == 0 ? 0U : 0xffffffffU);
    store_u32(object.data(), 0x28, vector.setup == 0 ? 0U : 1U);
    return;
  }

  store_u32(object.data(), 0x28, 1);
  if (vector.setup == 1) {
    store_u32(object.data(), 0x14, vector.version + 1U);
    store_u32(object.data(), 0x28, 0U);
    return;
  }

  store_u32(object.data(), 0x14, vector.setup == 3 ? 0U : 0xffffffffU);
  store_u32(object.data(), 0x30, 0);
  store_u32(storage.data(), 0, 8);
  if (vector.setup >= 2) {
    store_u32(object.data(), 0x24, 1);
    if (vector.setup == 4) store_u32(object.data(), 0x04, 1);
  }
}

void setup_compare_vector(const Vector& vector,
                          std::array<std::uint8_t, 0x2100>& object,
                          std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  store_u32(object.data(), 0x0c, address(storage.data() + 0x40));
  store_u16(storage.data(), 0x40, vector.setup == 1 ? 5U : 4U);
  store_u32(storage.data(), 0x42, vector.version);
  store_u16(storage.data(), 0x46, vector.setup == 2 ? 0x25U : 0x24U);
  store_u16(storage.data(), 0x48, static_cast<std::uint16_t>(vector.mode));
  caocao::native::fixed_condition_state()[0x02] =
      static_cast<std::uint8_t>(vector.first_result);
}

void clear_attribute_records() {
  for (std::uint32_t index = 0; index <= 0x202U; ++index) {
    auto* const action =
        caocao::native::differential_action_record(index);
    if (action != nullptr) std::memset(action, 0, 0x48);
  }
  caocao::native::seed_differential_unit_records(0);
  std::size_t identity_size = 0;
  auto* const identity = caocao::native::differential_global_object_dispatch_action_command(
      identity_size);
  std::memset(identity, 0, identity_size);
}

void setup_attribute_vector(const Vector& vector,
                            std::array<std::uint8_t, 0x2100>& object,
                            std::array<std::uint8_t, 0x400>& storage) {
  clear_attribute_records();
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  store_u32(object.data(), 0x0c, address(storage.data() + 0x40));

  auto index = static_cast<std::uint16_t>(vector.setup == 3 ? 0xffffU : 0U);
  if (vector.setup == 1 || vector.setup == 2) index = 4;
  if (vector.setup == 8 || vector.setup == 9) index = 0x400;
  const auto attribute = static_cast<std::uint16_t>(vector.first_result);
  store_u16(storage.data(), 0x40, vector.setup == 4 ? 3U : 2U);
  store_u16(storage.data(), 0x42, index);
  store_u16(storage.data(), 0x44, vector.setup == 5 ? 0x22U : 0x23U);
  store_u16(storage.data(), 0x46, attribute);
  store_u16(storage.data(), 0x48, vector.setup == 6 ? 5U : 4U);
  store_u32(storage.data(), 0x4a, vector.version);
  store_u16(storage.data(), 0x4e, vector.setup == 7 ? 0x25U : 0x24U);
  store_u16(storage.data(), 0x50, static_cast<std::uint16_t>(vector.mode));
  caocao::native::set_differential_global_value(
      0x004ac63cU, vector.dde_present);

  if (vector.setup <= 1) {
    auto* const action = caocao::native::differential_action_record(
        index);
    const auto actual = attribute == 6U ? 7U : attribute == 5U ? 10U : 5U;
    if (attribute <= 4U) action[0x15 + attribute] =
        static_cast<std::uint8_t>(actual);
    else if (attribute == 5U) store_u32(action, 0x1c, actual);
    else if (attribute == 6U) action[0x20] = static_cast<std::uint8_t>(actual);
    else store_u32(action, 0, vector.second_result);
  }
  if (vector.setup == 1) {
    auto* const unit = caocao::native::differential_unit_record(0U);
    unit[0x0c] = 2;
    store_u32(unit, 0x00, vector.second_result);
    store_u32(unit, 0x10, 20);
  }
  if (vector.setup == 8 || vector.setup == 9) {
    std::size_t identity_size = 0;
    auto* const identity =
        caocao::native::differential_global_object_dispatch_action_command(identity_size);
    store_u32(identity, 0x00, vector.setup == 8 ? 5U : 6U);
    auto* const action = caocao::native::differential_action_record(5U);
    store_u32(action, 0x1c, 10);
    auto* const unit = caocao::native::differential_unit_record(5U);
    unit[0x0c] = 2;
    store_u32(unit, 0x00, 5);
    store_u32(unit, 0x10, 1);
  }
}

void setup_area_vector(const Vector& vector,
                       std::array<std::uint8_t, 0x2100>& object,
                       std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  fake.area_count_result = static_cast<std::uint8_t>(vector.dde_present);
  store_u32(object.data(), 0x0c, address(storage.data() + 0x40));
  store_u16(storage.data(), 0x40, vector.setup == 1 ? 3U : 3U);
  store_u16(storage.data(), 0x42, static_cast<std::uint16_t>(
      vector.setup == 1 ? 2U : vector.first_result));
  store_u16(storage.data(), 0x44, vector.setup == 2 ? 5U : 4U);
  store_u32(storage.data(), 0x46, vector.version);
  store_u16(storage.data(), 0x4a, vector.setup == 3 ? 0x25U : 0x24U);
  store_u16(storage.data(), 0x4c, static_cast<std::uint16_t>(vector.mode));
  store_u16(storage.data(), 0x4e, vector.setup == 4 ? 0x3eU : 0x3fU);
  store_u16(storage.data(), 0x50,
            static_cast<std::uint16_t>(vector.second_result));
  store_u16(storage.data(), 0x52, vector.setup == 5 ? 5U : 4U);
  store_u32(storage.data(), 0x54, 1);
  store_u16(storage.data(), 0x58, vector.setup == 6 ? 5U : 4U);
  store_u32(storage.data(), 0x5a, 2);
  store_u16(storage.data(), 0x5e, vector.setup == 7 ? 5U : 4U);
  store_u32(storage.data(), 0x60, 3);
  store_u16(storage.data(), 0x64, vector.setup == 8 ? 5U : 4U);
  store_u32(storage.data(), 0x66, 4);
}

void setup_count_vector(const Vector& vector,
                        std::array<std::uint8_t, 0x2100>& object,
                        std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  caocao::native::seed_differential_unit_records(0);
  for (std::uint32_t index = 0; index < 7; ++index) {
    auto* const record = caocao::native::differential_unit_record(index);
    record[0x05] = index == 4 ? 4 : static_cast<std::uint8_t>(index);
    record[0x0c] = index == 5 ? 1 : 2;
  }
  fake_occupants.fill(0xff);
  fake_occupants[1 + 4] = 1;
  fake_occupants[2 + 4] = 2;
  fake_occupants[1 + 8] = 3;
  fake_occupants[2 + 8] = 6;
  caocao::native::tile_lookup_dependencies() = {
      &fake_map_width, &fake_map_height, &fake_map_base, &fake_map_base};
  (void)object;
  (void)storage;
}

void seed_select_units(std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records(0U);
  for (std::uint32_t index = 0; index < 0x73U; ++index) {
    auto* const unit =
        caocao::native::differential_unit_record(index);
    unit[6] = static_cast<std::uint8_t>(0x80U + index);
    unit[7] = static_cast<std::uint8_t>(index * 3U);
  }
  const auto set_class = [](std::uint32_t index,
                            std::uint8_t value) {
    caocao::native::differential_unit_record(index)[0x0c] = value;
  };
  switch (scenario) {
    case 0: break;
    case 1: set_class(0, 1); break;
    case 2: set_class(0, 2); break;
    case 3: set_class(14, 2); break;
    case 4: set_class(15, 2); break;
    case 5: set_class(34, 2); break;
    case 6: set_class(35, 2); break;
    case 7: set_class(114, 2); break;
    case 8: set_class(0, 2); set_class(15, 2); break;
    case 9: set_class(0, 2); set_class(114, 2); break;
    case 10:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(15, 2);
      set_class(35, 2);
      break;
    case 11:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(34, 2);
      set_class(114, 2);
      break;
    case 12:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(15, 2);
      break;
    case 13:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(34, 2);
      break;
    case 14: set_class(7, 2); break;
    case 15: break;
    default: std::exit(102);
  }
}

void setup_unit_name_select_vector(
    const Vector& vector, std::array<std::uint8_t, 0x2100>& object,
    std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  seed_select_units(vector.version);
  store_u16(object.data(), 0x38, static_cast<std::uint16_t>(vector.dde_present));
}

void setup_command_handler_vector(
    const Vector& vector, std::array<std::uint8_t, 0x2100>& object,
    std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  auto* const command = storage.data() + 0x40;
  store_u16(command, 0x00, static_cast<std::uint16_t>(vector.setup));
  store_u16(command, 0x02, static_cast<std::uint16_t>(vector.version));
  store_u16(command, 0x04, static_cast<std::uint16_t>(vector.version >> 16U));
  store_u16(command, 0x06, static_cast<std::uint16_t>(vector.mode));
  store_u16(command, 0x08, static_cast<std::uint16_t>(vector.mode >> 16U));
  store_u16(command, 0x0a, static_cast<std::uint16_t>(vector.dde_present));
  store_u16(command, 0x0c,
            static_cast<std::uint16_t>(vector.dde_present >> 16U));
  store_u16(command, 0x0e, static_cast<std::uint16_t>(vector.first_result));
  store_u16(command, 0x10,
            static_cast<std::uint16_t>(vector.first_result >> 16U));
  store_u16(command, 0x12, static_cast<std::uint16_t>(vector.second_result));
  store_u16(command, 0x14,
            static_cast<std::uint16_t>(vector.second_result >> 16U));
  store_u32(object.data(), 0x0c, address(command));
  caocao::native::set_differential_global_value(
      0x004ac63cU, static_cast<std::uint8_t>(vector.dde_present));
  caocao::native::fixed_condition_state()[0x10] =
      static_cast<std::uint8_t>(vector.dde_present >> 8U);
  caocao::native::write_global_word(0);
  caocao::native::store_u32_main_slot_1(object.data(), vector.second_result);
  caocao::native::store_indexed_u32_default_store_indexed_dword(object.data(), 0, vector.second_result);
  install_handler_probe_dependencies();
}

void setup_action_handler_vector(
    const Vector& vector, std::array<std::uint8_t, 0x2100>& object,
    std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  auto* const command = storage.data() + 0x40;
  const auto first_selector = static_cast<std::uint16_t>(
      vector.setup != 0U ? vector.setup : 2U);
  store_u16(command, 0x00, first_selector);
  store_u16(command, 0x02, static_cast<std::uint16_t>(vector.version));
  if (vector.address == 0x00411D63U ||
      vector.address == 0x00411D8EU) {
    store_u32(object.data(), 0x1c, address(storage.data() + 0x200));
    store_u32(storage.data(), 0x200 + first_selector * 4U,
              address(storage.data() + 0x300));
    store_u32(storage.data(), 0x300, vector.second_result);
  } else if (vector.address == 0x00411A54U) {
    store_u16(command, 0x04, 2);
    store_u16(command, 0x06, static_cast<std::uint16_t>(vector.mode));
    store_u16(command, 0x08, 0x26);
    store_u16(command, 0x0a,
              static_cast<std::uint16_t>(vector.dde_present));
    fake.search_result = vector.second_result;
  } else if (vector.address == 0x00411B50U) {
    store_u16(command, 0x04, 4);
    store_u32(command, 0x06, vector.mode);
    store_u16(command, 0x0a, 4);
    store_u32(command, 0x0c, vector.dde_present);
    fake.target_result = static_cast<std::uint8_t>(vector.second_result);
  } else if (vector.address == 0x00411C36U) {
    store_u16(command, 0x00, 2);
    store_u16(command, 0x02, static_cast<std::uint16_t>(vector.setup));
    store_u16(command, 0x04, 4);
    store_u32(command, 0x06, vector.version);
    store_u16(command, 0x0a, 4);
    store_u32(command, 0x0c, vector.mode);
    store_u16(command, 0x10, 4);
    store_u32(command, 0x12, vector.dde_present);
    store_u16(command, 0x16, 4);
    store_u32(command, 0x18, vector.first_result);
    fake.mode = static_cast<std::uint8_t>(vector.second_result);
    fake.rectangle_result =
        (vector.second_result >> 8U) & 0xffU;
  } else if (vector.address == 0x004135DEU) {
    store_u16(command, 0x00, 2);
    store_u16(command, 0x02,
              static_cast<std::uint16_t>(vector.setup));
    store_u16(command, 0x04, 0x13);
    store_u16(command, 0x06,
              static_cast<std::uint16_t>(vector.version));
  } else if (vector.address == 0x00414257U) {
    store_u16(command, 0x00, 4);
    store_u32(command, 0x02, vector.setup);
    store_u16(command, 0x06, 4);
    store_u32(command, 0x08, vector.version);
  } else if (vector.address == 0x004157B4U) {
    store_u16(command, 0x00, 0x1e);
    store_u16(command, 0x02,
              static_cast<std::uint16_t>(vector.setup));
    store_u16(command, 0x04, 4);
    store_u32(command, 0x06, vector.version);
  } else if (vector.address == 0x004158AFU) {
    store_u16(command, 0x00, 0x12);
    store_u16(command, 0x02,
              static_cast<std::uint16_t>(vector.setup));
  } else if (vector.address == 0x004177B6U) {
    store_u16(command, 0x00, 0x26);
    store_u16(command, 0x02,
              static_cast<std::uint16_t>(vector.setup));
    store_u16(command, 0x04, 0x4c);
    store_u16(command, 0x06,
              static_cast<std::uint16_t>(vector.version));
  } else if (vector.address == 0x00417535U) {
    store_u16(command, 0x00, 2);
    store_u16(command, 0x02,
              static_cast<std::uint16_t>(vector.version));
    store_u16(command, 0x04, 2);
    store_u16(command, 0x06,
              static_cast<std::uint16_t>(vector.mode));
  } else if (vector.address == 0x00411748U) {
    store_u16(command, 0x00, 0x26);
    store_u16(command, 0x02, static_cast<std::uint16_t>(vector.version));
    fake.runtime_result = vector.first_result;
  } else if (vector.address == 0x004134C9U) {
    store_u16(command, 0x04, 0x0d);
    store_u16(command, 0x06, static_cast<std::uint16_t>(vector.mode));
    store_u16(command, 0x08, 0x2b);
    store_u16(command, 0x0a,
              static_cast<std::uint16_t>(vector.dde_present));
  } else if (vector.address == 0x00413567U) {
    store_u16(command, 0x04, 0x0d);
    store_u16(command, 0x06, static_cast<std::uint16_t>(vector.mode));
  } else if (vector.address == 0x00415CBFU) {
    store_u16(command, 0x00, 2);
    store_u16(command, 0x02, static_cast<std::uint16_t>(vector.setup));
    store_u16(command, 0x04, 0x0e);
    store_u16(command, 0x06, static_cast<std::uint16_t>(vector.version));
    store_u16(command, 0x08, 0x3a);
    store_u16(command, 0x0a, static_cast<std::uint16_t>(vector.mode));
    if (static_cast<std::uint16_t>(vector.setup) != 0x8000U) {
      auto* const action = caocao::native::differential_action_record(
          static_cast<std::uint16_t>(vector.setup));
      std::memset(action, 0, 0x48);
      action[0x2a] = static_cast<std::uint8_t>(vector.dde_present);
    }
  } else if (vector.address == 0x00413A05U ||
             vector.address == 0x00413A5AU ||
             vector.address == 0x00413AB4U ||
             vector.address == 0x00413B07U) {
    store_u16(command, 0x00, static_cast<std::uint16_t>(vector.setup));
    command[0x02] = static_cast<std::uint8_t>(vector.version);
    command[0x03] = static_cast<std::uint8_t>(vector.mode);
    command[0x04] = static_cast<std::uint8_t>(vector.dde_present);
    command[0x05] = static_cast<std::uint8_t>(vector.first_result);
    command[0x06] = static_cast<std::uint8_t>(vector.second_result);
  }
  store_u32(object.data(), 0x0c, address(command));
  caocao::native::set_differential_global_value(
      0x004ac63cU, static_cast<std::uint8_t>(vector.first_result));
  install_handler_probe_dependencies();
}

void setup_condition_handler_vector(
    const Vector& vector, std::array<std::uint8_t, 0x2100>& object,
    std::array<std::uint8_t, 0x400>& storage) {
  fake.record_base = address(storage.data());
  fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
  auto* const command = storage.data() + 0x40;
  store_u16(command, 0x00, static_cast<std::uint16_t>(vector.setup));
  store_u16(command, 0x02, static_cast<std::uint16_t>(vector.dde_present));
  store_u16(command, 0x04, 4);
  store_u32(command, 0x06, vector.version);
  store_u16(command, 0x0a, 0x24);
  store_u16(command, 0x0c, static_cast<std::uint16_t>(vector.mode));
  store_u32(object.data(), 0x0c, address(command));
  caocao::native::write_global_word(0);
  caocao::native::set_differential_global_value(0x004ac63cU, 0);
  caocao::native::store_u32_main_slot_1(
      caocao::native::global_state(), 0);
  std::memset(caocao::native::global_state(), 0, 0x30);
  store_u32(caocao::native::global_state(), 0x0c,
            vector.first_result);
  caocao::native::global_state()[0x07] =
      static_cast<std::uint8_t>(vector.first_result);
  caocao::native::global_state()[0x12] =
      static_cast<std::uint8_t>(vector.first_result);
  if (vector.address == 0x004119E7U) {
    store_u32(command, 0x00, static_cast<std::uint16_t>(vector.setup));
    store_u16(command, 0x02, static_cast<std::uint16_t>(vector.version));
    caocao::native::write_global_set_status_flag_write_and_restore(
        static_cast<std::uint16_t>(vector.dde_present));
    store_u32(storage.data(), 0x00, 0);
    store_u32(storage.data(), 0x04, address(storage.data() + 0x100));
    store_u32(storage.data(), 0x100, vector.first_result);
    store_u32(object.data(), 0x1c, address(storage.data()));
  } else {
    store_u32(object.data(), 0x1c, 0);
  }
  caocao::native::reset_action_command_handler_dependencies();
}
std::string snapshot(const Vector& vector) {
  fake = FakeRuntime{};
  caocao::native::write_global_word(0);
  std::array<std::uint8_t, 0x2100> object{};
  std::array<std::uint8_t, 0x400> storage{};
  std::uint32_t returned = 0;
  caocao::native::sequence_runtime_dependencies() = {
      &free_block, &virtual_8, &virtual_10, &virtual_c, &count_area,
      &dde_available, &dde_send};
  if (vector.address == 0x00410273U) {
    setup_load_vector(vector, object, storage);
    returned = caocao::native::load_sequence_record(
        object.data(), nullptr, storage.data());
  } else if (vector.address == 0x004100A1U) {
    setup_reload_vector(vector, object, storage);
    returned = caocao::native::reload_sequence_entries(
        object.data(), nullptr);
  } else if (vector.address == 0x004105A8U) {
    setup_state_vector(vector, object, storage);
    returned = caocao::native::advance_sequence_frame(
        object.data(), nullptr, static_cast<std::int32_t>(vector.version));
  } else if (vector.address == 0x0041084EU) {
    setup_state_vector(vector, object, storage);
    returned = caocao::native::read_sequence_state(
        object.data(), nullptr, vector.mode,
        static_cast<std::int32_t>(vector.version));
  } else if (vector.address == 0x004112E9U) {
    setup_attribute_vector(vector, object, storage);
    returned = caocao::native::compare_sequence_unit_attribute(
        object.data());
  } else if (vector.address == 0x0041149DU) {
    setup_area_vector(vector, object, storage);
    returned = caocao::native::compare_sequence_area_count(
        object.data());
  } else if (vector.address == 0x004116EEU ||
             vector.address == 0x004117A1U ||
             vector.address == 0x004118D4U ||
             vector.address == 0x004119E7U ||
             vector.address == 0x00411FA5U ||
             vector.address == 0x00411FDCU ||
             vector.address == 0x004142B2U ||
             vector.address == 0x0041431EU ||
             vector.address == 0x00414361U) {
    if (vector.address == 0x004118D4U ||
        vector.address == 0x004119E7U) {
      setup_condition_handler_vector(vector, object, storage);
    } else {
      setup_command_handler_vector(vector, object, storage);
    }
    if (vector.address == 0x004116EEU) {
      returned = caocao::native::sequence_command_mode_byte_match(object.data());
    } else if (vector.address == 0x004117A1U) {
      returned = caocao::native::sequence_command_index_predicate_pairs(object.data());
    } else if (vector.address == 0x004118D4U) {
      returned = caocao::native::compare_sequence_global_value(
          object.data());
    } else if (vector.address == 0x004119E7U) {
      returned = caocao::native::compare_sequence_indexed_value(
          object.data());
    } else if (vector.address == 0x00411FA5U) {
      returned = caocao::native::compare_sequence_command_dword(object.data());
    } else if (vector.address == 0x00411FDCU) {
      returned = caocao::native::validate_sequence_text_operand(object.data());
    } else if (vector.address == 0x004142B2U) {
      returned = caocao::native::store_sequence_command_predicate(
          object.data());
    } else if (vector.address == 0x0041431EU) {
      returned = caocao::native::apply_sequence_dialog_word(object.data());
    } else {
      returned = caocao::native::store_sequence_command_dword(object.data());
    }  } else if (vector.address == 0x0044C8E6U) {
    setup_count_vector(vector, object, storage);
    returned = caocao::native::count_sequence_area(
        nullptr, nullptr, vector.dde_present, vector.first_result,
        vector.version & 0xffffU, vector.version >> 16U,
        vector.mode & 0xffffU, vector.mode >> 16U);
  } else if (vector.address == 0x0044C38BU) {
    setup_unit_name_select_vector(vector, object, storage);
    const auto* const output = reinterpret_cast<std::uint16_t*>(
        object.data() + 0x38);
    returned = caocao::native::select_configured_unit_name(
                   nullptr, nullptr, const_cast<std::uint16_t*>(output),
                   vector.setup) == output
                   ? 0U : 1U;
  } else if (vector.address == 0x004109EFU) {
    fake.record_base = address(storage.data());
    fake.record_end = fake.record_base + static_cast<std::uint32_t>(storage.size());
    store_u32(object.data(), 0x0c, address(storage.data() + 0x40));
    store_u16(storage.data(), 0x40,
              static_cast<std::uint16_t>(vector.setup));
    fake.virtual_10_result = vector.first_result;
    fake.virtual_c_result = vector.second_result;
    caocao::native::sequence_command_dispatch_dependencies().handlers.fill(
        &fallback_command);
    if (vector.setup >= 2U && vector.setup <= 0x6bU) {
      caocao::native::sequence_command_dispatch_dependencies()
          .handlers[vector.setup - 2U] = &selected_command;
    }
    returned = caocao::native::dispatch_sequence_command(
        object.data());
  } else if (vector.address == 0x00411A54U ||
             vector.address == 0x00411B50U ||
             vector.address == 0x00411C36U ||
             vector.address == 0x00411D63U ||
             vector.address == 0x00411D8EU ||
             vector.address == 0x004121EDU ||
             vector.address == 0x004135DEU ||
             vector.address == 0x00414257U ||
             vector.address == 0x004157B4U ||
             vector.address == 0x004158AFU ||
             vector.address == 0x004172BBU ||
             vector.address == 0x00417535U ||
             vector.address == 0x004177B6U ||
             vector.address == 0x004176BCU ||
             vector.address == 0x00413BD1U ||
             vector.address == 0x00413C0EU ||
             vector.address == 0x00411748U ||
             vector.address == 0x004134C9U ||
             vector.address == 0x00413567U ||
             vector.address == 0x00415CBFU ||
             vector.address == 0x00413A05U ||
             vector.address == 0x00413A5AU ||
             vector.address == 0x00413AB4U ||
             vector.address == 0x00413B07U) {
    setup_action_handler_vector(vector, object, storage);
    if (vector.address == 0x00411A54U) {
      returned = caocao::native::sequence_action_search(
          object.data());
    } else if (vector.address == 0x00411B50U) {
      returned = caocao::native::sequence_action_target_match(
          object.data());
    } else if (vector.address == 0x00411C36U) {
      returned = caocao::native::sequence_action_rectangle_match(
          object.data());
    } else if (vector.address == 0x00411D63U) {
      returned = caocao::native::call_fixed_state_and_compare_five(
          object.data());
    } else if (vector.address == 0x00411D8EU) {
      returned = caocao::native::call_fixed_state_and_compare_six(
          object.data());
    } else if (vector.address == 0x004121EDU) {
      returned = caocao::native::set_scenario_mode_main(object.data());
    } else if (vector.address == 0x004135DEU) {
      returned = caocao::native::apply_action_record_byte_main(
          object.data());
    } else if (vector.address == 0x00414257U) {
      returned = caocao::native::configure_fixed_pair(object.data());
    } else if (vector.address == 0x004157B4U) {
      returned = caocao::native::select_fixed_direct_sound_main(
          object.data());
    } else if (vector.address == 0x004158AFU) {
      returned = caocao::native::apply_runtime_mode_value(
          object.data());
    } else if (vector.address == 0x004172BBU) {
      returned = caocao::native::release_indexed_fixed_entries(
          object.data());
    } else if (vector.address == 0x00417535U) {
      returned = caocao::native::request_dialog_pause_actions(
          object.data());
    } else if (vector.address == 0x004177B6U) {
      returned = caocao::native::apply_fixed_command_pair(
          object.data());
    } else if (vector.address == 0x004176BCU) {
      returned = caocao::native::release_fixed_entry(object.data());
    } else if (vector.address == 0x00413BD1U) {
      returned = caocao::native::copy_sequence_text_to_fixed(
          object.data());
    } else if (vector.address == 0x00413C0EU) {
      returned = caocao::native::apply_fixed_state_text_in_mode_three(
          object.data());
    } else if (vector.address == 0x00411748U) {
      returned = caocao::native::compare_sequence_runtime_word(
          object.data());
    } else if (vector.address == 0x004134C9U) {
      returned = caocao::native::configure_status_position(
          object.data());
    } else if (vector.address == 0x00413567U) {
      returned =
          caocao::native::configure_status_position_without_y(
              object.data());
    } else if (vector.address == 0x00415CBFU) {
      returned = caocao::native::compare_unit_configuration_byte(
          object.data());
    } else if (vector.address == 0x00413A05U) {
      returned = caocao::native::present_sequence_text(
          object.data());
    } else if (vector.address == 0x00413A5AU) {
      returned = caocao::native::present_sequence_wrapped_text(
          object.data());
    } else if (vector.address == 0x00413AB4U) {
      returned = caocao::native::present_sequence_notice_text(
          object.data());
    } else {
      returned = caocao::native::present_sequence_dialog_text(
          object.data());
    }
  } else if (vector.address == 0x00413652U) {
    returned = caocao::native::reset_status_objects_command();
  } else if (vector.address == 0x004175E8U) {
    returned = caocao::native::finalize_fixed_command_state();
  } else if (vector.address == 0x004176A8U) {
    returned = caocao::native::restore_fixed_command_state();
  } else if (vector.address == 0x00415771U) {
    caocao::native::set_differential_global_value(
        0x004ac63cU, static_cast<std::uint8_t>(vector.first_result));
    returned = caocao::native::cleanup_inactive_units_in_mode_three();
  } else if (vector.address == 0x00416C97U) {
    returned = caocao::native::clear_fixed_command_state();
  } else if (vector.address == 0x00413EBDU) {
    caocao::native::set_differential_global_value(
        0x004ac63cU, static_cast<std::uint8_t>(vector.first_result));
    returned = caocao::native::render_status_in_mode_two();
  } else {
    setup_compare_vector(vector, object, storage);
    returned = caocao::native::compare_sequence_dword(object.data());
  }

  std::ostringstream output;
  output << vector.case_name << '\t' << hex8(vector.address) << '\t'
         << hex8(returned) << "\treturn=" << hex8(returned)
         << ";flag=" << hex8(load_u32(object.data(), 0x34))
         << ";store=" << offset_text(load_u32(object.data(), 0x20))
         << ";span=" << hex8(load_u32(object.data(), 0x30))
         << ";ready=" << hex8(load_u32(object.data(), 0x28))
         << ";count=" << hex8(load_u32(object.data(), 0x24))
         << ";cursor=" << offset_text(load_u32(object.data(), 0x0c))
         << ";word10=" << hex8(load_u32(object.data(), 0x10))
         << ";entry14=" << hex8(load_u32(object.data(), 0x14))
         << ";index04=" << hex8(load_u32(object.data(), 0x04))
         << ";offset08=" << hex8(load_u32(object.data(), 0x08))
         << ";clear2c=" << hex8(load_u32(object.data(), 0x2c))
         << ";slot0038=" << hex8(load_u32(object.data(), 0x38))
         << ";slot003c=" << hex8(load_u32(object.data(), 0x3c))
         << ";field2038=" << hex8(load_u32(object.data(), 0x2038))
         << ";field203c=" << hex8(load_u32(object.data(), 0x203c))
         << ";global772=" << hex8(caocao::native::read_global_word())
         << ";freed=[";
  for (std::size_t index = 0; index < fake.freed.size(); ++index) {
    if (index != 0) output << ',';
    output << offset_text(fake.freed[index]);
  }
  output << "];dde=[";
  for (std::size_t index = 0; index < fake.dde_payloads.size(); ++index) {
    if (index != 0) output << ',';
    output << '"' << fake.dde_payloads[index] << '"';
  }
  output << "];virtual_calls=" << fake.virtual_8_index << ";area=[";
  for (std::size_t index = 0; index < fake.area_calls.size(); ++index) {
    if (index != 0) output << ',';
    for (std::size_t argument = 0; argument < 6; ++argument) {
      if (argument != 0) output << ':';
      output << hex8(fake.area_calls[index][argument]);
    }
  }
  output << ']';
  output << ";handlers=[S";
  for (const auto& call : fake.search_calls) {
    output << ':' << hex8(call[0]) << ':' << hex8(call[1]) << ':'
           << hex8(call[2]);
  }
  output << ";T";
  for (const auto& call : fake.target_calls) {
    output << ':' << hex8(call[0]) << ':' << hex8(call[1]) << ':'
           << hex8(call[2]);
  }
  output << ";C";
  for (const auto& call : fake.status_calls) {
    output << ':' << hex8(static_cast<std::uint32_t>(call[0])) << ':'
           << hex8(static_cast<std::uint32_t>(call[1])) << ':'
           << hex8(static_cast<std::uint32_t>(call[2]));
  }
  output << "];runtime=[";
  for (std::size_t index = 0; index < fake.runtime_calls.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.runtime_calls[index].first) << ':'
           << hex_bytes(fake.runtime_calls[index].second);
  }
  output << "];display=[";
  for (std::size_t index = 0; index < fake.display_calls.size(); ++index) {
    if (index != 0) output << ',';
    output << hex_bytes(fake.display_calls[index].first) << ':'
           << hex8(fake.display_calls[index].second[0]) << ':'
           << hex8(fake.display_calls[index].second[1]);
  }
  output << "];notice=[";
  for (std::size_t index = 0; index < fake.notice_calls.size(); ++index) {
    if (index != 0) output << ',';
    output << hex_bytes(fake.notice_calls[index]);
  }
  output << "];dialog=[";
  for (std::size_t index = 0; index < fake.dialog_calls.size(); ++index) {
    if (index != 0) output << ',';
    output << hex_bytes(fake.dialog_calls[index]);
  }
  output << "];rect=[";
  for (std::size_t index = 0; index < fake.rectangle_calls.size(); ++index) {
    if (index != 0) output << ',';
    for (std::size_t argument = 0; argument < 5; ++argument) {
      if (argument != 0) output << ':';
      output << hex8(fake.rectangle_calls[index][argument]);
    }
  }
  output << "]R=" << fake.resets;
  output << ";stateCalls=" << fake.call_main_slot_1 << ':' << fake.call_main_slot_2
         << ':' << fake.clear_fake_runtime << ':' << fake.finalize_fake_runtime
         << ':' << fake.restore_fake_runtime;
  output << ";modes=[";
  for (std::size_t index = 0; index < fake.scenario_modes.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.scenario_modes[index]);
  }
  output << "];indexedReleases=[";
  for (std::size_t index = 0; index < fake.indexed_releases.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.indexed_releases[index]);
  }
  output << "];fixedReleases=[";
  for (std::size_t index = 0; index < fake.fixed_releases.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.fixed_releases[index]);
  }
  output << "];fixedApply=[";
  for (std::size_t index = 0; index < fake.fixed_applied_texts.size(); ++index) {
    if (index != 0) output << ',';
    output << hex_bytes(fake.fixed_applied_texts[index]);
  }
  output << "];fixedCopy=[";
  for (std::size_t index = 0; index < fake.fixed_copied_texts.size(); ++index) {
    if (index != 0) output << ',';
    output << hex_bytes(fake.fixed_copied_texts[index]);
  }
  output << ']';
  output << ";extraCalls=" << fake.cleanup_main << ':'
         << fake.render_main << ':' << fake.fade_main;
  output << ";fixedPair=[";
  for (std::size_t index = 0; index < fake.fixed_snapshot_slot_1.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.fixed_snapshot_slot_1[index][0]) << ':'
           << hex8(fake.fixed_snapshot_slot_1[index][1]);
  }
  output << "];windowPair=[";
  for (std::size_t index = 0; index < fake.window_snapshot.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.window_snapshot[index][0]) << ':'
           << hex8(fake.window_snapshot[index][1]);
  }
  output << "];runtimeModes=[";
  for (std::size_t index = 0; index < fake.runtime_modes_main.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.runtime_modes_main[index]);
  }
  output << "];soundPair=[";
  for (std::size_t index = 0; index < fake.sound_snapshot.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.sound_snapshot[index][0]) << ':'
           << hex8(fake.sound_snapshot[index][1]);
  }
  output << "];commandPair=[";
  for (std::size_t index = 0; index < fake.fixed_snapshot_slot_2.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.fixed_snapshot_slot_2[index][0]) << ':'
           << hex8(fake.fixed_snapshot_slot_2[index][1]);
  }
  output << "];actionByte=[";
  for (std::size_t index = 0; index < fake.action_bytes_snapshot.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.action_bytes_snapshot[index][0]) << ':'
           << hex8(fake.action_bytes_snapshot[index][1]);
  }
  output << ']';
  output << ';' << 'p' << 'a' << 'u' << 's' << 'e' << 'P' << 'a'
         << 'i' << 'r' << '=' << '[';
  for (std::size_t index = 0; index < fake.pause_pairs.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.pause_pairs[index][0]) << ':'
           << hex8(fake.pause_pairs[index][1]);
  }
  output << ']';
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << snapshot(vector) << '\n';
  }
  caocao::native::reset_tile_lookup_dependencies();
  caocao::native::reset_sequence_command_dispatch_dependencies();
  caocao::native::reset_sequence_runtime_dependencies();
  return 0;
}
