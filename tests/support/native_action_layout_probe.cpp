#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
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
  std::uint32_t operation = 0;
  std::uint32_t object_window = 0;
  std::uint32_t old_present = 0;
  std::uint32_t count = 0;
  std::uint32_t seed = 0;
  std::int32_t message_result = 0;
  std::int32_t client_width = 0;
};

struct Trace {
  std::vector<std::uint32_t> freed;
  std::vector<std::uint32_t> allocation_sizes;
  alignas(4) std::array<std::uint32_t, 64> allocation{};
  std::array<std::uint32_t, 9> request{};
  std::uint32_t message_calls = 0;
  std::array<std::uint32_t, 256> message_widths{};
  std::array<std::uint32_t, 256> preferred_widths{};
  std::vector<std::uint32_t> resized_indices;
  std::vector<std::uint32_t> resized_widths;
  std::vector<std::int32_t> show_commands;
  std::int32_t client_width = 0;
  std::uint32_t client_rect_calls = 0;
  std::vector<std::uint32_t> update_rebuilds;
  std::vector<std::uint32_t> inserted_indices;
  std::vector<std::uintptr_t> inserted_records;
  std::vector<std::uint32_t> stored_values;
  std::uint32_t relayouts = 0;
  std::uint32_t forced_sounds = 0;
  std::uint32_t selection_message_calls = 0;
  std::uint32_t construction_base_calls = 0;
  std::uint32_t construction_count = 0;
  std::vector<std::uint32_t> construction_values;
  std::string dialog_order;
  std::vector<void*> dialog_objects;
  void* dialog_instance = nullptr;
  void* dialog_parent = nullptr;
  std::vector<std::array<std::uintptr_t, 5>> dialog_dispatches;
  std::intptr_t dialog_dispatch_result = 0;
  std::vector<std::array<std::intptr_t, 2>> dialog_ends;
  std::vector<std::array<std::intptr_t, 2>> dialog_selections;
};

Trace trace;
std::int32_t active_message_result = 0;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

std::string hex2(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<std::uint32_t>(value);
  return stream.str();
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 8U) throw std::runtime_error("bad layout row");
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(fields[1]);
    vector.object_window = number(fields[2]);
    vector.old_present = number(fields[3]);
    vector.count = number(fields[4]);
    vector.seed = number(fields[5]);
    vector.message_result = static_cast<std::int32_t>(number(fields[6]));
    vector.client_width = static_cast<std::int32_t>(number(fields[7]));
    vectors.push_back(vector);
  }
  return vectors;
}

std::uint32_t __cdecl allocate_heap_block(std::uint32_t size) noexcept {
  trace.allocation_sizes.push_back(size);
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      trace.allocation.data()));
}

void __cdecl free_heap_block(std::uint32_t block) noexcept {
  trace.freed.push_back(block);
}

std::intptr_t __stdcall send_message(
    void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  ++trace.message_calls;
  if (message == 0x101dU) {
    return static_cast<std::intptr_t>(trace.message_widths[wparam & 0xffU]);
  }
  if (message == 0x101eU) {
    trace.resized_indices.push_back(static_cast<std::uint32_t>(wparam));
    trace.resized_widths.push_back(static_cast<std::uint32_t>(lparam));
    return 1;
  }
  if (message == 0x1009U) {
    ++trace.selection_message_calls;
    return 1;
  }
  if (message == 0x1007U) {
    const auto* const request =
        reinterpret_cast<const std::uint32_t*>(lparam);
    std::copy_n(request, trace.request.size(), trace.request.begin());
  }
  return active_message_result;
}

std::uint32_t __fastcall layout_width(
    void*, void*, std::uint32_t index) noexcept {
  return trace.preferred_widths[index & 0xffU];
}

std::int32_t __stdcall client_rect(
    void*, caocao::native::ActionListRectangle* rectangle) noexcept {
  ++trace.client_rect_calls;
  *rectangle = {0, 0, trace.client_width, 0};
  return 1;
}

