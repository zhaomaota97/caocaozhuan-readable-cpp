#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_state.hpp>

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

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation{};
  std::uint32_t flags{};
  std::uint32_t target_key{};
  std::uint32_t count{};
  std::uint32_t map_present{};
  std::uint32_t object_member{};
  std::uint32_t field4{};
  std::uint32_t field8{};
  std::uint32_t field18{};
  std::uint32_t head_key{};
  std::uint32_t tail_key{};
  std::uint32_t include_tail{};
};

Vector* active = nullptr;
std::string events;
std::uint8_t object[0x700]{};
std::uint8_t map[4]{};
std::uint8_t head[8]{};
std::uint8_t tail[8]{};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::uint32_t address(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

std::uint32_t load(const void* base, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset, 4);
  return value;
}

void store(void* base, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset, &value, 4);
}

std::string tag(std::uint32_t value) {
  if (value == 0) return "null";
  if (value == address(object)) return "obj";
  if (value == address(object + 0x0c)) return "obj+c";
  if (value == address(object + 0x14)) return "obj+14";
  if (value == address(object + 0x18)) return "obj+18";
  if (value == address(object + 0x1c)) return "obj+1c";
  if (value == address(object + 0x28)) return "obj+28";
  if (value == address(object + 0x40)) return "obj+40";
  if (value == address(object + 0x68)) return "obj+68";
  if (value == address(object + 0x6a8)) return "obj+6a8";
  if (value == address(map)) return "map";
  if (value == address(head)) return "head";
  if (value == address(tail)) return "tail";
  if (value == 0x71000000U) return "owned";
  return hex32(value);
}

void event(const std::string& text) { events += text + '/'; }

void __cdecl free_block(std::uint32_t value) noexcept {
  event("f=" + tag(value));
}
void* __fastcall heap_destroy(
    void* value, std::uint32_t flags) noexcept {
  event("h=" + tag(address(value)) + ':' + hex32(flags));
  return value;
}
void* __fastcall base_heap_destroy(
    void* value, std::uint32_t flags) noexcept {
  event("H=" + tag(address(value)) + ':' + hex32(flags));
  return value;
}
std::uint32_t __stdcall unlink_map(
    void* value, std::uint32_t key) noexcept {
  event("u=" + tag(address(value)) + ':' + hex32(key));
  return active->target_key == key || active->target_key == 0x99999999U;
}
void __fastcall owned_main_slot_1(void* value) noexcept {
  event("c=" + tag(address(value)));
}
void __fastcall owned_main_slot_2(void* value) noexcept {
  event("C=" + tag(address(value)));
}
void __fastcall helper_main(void* value) noexcept {
  event("b=" + tag(address(value)));
}
void __fastcall base_main(void* value) noexcept {
  event("p=" + tag(address(value)));
}
void __fastcall subobject_main(void* value) noexcept {
  event("s=" + tag(address(value)));
}
void __fastcall layout_main(void* value) noexcept {
  event("l=" + tag(address(value)));
}
void __fastcall vtable_main(void* value) noexcept {
  event("v=" + tag(address(value)));
}
void __fastcall windows_main(void* value) noexcept {
  event("w=" + tag(address(value)));
}
void __stdcall layout_range_main(
    void* base, std::uint32_t stride, std::int32_t count,
    std::uint32_t destructor_address) noexcept {
  event("r=" + tag(address(base)) + ':' + hex32(stride) + ':' +
        hex32(static_cast<std::uint32_t>(count)) + ':' +
        hex32(destructor_address));
}
std::int32_t __stdcall set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  event("L=" + tag(address(window)) + ':' + std::to_string(index) + ':' +
        hex32(static_cast<std::uint32_t>(value)));
  return 1;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open lifecycle vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    std::getline(row, vector.name, '\t');
    const auto read = [&row](std::uint32_t* value) {
      std::string text;
      if (!std::getline(row, text, '\t')) return false;
      *value = number(text);
      return true;
    };
    if (!read(&vector.operation) || !read(&vector.flags) ||
        !read(&vector.target_key) || !read(&vector.count) ||
        !read(&vector.map_present) || !read(&vector.object_member) ||
        !read(&vector.field4) || !read(&vector.field8) ||
        !read(&vector.field18) || !read(&vector.head_key) ||
        !read(&vector.tail_key) || !read(&vector.include_tail)) {
      throw std::runtime_error("incomplete lifecycle row");
    }
    result.push_back(vector);
  }
  return result;
}

