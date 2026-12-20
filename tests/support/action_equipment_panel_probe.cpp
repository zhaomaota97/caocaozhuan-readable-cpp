#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t selected = 0;
  std::uint32_t action_index = 0;
  std::uint32_t object_count = 0;
  std::uint32_t window = 0;
  std::uint32_t found = 0;
  std::uint32_t action_class = 0;
  std::uint32_t level = 0;
  std::uint32_t pattern = 0;
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open equipment vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 10U) throw std::runtime_error("bad equipment row");
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.selected = number(fields[2]);
    vector.action_index = number(fields[3]);
    vector.object_count = number(fields[4]);
    vector.window = number(fields[5]);
    vector.found = number(fields[6]);
    vector.action_class = number(fields[7]);
    vector.level = number(fields[8]);
    vector.pattern = number(fields[9]);
    vectors.push_back(vector);
  }
  return vectors;
}

const Vector* current = nullptr;
std::string events;

void event(const std::string& text) { events += text + '/'; }

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  return current->found != 0U
      ? reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00700000U))
      : nullptr;
}

void __cdecl refresh_fixed() noexcept {
  std::size_t byte_count = 0;
  auto* const object = differential_global_object_4b6c78(byte_count);
  (void)byte_count;
  refresh_action_equipment_object_4658c0(object, nullptr);
}

void __fastcall init_list(void*, void*, std::uint32_t count,
                          const std::uint32_t* values) noexcept {
  event("l=" + std::to_string(count) + ':' + std::to_string(values[0]) +
        ':' + std::to_string(values[1]));
}

void __fastcall populate(void*, void*) noexcept { event("p"); }

void __fastcall add_slot(void*, void*, std::uint32_t row,
                         std::uint32_t slot) noexcept {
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
  event("m=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex8(message) +
        ':' + hex8(static_cast<std::uint32_t>(wparam)) + ':' +
        hex8(static_cast<std::uint32_t>(lparam)));
  return 0;
}

void install_hooks() {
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
}

std::uint32_t fnv1a(const std::uint8_t* data, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= data[index];
    hash *= 16777619U;
  }
  return hash;
}

void seed(const Vector& vector) {
  current = &vector;
  events.clear();
  set_selected_action_list_index_4b7504(vector.selected);
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    set_differential_game_lookup_value(0x004B6CF0U + index * 4U,
                                       0xFFFFFFFFU);
  }
  if (vector.selected < 0x200U) {
    set_differential_game_lookup_value(
        0x004B6CF0U + vector.selected * 4U, vector.action_index);
  }
  auto* const record = differential_action_record_4a1b68(vector.action_index);
  std::fill(record, record + 0x48U, 0U);
  record[0x2B] = static_cast<std::uint8_t>(vector.action_class);
  record[0x2C] = static_cast<std::uint8_t>(vector.level);

  std::size_t table_size = 0;
  auto* const table = differential_action_equipment_table_4af4c0(table_size);
  std::fill(table, table + table_size, 0U);
  for (std::uint32_t slot = 0; slot < 0x44U; ++slot) {
    table[slot * 0x46U + 0x11U + vector.action_class] =
        static_cast<std::uint8_t>(slot + vector.pattern);
  }

  std::size_t object_size = 0;
  auto* const object = differential_global_object_4b6c78(object_size);
  if (object_size != 0x60U) throw std::runtime_error("bad fixed object size");
  std::fill(object, object + object_size, 0U);
  object[0x14] = static_cast<std::uint8_t>(vector.object_count);
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::copy_n(reinterpret_cast<const std::uint8_t*>(&window), sizeof(window),
              object + 0x10);
}

std::string run(const Vector& vector) {
  seed(vector);
  std::array<std::uint8_t, 0x60> object{};
  object[0x14] = static_cast<std::uint8_t>(vector.object_count);
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::copy_n(reinterpret_cast<const std::uint8_t*>(&window), sizeof(window),
              object.data() + 0x10);
  if (vector.operation == "panel") {
    refresh_action_equipment_panel_478615(
        reinterpret_cast<void*>(0x00600000U));
  } else {
    refresh_action_equipment_object_4658c0(object.data(), nullptr);
  }
  return "name=" + vector.name + " selected=" + hex8(
      selected_action_list_index_4b7504()) + " object=" +
      hex8(fnv1a(object.data(), object.size())) + " events=" + events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install_hooks();
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    reset_action_equipment_object_dependencies();
    reset_action_equipment_panel_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
