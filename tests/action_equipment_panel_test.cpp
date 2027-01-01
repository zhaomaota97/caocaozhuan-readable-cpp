#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::uint32_t checks = 0;
std::string events;
std::uint32_t additions = 0;
std::array<std::uint32_t, 9> default_action_request{};

void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}

void event(const std::string& text) { events += text + '/'; }

void* __stdcall get_missing_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  return nullptr;
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  return id == 0x521 ? reinterpret_cast<void*>(0x00700000U) : nullptr;
}

void __cdecl refresh_fixed() noexcept { event("r"); }

void __fastcall init_list(void*, void*, std::uint32_t count,
                          const std::uint32_t* values) noexcept {
  event("l=" + std::to_string(count) + ':' + std::to_string(values[0]) +
        ':' + std::to_string(values[1]));
}

void __fastcall populate(void*, void*) noexcept { event("p"); }

void __fastcall add_slot(void*, void*, std::uint32_t row,
                         std::uint32_t slot) noexcept {
  ++additions;
  event("a=" + std::to_string(row) + ':' + std::to_string(slot));
}

void __fastcall layout(void*, void*) noexcept { event("y"); }

void __fastcall select(void*, void*, std::uint32_t row,
                       std::uint32_t enabled) noexcept {
  event("z=" + std::to_string(row) + ':' + std::to_string(enabled));
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("m=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(message) + ':' + std::to_string(wparam) + ':' +
        std::to_string(lparam));
  return 0;
}

std::intptr_t __stdcall capture_default_action_request(
    void*, std::uint32_t message, std::uintptr_t, std::intptr_t lparam) noexcept {
  if (message == 0x1007U) {
    const auto* const request = reinterpret_cast<const std::uint32_t*>(lparam);
    std::copy_n(request, default_action_request.size(),
                default_action_request.begin());
  }
  return 1;
}

void seed_table(std::uint32_t action_class, std::uint32_t pattern) {
  std::size_t count = 0;
  auto* const table = differential_action_equipment_table(count);
  std::fill(table, table + count, 0U);
  for (std::uint32_t slot = 0; slot < 0x44U; ++slot) {
    table[slot * 0x46U + 0x11U + action_class] =
        static_cast<std::uint8_t>(slot + pattern);
  }
}

void seed_selection(std::uint32_t selected, std::uint32_t action_index,
                    std::uint8_t action_class, std::uint8_t level) {
  set_selected_action_list_index(selected);
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    set_differential_game_lookup_value(0x004B6CF0U + index * 4U,
                                       0xFFFFFFFFU);
  }
  if (selected < 0x200U) {
    set_differential_game_lookup_value(0x004B6CF0U + selected * 4U,
                                       action_index);
  }
  auto* const record = differential_action_record(action_index);
  std::fill(record, record + 0x48U, 0U);
  record[0x2B] = action_class;
  record[0x2C] = level;
}

}  // namespace

int main() {
  auto& panel = action_equipment_panel_dependencies();
  panel.get_dlg_item = &get_item;
  panel.refresh_fixed_object = &refresh_fixed;
  auto& object = action_equipment_object_dependencies();
  object.initialize_list = &init_list;
  object.populate_list = &populate;
  object.add_slot = &add_slot;
  object.refresh_layout = &layout;
  object.select_row = &select;
  object.send_message = &send_message;

  events.clear();
  refresh_action_equipment_panel(
      reinterpret_cast<void*>(0x00600000U));
  expect(events == "g=1313/r/");

  reset_action_equipment_panel_dependencies();
  panel.get_dlg_item = &get_missing_item;
  events.clear();
  refresh_action_equipment_panel(nullptr);
  expect(events == "g=1313/");

  std::size_t table_size = 0;
  auto* const table = differential_action_equipment_table(table_size);
  expect(table_size == 0x44U * 0x46U);
  set_native_image_mapped(true);
  expect(differential_action_equipment_table(table_size) ==
         reinterpret_cast<std::uint8_t*>(0x004AF4C0U));
  set_native_image_mapped(false);
  table[0x11U + 5U] = 0xA5U;
  expect(action_equipment_slot_byte(table, nullptr, 5U) == 0xA5U);

  events.clear();
  additions = 0U;
  seed_table(2U, 1U);
  seed_selection(1U, 0U, 2U, 5U);
  std::array<std::uint8_t, 0x60> fixed_object{};
  refresh_action_equipment_object(fixed_object.data(), nullptr);
  expect(additions == 5U);
  expect(events.find("l=2:0:2/p/") == 0U);
  expect(events.find("a=0:1/") != std::string::npos);
  expect(events.find("a=0:4/") != std::string::npos);
  expect(events.find("a=0:5/") == std::string::npos);
  expect(events.find("y/z=0:0/") != std::string::npos);

  events.clear();
  additions = 0U;
  fixed_object[0x14] = 1U;
  const auto window = static_cast<std::uintptr_t>(0x00610000U);
  std::copy_n(reinterpret_cast<const std::uint8_t*>(&window), sizeof(window),
              fixed_object.data() + 0x10);
  seed_selection(0xFFFFU, 0U, 2U, 5U);
  refresh_action_equipment_object(fixed_object.data(), nullptr);
  expect(additions == 0U);
  expect(events.find("m=6356992:4105:0:0/") == 0U);

  reset_action_equipment_object_dependencies();
  const auto& defaults = action_equipment_object_dependencies();
  expect(defaults.initialize_list != nullptr);
  expect(defaults.populate_list != nullptr);
  expect(defaults.add_slot != nullptr);
  expect(defaults.refresh_layout != nullptr);
  expect(defaults.select_row != nullptr);

  std::array<std::uint8_t, 0x40> default_object{};
  const auto default_window = static_cast<std::uintptr_t>(0x00630000U);
  std::copy_n(reinterpret_cast<const std::uint8_t*>(&default_window),
              sizeof(default_window), default_object.data() + 0x10);
  const auto previous_send_message = get_send_message_entry();
  set_send_message_entry(&capture_default_action_request);
  defaults.add_slot(default_object.data(), nullptr, 0x1234U, 5U);
  set_send_message_entry(previous_send_message);
  expect(default_action_request[1] == 0x34U);
  expect(default_action_request[8] ==
         static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
             table + 5U * 0x46U)));

  reset_action_equipment_panel_dependencies();
  std::cout << "O\n";
  return 0;
}