std::uint32_t invoke(const Vector& vector) {
  switch (vector.operation) {
    case 0x004624CFU: destroy_owned_object_native_object_lifecycle_dependencies_slot_1(object); return 0;
    case 0x0046250EU: destroy_owned_object_native_object_lifecycle_dependencies_slot_2(object); return 0;
    case 0x00462696U:
      return unlink_window_tracker(map, vector.target_key);
    case 0x004628BEU: destroy_base_object_helper(object); return 0;
    case 0x0046279FU: destroy_base_object(object); return 0;
    case 0x004727C0U:
      return destroy_heap_object(object, vector.flags) == object;
    case 0x004727F0U:
      return destroy_base_heap_object(object, vector.flags) == object;
    case 0x0040E1F0U: destroy_subobject(object); return 0;
    case 0x00463C83U: destroy_layout_object_native_object_lifecycle_dependencies(object); return 0;
    case 0x00475830U: destroy_vtable_object(object); return 0;
    case 0x00475790U: destroy_windows_object(object); return 0;
    case 0x00475730U: destroy_layout_object_invoke(object); return 0;
    case 0x004757F0U: destroy_layout_range_destroy_layout_object(object); return 0;
    case 0x0040E120U: destroy_text_window_object(object); return 0;
    case 0x004756A0U: destroy_text_composite_object(object); return 0;
    default: return 0xffffffffU;
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = native_object_lifecycle_dependencies();
    hooks.free_heap_block_default_free_heap_block = &free_block;
    hooks.unlink_window_tracker = &unlink_map;
    hooks.destroy_layout_range_native_object_lifecycle_dependencies = &layout_range_main;
    hooks.destroy_heap_object = &heap_destroy;
    hooks.destroy_base_heap_object = &base_heap_destroy;
    hooks.destroy_owned_object_native_object_lifecycle_dependencies_slot_1 = &owned_main_slot_1;
    hooks.destroy_owned_object_native_object_lifecycle_dependencies_slot_2 = &owned_main_slot_2;
    hooks.destroy_base_object_helper = &helper_main;
    hooks.destroy_base_object = &base_main;
    hooks.destroy_subobject = &subobject_main;
    hooks.destroy_layout_object_native_object_lifecycle_dependencies = &layout_main;
    hooks.destroy_vtable_object = &vtable_main;
    hooks.destroy_windows_object = &windows_main;
    set_set_window_long_entry(&set_window_long);

    for (const auto& vector : load_vectors(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      active = const_cast<Vector*>(&vector);
      events.clear();
      std::memset(object, 0xcc, sizeof(object));
      std::memset(map, 0, sizeof(map));
      std::memset(head, 0, sizeof(head));
      std::memset(tail, 0, sizeof(tail));
      store(object, 0, vector.object_member);
      store(object, 4, vector.field4);
      store(object, 8, vector.field8);
      store(object, 0x18, vector.field18);
      store(object, 0x0c, 0x0c0c0c0cU);
      store(object, 0x14, 0x14141414U);
      store(object, 0x40, 0x40404040U);
      store(object, 0x68, 0x68686868U);
      store(object, 0x6a8, 0x6a86a86aU);
      store(head, 0, vector.include_tail ? address(tail) : 0);
      store(head, 4, vector.head_key);
      store(tail, 0, 0);
      store(tail, 4, vector.tail_key);
      store(map, 0, address(head));
      set_native_object_count(vector.count);
      set_native_window_tracker_map(
          vector.map_present ? address(map) : 0);

      const auto result = invoke(vector);
      std::cout << "name=" << vector.name << " result=" << hex32(result)
                << " obj=" << hex32(load(object, 0)) << ':'
                << hex32(load(object, 4)) << ':' << hex32(load(object, 8))
                << ':' << hex32(load(object, 0x18))
                << " map=" << tag(load(map, 0)) << ':'
                << tag(load(head, 0)) << ':' << hex32(load(head, 4)) << ':'
                << tag(load(tail, 0)) << ':' << hex32(load(tail, 4))
                << " global=" << tag(native_window_tracker_map())
                << " count=" << hex32(global_object_count())
                << " events=" << events << '\n';
    }
    active = nullptr;
    reset_native_object_lifecycle_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