std::int32_t __stdcall show_window(void*, std::int32_t command) noexcept {
  trace.show_commands.push_back(command);
  return 1;
}

std::uint32_t update_count = 0;
std::uint32_t update_seed = 0;

std::uint32_t __cdecl update_rebuild_records_counted() noexcept {
  trace.update_rebuilds.push_back(0xffffffffU);
  for (std::uint32_t index = 0; index < update_count; ++index) {
    caocao::native::set_differential_game_lookup_value(
        0x004b6cf0U + index * 4U,
        (update_seed + index * 3U) & 0x1ffU);
  }
  return update_count;
}

std::uint32_t __cdecl update_rebuild_identities(
    std::uint32_t selector) noexcept {
  trace.update_rebuilds.push_back(selector);
  for (std::uint32_t index = 0; index < update_count; ++index) {
    caocao::native::set_differential_game_lookup_value(
        0x004b6cf0U + index * 4U,
        (update_seed + index * 3U) & 0x1ffU);
  }
  return update_count;
}

bool __fastcall update_insert_record(
    void*, void*, std::uint32_t index, const void* record) noexcept {
  trace.inserted_indices.push_back(index);
  trace.inserted_records.push_back(reinterpret_cast<std::uintptr_t>(record));
  return true;
}

void __fastcall update_store_selection(
    void*, void*, std::uint32_t value, std::uint32_t) noexcept {
  trace.stored_values.push_back(value);
}

void __fastcall update_relayout(void*, void*) noexcept {
  ++trace.relayouts;
}

void __fastcall play_forced_sound(void*, void*, std::int32_t) noexcept {
  ++trace.forced_sounds;
}

void* __fastcall initialize_action_base(void* object, void*) noexcept {
  ++trace.construction_base_calls;
  static_cast<std::uint8_t*>(object)[0x30U] = 0x6bU;
  return object;
}

void __fastcall assign_action_construction_layout(
    void*, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  trace.construction_count = count;
  trace.construction_values.assign(values, values + count);
}

void* __fastcall construct_dialog_panel(void* object, void*) noexcept {
  trace.dialog_order.push_back('c');
  trace.dialog_objects.push_back(object);
  return object;
}

std::intptr_t __fastcall open_dialog_panel(
    void* object, void*, void* instance, void* parent) noexcept {
  trace.dialog_order.push_back('o');
  trace.dialog_objects.push_back(object);
  trace.dialog_instance = instance;
  trace.dialog_parent = parent;
  return 0;
}

void __fastcall destroy_dialog_panel(void* object) noexcept {
  trace.dialog_order.push_back('d');
  trace.dialog_objects.push_back(object);
}

std::intptr_t __fastcall dispatch_dialog_message(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  trace.dialog_dispatches.push_back({
      reinterpret_cast<std::uintptr_t>(object),
      reinterpret_cast<std::uintptr_t>(window),
      message, wparam, static_cast<std::uintptr_t>(lparam)});
  return trace.dialog_dispatch_result;
}

std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  trace.dialog_ends.push_back({
      reinterpret_cast<std::intptr_t>(window), result});
  return 1;
}

void __fastcall set_dialog_selection(
    void* object, void*, std::int32_t selector) noexcept {
  trace.dialog_selections.push_back({
      reinterpret_cast<std::intptr_t>(object), selector});
}

