#pragma once

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_tracker_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t map_present = 0;
  std::uint32_t head_present = 0;
  std::uint32_t head_key = 0;
  std::uint32_t head_holder = 0;
  std::uint32_t head_has_next = 0;
  std::uint32_t tail_key = 0;
  std::uint32_t tail_holder = 0;
  std::uint32_t tail_has_next = 0;
  std::uint32_t window = 0;
  std::uint32_t holder = 0;
  std::uint32_t allocation_success = 0;
  std::uint32_t window_long_result = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window tracker vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 14U) {
      throw std::runtime_error("malformed window tracker vector");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_word(fields[1]);
    vector.map_present = parse_word(fields[2]);
    vector.head_present = parse_word(fields[3]);
    vector.head_key = parse_word(fields[4]);
    vector.head_holder = parse_word(fields[5]);
    vector.head_has_next = parse_word(fields[6]);
    vector.tail_key = parse_word(fields[7]);
    vector.tail_holder = parse_word(fields[8]);
    vector.tail_has_next = parse_word(fields[9]);
    vector.window = parse_word(fields[10]);
    vector.holder = parse_word(fields[11]);
    vector.allocation_success = parse_word(fields[12]);
    vector.window_long_result = parse_word(fields[13]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

namespace detail {

const Vector* active = nullptr;
std::array<std::uint8_t, 4> map{};
std::array<std::uint8_t, 12> head{};
std::array<std::uint8_t, 12> tail{};
std::array<std::uint8_t, 4> allocation_map{};
std::array<std::uint8_t, 12> allocation_node{};
std::string events;

inline std::uint32_t word(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline void store(std::uint32_t address, std::uint32_t offset,
                  std::uint32_t value) {
  std::memcpy(reinterpret_cast<void*>(static_cast<std::uintptr_t>(address + offset)),
              &value, sizeof(value));
}

inline std::uint32_t load(std::uint32_t address) {
  std::uint32_t value = 0;
  std::memcpy(&value,
              reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)),
              sizeof(value));
  return value;
}

inline std::string tag(std::uint32_t value) {
  if (value == 0) return "null";
  if (value == word(map.data())) return "map";
  if (value == word(head.data())) return "head";
  if (value == word(tail.data())) return "tail";
  if (value == word(allocation_map.data())) return "alloc4";
  if (value == word(allocation_node.data())) return "alloc12";
  return hex32(value);
}

inline std::uint32_t __cdecl allocate(std::uint32_t size) noexcept {
  events += "alloc:" + hex32(size) + '/';
  if (active->allocation_success == 0) return 0;
  if (size == 4U) return word(allocation_map.data());
  if (size == 12U) return word(allocation_node.data());
  return 0;
}

inline std::int32_t __stdcall set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  events += "setlong:" + tag(word(window)) + ':' + hex32(
      static_cast<std::uint32_t>(index)) + ':' + hex32(
      static_cast<std::uint32_t>(value)) + '/';
  return static_cast<std::int32_t>(active->window_long_result);
}

inline void reset_buffers() {
  map.fill(0);
  head.fill(0xcc);
  tail.fill(0xcc);
  allocation_map.fill(0xaa);
  allocation_node.fill(0xbb);
}

inline void prepare() {
  reset_buffers();
  if (active->head_present != 0) {
    const auto head_address = word(head.data());
    std::memcpy(map.data(), &head_address, sizeof(head_address));
    const auto head_next = active->head_has_next != 0 ? word(tail.data()) : 0U;
    std::memcpy(head.data(), &head_next, sizeof(head_next));
    std::memcpy(head.data() + 4, &active->head_key, sizeof(active->head_key));
    std::memcpy(head.data() + 8, &active->head_holder,
                sizeof(active->head_holder));
  }
  const auto tail_next = active->tail_has_next != 0 ? 0U : 0U;
  std::memcpy(tail.data(), &tail_next, sizeof(tail_next));
  std::memcpy(tail.data() + 4, &active->tail_key, sizeof(active->tail_key));
  std::memcpy(tail.data() + 8, &active->tail_holder,
              sizeof(active->tail_holder));
  set_native_window_tracker_map(
      active->map_present != 0 ? word(map.data()) : 0);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active = &vector;
  detail::events.clear();
  detail::prepare();
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.allocate_heap_block_default_allocate = &detail::allocate;
  const auto previous_set_window_long = get_set_window_long_entry();
  set_set_window_long_entry(&detail::set_window_long);

  std::uint32_t result = 0;
  if (vector.operation == 0x0040B8C0U) {
    result = detail::word(clear_first_u32_default_initialize_receiver_map(detail::map.data()));
  } else if (vector.operation == 0x004624A4U) {
    result = detail::word(initialize_three_register_window_tracker(
        detail::head.data(), vector.window, vector.holder));
  } else if (vector.operation == 0x0046254DU) {
    result = register_window_tracker(
        detail::map.data(), nullptr, vector.window,
        detail::pointer(vector.holder));
  } else if (vector.operation == 0x0046280AU) {
    install_window_tracker(detail::head.data(), nullptr,
                                  vector.window);
  } else {
    throw std::runtime_error("unknown window tracker operation");
  }

  const auto map_head = detail::load(detail::word(detail::map.data()));
  const auto global = native_window_tracker_map();
  const auto head_address = detail::word(detail::head.data());
  const auto result_text = result <= 1U ? hex32(result) : detail::tag(result);
  const auto allocation_address = detail::word(detail::allocation_node.data());
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << result_text
         << " map=" << detail::tag(map_head)
         << " head=" << detail::tag(detail::load(head_address))
         << ':' << hex32(detail::load(head_address + 4))
         << ':' << detail::tag(detail::load(head_address + 8))
         << " tail=" << detail::tag(detail::load(detail::word(detail::tail.data())))
         << ':' << hex32(detail::load(detail::word(detail::tail.data()) + 4))
         << ':' << detail::tag(detail::load(detail::word(detail::tail.data()) + 8))
         << " global=" << detail::tag(global)
         << " alloc=" << detail::tag(detail::load(allocation_address))
         << ':' << hex32(detail::load(allocation_address + 4))
         << ':' << detail::tag(detail::load(allocation_address + 8))
         << " events=" << detail::events;
  reset_native_object_lifecycle_dependencies();
  set_set_window_long_entry(previous_set_window_long);
  set_native_window_tracker_map(0);
  return output.str();
}

}  // namespace window_tracker_test_support
