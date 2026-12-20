#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/window_state.hpp>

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
  std::uint32_t address = 0;
  std::uint32_t argument0 = 0;
  std::intptr_t message_result = 0;
  std::uintptr_t window04 = 0;
  std::uintptr_t window10 = 0;
};

Vector* active = nullptr;
std::string events;
std::uintptr_t object_base = 0;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

void event(const std::string& value) { events += value + '/'; }

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("m" + hex8(static_cast<std::uint32_t>(
                       reinterpret_cast<std::uintptr_t>(window))) + ':' +
        hex8(message) + ':' + hex8(static_cast<std::uint32_t>(wparam)) +
        ':' + hex8(static_cast<std::uint32_t>(lparam)));
  return active->message_result;
}

void __fastcall destroy_object(void* object) noexcept {
  event("d" + hex8(static_cast<std::uint32_t>(
                       reinterpret_cast<std::uintptr_t>(object) - object_base)));
}

std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  event("e" + hex8(static_cast<std::uint32_t>(
                       reinterpret_cast<std::uintptr_t>(window))) + ':' +
        hex8(static_cast<std::uint32_t>(result)));
  return 1;
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open helper vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string field;
    Vector vector;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("bad helper row");
    }
    vector.address = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("bad row");
    vector.argument0 = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("bad row");
    vector.message_result = static_cast<std::int32_t>(number(field));
    if (!std::getline(row, field, '\t')) throw std::runtime_error("bad row");
    vector.window04 = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("bad row");
    vector.window10 = number(field);
    vectors.push_back(vector);
  }
  return vectors;
}

void store_pointer(void* object, std::size_t offset,
                   std::uintptr_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &value, sizeof(value));
}

std::uint32_t invoke(const Vector& vector) {
  alignas(4) std::array<std::uint8_t, 0x40> object{};
  object_base = reinterpret_cast<std::uintptr_t>(object.data());
  store_pointer(object.data(), 0x04U, vector.window04);
  store_pointer(object.data(), 0x10U, vector.window10);
  switch (vector.address) {
    case 0x0041B8AFU:
      return caocao::native::query_window_session_end_41b8af(
          reinterpret_cast<void*>(vector.window10)) ? 1U : 0U;
    case 0x0041B8CFU:
      caocao::native::set_window_session_end_41b8cf(
          reinterpret_cast<void*>(vector.window10),
          static_cast<std::int32_t>(vector.argument0));
      return 0;
    case 0x0041C290U:
      caocao::native::destroy_window_control_subobject_41c290(object.data());
      return 0;
    case 0x0041C3C0U:
      return static_cast<std::uint32_t>(
          caocao::native::notify_window_control_1004_41c3c0(object.data()));
    case 0x0041C430U:
      caocao::native::notify_window_control_101d_41c430(
          object.data(), nullptr, vector.argument0);
      return 0;
    case 0x0041C4B0U:
      caocao::native::close_window_control_dialog_41c4b0(object.data());
      return 0;
    default:
      throw std::runtime_error("unknown helper address");
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    caocao::native::set_send_message_entry(&send_message);
    caocao::native::native_object_lifecycle_dependencies()
        .destroy_vtable_object_475830 = &destroy_object;
    caocao::native::window_control_dependencies().end_dialog = &end_dialog;
    for (const auto& vector : load(argv[1])) {
      active = const_cast<Vector*>(&vector);
      events.clear();
      const auto result = invoke(vector);
      std::cout << "name=" << vector.name << " result=" << hex8(result)
                << " events=" << events << '\n';
    }
    active = nullptr;
    caocao::native::reset_window_control_dependencies();
    caocao::native::reset_native_object_lifecycle_dependencies();
    caocao::native::set_send_message_entry(nullptr);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