std::string run(const Vector& vector) {
  trace = {};
  active_message_result = vector.message_result;
  trace.client_width = vector.client_width;
  alignas(4) std::array<std::uint8_t, 0x80> object{};
  for (std::uint32_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(index * 7U + 3U);
  }

  if (vector.operation == 0x00463cfbU) {
    const auto previous = vector.old_present != 0U ? 0x12345678U : 0U;
    std::memcpy(object.data() + 0x18U, &previous, sizeof(previous));
    std::array<std::uint32_t, 64> values{};
    for (std::uint32_t index = 0; index < vector.count; ++index) {
      values[index] = vector.seed + index * 0x01010101U;
    }
    caocao::native::assign_action_layout_array_463cfb(
        object.data(), nullptr, static_cast<std::uint8_t>(vector.count),
        values.data());
    std::uint32_t pointer = 0;
    std::memcpy(&pointer, object.data() + 0x18U, sizeof(pointer));
    std::string output = std::string{"name="} + vector.name;
    output += " free=" + std::to_string(trace.freed.size());
    if (!trace.freed.empty()) output += ":" + hex8(trace.freed.front());
    output += " alloc=";
    output += trace.allocation_sizes.empty()
                  ? std::string{"none"}
                  : std::to_string(trace.allocation_sizes.front());
    output += " count=" + hex2(object[0x14U]);
    output += " adjacent=" + hex2(object[0x15U]) + hex2(object[0x16U]) +
              hex2(object[0x17U]);
    const auto allocation = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(trace.allocation.data()));
    output += " pointer=";
    output += pointer == 0U ? "none" : pointer == allocation ? "heap" : "other";
    output += " values=";
    for (std::uint32_t index = 0; index < vector.count; ++index) {
      output += hex8(trace.allocation[index]);
    }
    return output;
  }

  if (vector.operation == 0x00463d83U) {
    const auto window = static_cast<std::uintptr_t>(vector.object_window);
    std::memcpy(object.data() + 0x10U, &window, sizeof(window));
    const auto record = static_cast<std::uintptr_t>(
        0x004a0000U + ((vector.seed & 0xffU) * 0x48U));
    const auto result = caocao::native::insert_action_request_463d83(
        object.data(), nullptr, vector.seed,
        reinterpret_cast<const void*>(record));
    std::string output = std::string{"name="} + vector.name;
    output += " calls=" + std::to_string(trace.message_calls);
    output += " result=" + std::to_string(result ? 1 : 0);
    output += " request=";
    for (const auto value : trace.request) output += hex8(value);
    return output;
  }

  if (vector.operation == 0x004640cdU) {
    const auto window = static_cast<std::uintptr_t>(vector.object_window);
    std::memcpy(object.data() + 0x10U, &window, sizeof(window));
    object[0x14] = static_cast<std::uint8_t>(vector.count);
    for (std::uint32_t index = 0; index < vector.count; ++index) {
      trace.message_widths[index] = 10U + index * 10U;
      trace.preferred_widths[index] = 10U + index * 10U;
    }
    caocao::native::relayout_action_panel_4640cd(object.data(), nullptr);
    std::string output = std::string{"name="} + vector.name;
    output += " rects=" + std::to_string(trace.client_rect_calls);
    output += " show=";
    for (const auto command : trace.show_commands) {
      output += std::to_string(command);
    }
    output += " resize=";
    for (std::size_t index = 0; index < trace.resized_indices.size();
         ++index) {
      output += std::to_string(trace.resized_indices[index]);
      output += ":";
      output += std::to_string(trace.resized_widths[index]);
      output += index + 1U == trace.resized_indices.size() ? "" : ",";
    }
    return output;
  }

  if (vector.operation == 0x00479d12U) {
    const auto mode = vector.old_present;
    const auto selector = static_cast<std::uint32_t>(vector.message_result);
    const auto selected = vector.object_window;
    std::memcpy(object.data() + 0x54U, &mode, sizeof(mode));
    std::memcpy(object.data() + 0x58U, &selector, sizeof(selector));
    std::memcpy(object.data() + 0x1cU, &selected, sizeof(selected));
    update_count = vector.count;
    update_seed = vector.seed;
    caocao::native::update_action_panel_layout_479d12(
        object.data(), nullptr);
    std::string output = std::string{"name="} + vector.name + " rebuild=";
    for (std::size_t index = 0; index < trace.update_rebuilds.size(); ++index) {
      output += hex8(trace.update_rebuilds[index]);
      if (index + 1U != trace.update_rebuilds.size()) output += ",";
    }
    output += " insert=";
    const auto record_base = reinterpret_cast<std::uintptr_t>(
        caocao::native::differential_action_record_4a1b68(0U));
    for (std::size_t index = 0; index < trace.inserted_indices.size(); ++index) {
      output += std::to_string(trace.inserted_indices[index]);
      output += ":" + hex8(static_cast<std::uint32_t>(
          trace.inserted_records[index] - record_base));
      if (index + 1U != trace.inserted_indices.size()) output += ",";
    }
    output += " store=";
    for (std::size_t index = 0; index < trace.stored_values.size(); ++index) {
      output += hex8(trace.stored_values[index]);
      if (index + 1U != trace.stored_values.size()) output += ",";
    }
    output += " relayout=" + std::to_string(trace.relayouts);
    return output;
  }

  if (vector.operation == 0x0047ae51U) {
    caocao::native::set_differential_game_lookup_value(0x004b6cf0U, 0U);
    const auto initial = vector.old_present;
    const auto selected = vector.object_window;
    const auto selector = vector.message_result;
    std::memcpy(object.data() + 0x58U, &initial, sizeof(initial));
    std::memcpy(object.data() + 0x1cU, &selected, sizeof(selected));
    update_count = vector.count;
    update_seed = vector.seed;
    caocao::native::set_action_panel_selection_47ae51(
        object.data(), nullptr, selector);
    std::uint32_t final_selector = 0;
    std::memcpy(&final_selector, object.data() + 0x58U,
                sizeof(final_selector));
    std::string output = std::string{"name="} + vector.name;
    output += " sound=" + std::to_string(trace.forced_sounds);
    output += " message=" + std::to_string(trace.selection_message_calls);
    output += " selector=" + hex8(final_selector);
    output += " rebuild=";
    for (std::size_t index = 0; index < trace.update_rebuilds.size(); ++index) {
      output += hex8(trace.update_rebuilds[index]);
      if (index + 1U != trace.update_rebuilds.size()) output += ",";
    }
    output += " insert=" + std::to_string(trace.inserted_indices.size());
    output += " relayout=" + std::to_string(trace.relayouts);
    return output;
  }

  if (vector.operation == 0x00479c45U) {
    object.fill(0xa5U);
    void* const result =
        caocao::native::initialize_action_panel_object_479c45(
            object.data(), nullptr);
    std::uint32_t vtable = 0;
    std::uint32_t mode = 0;
    std::uint32_t selector = 0;
    std::uint32_t selected = 0;
    std::memcpy(&vtable, object.data(), sizeof(vtable));
    std::memcpy(&mode, object.data() + 0x54U, sizeof(mode));
    std::memcpy(&selector, object.data() + 0x58U, sizeof(selector));
    std::memcpy(&selected, object.data() + 0x1cU, sizeof(selected));
    std::string output = std::string{"name="} + vector.name;
    output += " return=" + std::to_string(result == object.data() ? 1 : 0);
    output += " base=" + std::to_string(trace.construction_base_calls);
    output += " byte30=" + hex2(object[0x30U]);
    output += " vtable=" + hex8(vtable);
    output += " mode=" + hex8(mode);
    output += " selector=" + hex8(selector);
    output += " selected=" + hex8(selected);
    output += " count=" + std::to_string(trace.construction_count);
    output += " values=";
    for (const auto value : trace.construction_values) output += hex8(value);
    return output;
  }

  if (vector.operation == 0x0047af8aU) {
    const auto instance = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(vector.object_window));
    const auto parent = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(vector.old_present));
    caocao::native::open_action_panel_dialog_47af8a(instance, parent);
    const bool same = trace.dialog_objects.size() == 3U &&
                      trace.dialog_objects[0] == trace.dialog_objects[1] &&
                      trace.dialog_objects[1] == trace.dialog_objects[2];
    std::string output = std::string{"name="} + vector.name;
    output += " order=" + trace.dialog_order;
    output += " objects=" + std::to_string(trace.dialog_objects.size());
    output += " same=" + std::to_string(same ? 1 : 0);
    output += " instance=" + hex8(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(trace.dialog_instance)));
    output += " parent=" + hex8(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(trace.dialog_parent)));
    return output;
  }

  if (vector.operation == 0x0047ae9cU) {
    const auto window = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(vector.object_window));
    const auto panel = reinterpret_cast<void*>(object.data());
    const auto initial_object = vector.client_width != 0U
                                    ? panel
                                    : nullptr;
    caocao::native::set_action_panel_dialog_global_4b7510(initial_object);
    trace.dialog_dispatch_result = vector.message_result;
    const auto lparam = vector.count == 0x110U
                            ? static_cast<std::intptr_t>(
                                  reinterpret_cast<std::uintptr_t>(panel))
                            : static_cast<std::intptr_t>(vector.seed);
    const auto result = caocao::native::action_panel_dialog_proc_47ae9c(
        window, vector.count, vector.old_present,
        lparam);
    const auto global = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(
            caocao::native::action_panel_dialog_global_4b7510()));
    std::string output = std::string{"name="} + vector.name;
    output += " result=" + hex8(static_cast<std::uint32_t>(result));
    output += " global=";
    output += global == 0U ? "none" :
              caocao::native::action_panel_dialog_global_4b7510() == panel
                  ? "panel" : "other";
    output += " dispatch=";
    for (std::size_t index = 0; index < trace.dialog_dispatches.size();
         ++index) {
      if (index != 0U) output += ",";
      const auto& call = trace.dialog_dispatches[index];
      output += reinterpret_cast<void*>(call[0]) == panel ? "p:" : "o:";
      output += hex8(static_cast<std::uint32_t>(call[1])) + ":";
      output += hex8(static_cast<std::uint32_t>(call[2])) + ":";
      output += hex8(static_cast<std::uint32_t>(call[3])) + ":";
      output += hex8(static_cast<std::uint32_t>(call[4]));
    }
    output += " end=";
    for (std::size_t index = 0; index < trace.dialog_ends.size(); ++index) {
      if (index != 0U) output += ",";
      output += hex8(static_cast<std::uint32_t>(
          trace.dialog_ends[index][0]));
      output += ":" + hex8(static_cast<std::uint32_t>(
          trace.dialog_ends[index][1]));
    }
    output += " select=";
    for (std::size_t index = 0; index < trace.dialog_selections.size();
         ++index) {
      if (index != 0U) output += ",";
      output += reinterpret_cast<void*>(trace.dialog_selections[index][0]) ==
                        panel
                    ? "p"
                    : "o";
      output += ":" + hex8(static_cast<std::uint32_t>(
          trace.dialog_selections[index][1]));
    }
    return output;
  }

  throw std::runtime_error("unknown action layout operation");
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    auto& hooks = caocao::native::action_list_dependencies();
    hooks.allocate_heap_block = &allocate_heap_block;
    hooks.free_heap_block = &free_heap_block;
    hooks.layout_width = &layout_width;
    hooks.client_rect = &client_rect;
    hooks.show_window = &show_window;
    hooks.play_forced_sound = &play_forced_sound;
    auto& update = caocao::native::action_list_update_dependencies();
    update.rebuild_records = &update_rebuild_records_counted;
    update.rebuild_identities = &update_rebuild_identities;
    update.insert_record = &update_insert_record;
    update.store_selection = &update_store_selection;
    update.relayout = &update_relayout;
    auto& construction =
        caocao::native::action_list_construction_dependencies();
    construction.initialize_base = &initialize_action_base;
    construction.assign_layout = &assign_action_construction_layout;
    auto& dialog = caocao::native::action_list_dialog_dependencies();
    dialog.construct_panel = &construct_dialog_panel;
    dialog.open_dialog = &open_dialog_panel;
    dialog.destroy_panel = &destroy_dialog_panel;
    dialog.dispatch_message = &dispatch_dialog_message;
    dialog.end_dialog = &end_dialog;
    dialog.set_selection = &set_dialog_selection;
    const auto previous_message_entry = caocao::native::get_send_message_entry();
    caocao::native::set_send_message_entry(&send_message);
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    caocao::native::set_send_message_entry(previous_message_entry);
    caocao::native::reset_action_list_dependencies();
  } catch (const std::exception&) {
    return 1;
  }
  return 0;
}
