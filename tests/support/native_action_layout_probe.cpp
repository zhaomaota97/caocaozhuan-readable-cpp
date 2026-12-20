#include <caocao/native/action_list.hpp>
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
};

struct Trace {
  std::vector<std::uint32_t> freed;
  std::vector<std::uint32_t> allocation_sizes;
  alignas(4) std::array<std::uint32_t, 64> allocation{};
  std::array<std::uint32_t, 9> request{};
  std::uint32_t message_calls = 0;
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
    if (fields.size() != 7U) throw std::runtime_error("bad layout row");
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(fields[1]);
    vector.object_window = number(fields[2]);
    vector.old_present = number(fields[3]);
    vector.count = number(fields[4]);
    vector.seed = number(fields[5]);
    vector.message_result = static_cast<std::int32_t>(number(fields[6]));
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
    void*, std::uint32_t message, std::uintptr_t,
    std::intptr_t lparam) noexcept {
  ++trace.message_calls;
  if (message == 0x1007U) {
    const auto* const request =
        reinterpret_cast<const std::uint32_t*>(lparam);
    std::copy_n(request, trace.request.size(), trace.request.begin());
  }
  return active_message_result;
}

std::string run(const Vector& vector) {
  trace = {};
  active_message_result = vector.message_result;
  alignas(4) std::array<std::uint8_t, 0x40> object{};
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

  throw std::runtime_error("unknown action layout operation");
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    auto& hooks = caocao::native::action_list_dependencies();
    hooks.allocate_heap_block = &allocate_heap_block;
    hooks.free_heap_block = &free_heap_block;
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
