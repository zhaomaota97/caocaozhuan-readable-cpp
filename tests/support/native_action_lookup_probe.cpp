#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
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
  std::uint32_t operation = 0;
  std::uint32_t object_window = 0;
  std::uint32_t identity = 0;
  std::array<std::uint32_t, 6> clean{};
  std::int32_t message_result = 0;
};

struct MessageTrace {
  std::uint32_t calls = 0;
  std::uint32_t window = 0;
  std::uint32_t message = 0;
  std::uint32_t wparam = 0;
  std::array<std::uint32_t, 3> request{};
};

const Vector* active_vector = nullptr;
MessageTrace message_trace;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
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
    if (fields.size() != 11U) {
      throw std::runtime_error("bad action lookup row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(fields[1]);
    vector.object_window = number(fields[2]);
    vector.identity = number(fields[3]);
    for (std::size_t index = 0; index < vector.clean.size(); ++index) {
      vector.clean[index] = number(fields[4U + index]);
    }
    vector.message_result = static_cast<std::int32_t>(number(fields[10]));
    vectors.push_back(vector);
  }
  return vectors;
}

std::intptr_t __stdcall record_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  ++message_trace.calls;
  message_trace.window = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  message_trace.message = message;
  message_trace.wparam = static_cast<std::uint32_t>(wparam);
  auto* const request = reinterpret_cast<std::uint32_t*>(lparam);
  message_trace.request = {request[0], request[1], request[2]};
  request[8] = request[1] ^ 0x12345678U;
  return static_cast<std::intptr_t>(active_vector->message_result);
}

std::string run(const Vector& vector) {
  active_vector = &vector;
  message_trace = {};
  if (vector.operation == 0x00463f9cU) {
    alignas(4) std::array<std::uint8_t, 0x20> object{};
    const auto window = static_cast<std::uintptr_t>(vector.object_window);
    std::memcpy(object.data() + 0x10U, &window, sizeof(window));
    const auto result = caocao::native::query_action_identity_463f9c(
        object.data(), nullptr, static_cast<std::int32_t>(vector.identity));
    std::string output = std::string{"name="} + vector.name;
    output += std::string{" result="} + hex8(result);
    output += std::string{" window="} + hex8(message_trace.window);
    output += std::string{" message="} + hex8(message_trace.message);
    output += std::string{" wparam="} + hex8(message_trace.wparam);
    output += std::string{" command="} + hex8(message_trace.request[0]);
    output += std::string{" index="} + hex8(message_trace.request[1]);
    output += std::string{" reserved="} + hex8(message_trace.request[2]);
    return output;
  }

  if (vector.operation == 0x004768c0U) {
    for (std::uint32_t index = 0; index < 0xaeU; ++index) {
      auto* const record = caocao::native::differential_action_record_4a1b68(
          index);
      record[0x2a] = 1U;
    }
    for (std::uint32_t index = 0; index < 0xaeU; ++index) {
      const auto word = vector.clean[index / 32U];
      if (((word >> (index % 32U)) & 1U) != 0U) {
        caocao::native::differential_action_record_4a1b68(index)[0x2a] = 0U;
      }
    }
    const auto result = caocao::native::rebuild_action_table_4768c0();
    const auto lookup = caocao::native::game_lookup_table_snapshot();
    std::string output = std::string{"name="} + vector.name;
    output += std::string{" result="} + hex8(result);
    output += std::string{" table="};
    for (const auto value : lookup.dword_table_4b6cf0) {
      output += hex8(value);
    }
    return output;
  }

  throw std::runtime_error("unknown action lookup operation");
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto previous = caocao::native::get_send_message_entry();
    caocao::native::set_send_message_entry(&record_message);
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    caocao::native::set_send_message_entry(previous);
  } catch (const std::exception&) {
    return 1;
  }
  return 0;
}
