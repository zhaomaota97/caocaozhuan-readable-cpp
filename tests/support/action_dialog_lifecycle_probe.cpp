#include <caocao/native/action_dialog_lifecycle.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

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
  std::uint32_t operation{};
  std::uint32_t selected{};
  std::uint32_t secondary{};
  std::uint32_t popup{};
  std::uint32_t auxiliary{};
  std::uint32_t instance{};
  std::uint32_t parent{};
  std::uint32_t is_window{};
  std::uint32_t create_result{};
};

Vector* active = nullptr;
std::string events;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

void event(const std::string& value) { events += value + '/'; }

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

std::int32_t __stdcall hook_is_window(void* window) noexcept {
  event("i=" + hex32(pointer_value(window)));
  return active->is_window ? 1 : 0;
}

std::intptr_t __stdcall hook_create_dialog(
    void* instance, const char* resource, void* parent,
    void* procedure, std::intptr_t parameter) noexcept {
  event("c=" + hex32(pointer_value(instance)) + ':' +
        hex32(pointer_value(resource)) + ':' + hex32(pointer_value(parent)) +
        ':' + hex32(pointer_value(procedure)) + ':' + hex32(parameter));
  return active->create_result;
}

std::int32_t __stdcall hook_show_window(
    void* window, std::int32_t command) noexcept {
  event("s=" + hex32(pointer_value(window)) + ':' + hex32(command));
  return 1;
}

void __cdecl hook_prepare() noexcept { event("p"); }
void __cdecl hook_close() noexcept { event("x"); }
void __cdecl hook_reset() noexcept { event("r"); }

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open lifecycle vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("bad lifecycle row");
    }
    vector.operation = number(field);
    const auto read = [&row](std::uint32_t* target) {
      std::string text;
      if (!std::getline(row, text, '\t')) return false;
      *target = number(text);
      return true;
    };
    if (!read(&vector.selected) || !read(&vector.secondary) ||
        !read(&vector.popup) || !read(&vector.auxiliary) ||
        !read(&vector.instance) || !read(&vector.parent) ||
        !read(&vector.is_window) || !read(&vector.create_result)) {
      throw std::runtime_error("incomplete lifecycle row");
    }
    vectors.push_back(vector);
  }
  return vectors;
}

std::uint32_t invoke(const Vector& vector) {
  switch (vector.operation) {
    case 0x00479B59U: return open_action_dialog_479b59();
    case 0x00479BBDU:
      return initialize_action_dialog_479bbd() ? 1U : 0U;
    case 0x00479BD9U:
      close_action_dialog_479bd9();
      return 0;
    case 0x00479BF1U:
      hide_action_dialog_479bf1();
      return 0;
    default: return 0xffffffffU;
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = action_dialog_lifecycle_dependencies();
    hooks.is_window = &hook_is_window;
    hooks.create_dialog = &hook_create_dialog;
    hooks.show_window = &hook_show_window;
    hooks.prepare_dialog_4607ff = &hook_prepare;
    hooks.close_session_47645e = &hook_close;
    hooks.reset_game_status_426c32 = &hook_reset;

    for (const auto& vector : load(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      active = const_cast<Vector*>(&vector);
      events.clear();
      set_selected_action_list_index_4b7504(vector.selected);
      set_secondary_window_handle_4b7508(vector.secondary);
      set_popup_window_handle_4b5fd8(vector.popup);
      set_auxiliary_window_handle_4b5fdc(vector.auxiliary);
      set_program_instance_handle_4b6a60(vector.instance);
      set_game_window_handle_4b6a68(vector.parent);
      set_menu_reset_values_48bae0(0x11111111U, 0x22222222U, 0x33333333U);

      const auto result = invoke(vector);
      const auto windows = auxiliary_window_snapshot();
      const auto menu = menu_reset_values_48bae0();
      std::cout << "name=" << vector.name << " result=" << hex32(result)
                << " selected="
                << hex32(selected_action_list_index_4b7504())
                << " popup=" << hex32(windows.popup_window_4b5fd8)
                << " auxiliary=" << hex32(windows.auxiliary_window_4b5fdc)
                << " secondary=" << hex32(windows.secondary_window_4b7508)
                << " menu=" << hex32(menu[0]) << hex32(menu[1])
                << hex32(menu[2]) << " events=" << events << '\n';
    }
    active = nullptr;
    reset_action_dialog_lifecycle_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
