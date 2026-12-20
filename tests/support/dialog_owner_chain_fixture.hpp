#pragma once

#include <caocao/native/dialog_owner_chain.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_owner_chain_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window = 0;
  std::uint32_t key = 0;
  std::uint32_t style = 0;
  std::uint32_t parent = 0;
  std::uint32_t node_count = 0;
  std::array<std::uint32_t, 3> node_ids{};
  std::array<std::uint32_t, 3> node_values{};
  std::uint32_t object = 0;
  std::uint32_t class_name = 0;
};

inline const Vector* current = nullptr;
inline const void* current_object = nullptr;

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return stream.str();
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  if (index != -0x10 || pointer_value(window) != current->window) return 0;
  return static_cast<std::int32_t>(current->style);
}

inline void* __stdcall get_parent(void* window) noexcept {
  if (pointer_value(window) != current->window) return nullptr;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(current->parent));
}

inline const void* __fastcall class_name(const void* object) noexcept {
  (void)object;
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(current->class_name));
}

inline std::uint32_t __fastcall lookup_tracker(
    void*, void*, std::int32_t window, std::uint32_t* value) noexcept {
  for (std::uint32_t index = 0; index < current->node_count; ++index) {
    if (current->node_ids[index] == static_cast<std::uint32_t>(window)) {
      *value = current->node_values[index] == 0xC0000001U
                   ? pointer_value(current_object)
                   : current->node_values[index];
      return 1U;
    }
  }
  return 0U;
}

inline void* __cdecl find_owner(std::int32_t window) noexcept {
  for (std::uint32_t index = 0; index < current->node_count; ++index) {
    if (current->node_ids[index] == static_cast<std::uint32_t>(window)) {
      return const_cast<void*>(current_object);
    }
  }
  return nullptr;
}

inline void write_u32(void* base, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset, &value,
              sizeof(value));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  caocao::native::dialog_owner_chain_dependencies() = {
      &get_window_long,
      &get_parent,
      &lookup_tracker,
      &find_owner,
  };

  std::array<std::uint8_t, 16> object{};
  std::array<std::uint8_t, 16> vtable{};
  write_u32(object.data(), 0, pointer_value(vtable.data()));
  write_u32(vtable.data(), 0x0C,
            pointer_value(reinterpret_cast<const void*>(&class_name)));
  current_object = object.data();

  std::array<std::array<std::uint8_t, 12>, 3> nodes{};
  for (std::size_t index = 0; index < nodes.size(); ++index) {
    const auto next = index + 1U < vector.node_count
                          ? pointer_value(nodes[index + 1U].data())
                          : 0U;
    write_u32(nodes[index].data(), 0, next);
    write_u32(nodes[index].data(), 4, vector.node_ids[index]);
    auto value = vector.node_values[index];
    if ((vector.operation == 0x0046E7E6U ||
         vector.operation == 0x0047774EU) && value == 0xC0000001U) {
      value = pointer_value(object.data());
    }
    write_u32(nodes[index].data(), 8, value);
  }

  const auto map_head = vector.node_count == 0U
                            ? 0U
                            : pointer_value(nodes[0].data());
  caocao::native::set_native_window_tracker_map_4b68cc(
      pointer_value(&map_head));

  std::uint32_t result = 0;
  std::uint32_t value = 0xA5A5A5A5U;
  if (vector.operation == 0x00462904U) {
    result = caocao::native::resolve_tracked_dialog_462904(
        static_cast<std::int32_t>(vector.key));
    value = result;
  } else if (vector.operation == 0x0046E7E6U) {
    const auto owner = caocao::native::find_dialog_owner_46e7e6(
        static_cast<std::int32_t>(vector.key));
    result = owner == nullptr ? 0U : 1U;
    value = result;
  } else if (vector.operation == 0x0047774EU) {
    result = caocao::native::is_not_dialog_owner_47774e(
        reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(vector.window)));
    value = result;
  } else {
    return "unknown-operation";
  }

  caocao::native::reset_dialog_owner_chain_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " value=" + hex32(value);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 16U) continue;
    auto value = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    vectors.push_back({
        fields[0], value(1), value(2), value(3), value(4), value(5),
        value(6), {value(7), value(8), value(9)},
        {value(10), value(11), value(12)}, value(13), value(14),
    });
  }
  return vectors;
}

}  // namespace dialog_owner_chain_test_support
