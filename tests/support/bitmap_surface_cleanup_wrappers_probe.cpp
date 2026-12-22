#include <caocao/native/bitmap_surface_cleanup_wrappers.hpp>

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
  std::uint32_t global_device_context{};
  std::uint32_t surface_object{};
};

Vector* active = nullptr;
std::string events;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

std::string label(const void* pointer) {
  const auto value = pointer_value(pointer);
  if (value == 0x004B6598U || value == 0x004B6058U) return hex32(value);
  return "direct";
}

void event(const std::string& value) { events += value + '/'; }

void* __cdecl read_global_device_context() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active->global_device_context));
}

std::uint32_t __cdecl read_surface_object(const void* surface) noexcept {
  (void)surface;
  return active->surface_object;
}

std::int32_t __stdcall remove_device_context(void* value) noexcept {
  event("d=" + hex32(pointer_value(value)));
  return 1;
}

std::int32_t __stdcall remove_object(void* value) noexcept {
  event("o=" + hex32(pointer_value(value)));
  return 1;
}

void __fastcall destroy_surface(void* value, void*) noexcept {
  event("x=" + label(value));
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open cleanup vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("incomplete cleanup row");
    }
    vector.operation = number(field);
    const auto read = [&row](std::uint32_t* target) {
      std::string text;
      if (!std::getline(row, text, '\t')) return false;
      *target = number(text);
      return true;
    };
    if (!read(&vector.global_device_context) ||
        !read(&vector.surface_object)) {
      throw std::runtime_error("incomplete cleanup row");
    }
    vectors.push_back(vector);
  }
  return vectors;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = bitmap_surface_cleanup_dependencies();
    hooks.global_device_context = &read_global_device_context;
    hooks.surface_object = &read_surface_object;
    hooks.delete_device_context = &remove_device_context;
    hooks.delete_object = &remove_object;
    hooks.destroy_surface = &destroy_surface;

    for (const auto& vector : load(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      active = const_cast<Vector*>(&vector);
      events.clear();
      switch (vector.operation) {
        case 0x0040ACBCU:
          cleanup_bitmap_surface(
              reinterpret_cast<void*>(0x63000000U), nullptr);
          break;
        case 0x0047126DU: cleanup_fixed_surface_main_slot_1(); break;
        case 0x0047127CU: cleanup_fixed_surface_main_slot_2(); break;
        default: throw std::runtime_error("unknown cleanup operation");
      }
      std::cout << "name=" << vector.name << " events=" << events << '\n';
    }
    active = nullptr;
    reset_bitmap_surface_cleanup_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
