#include <caocao/native/action_unit_record.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::size_t kRecordSize = 0x24;

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t unit_index = 0;
  std::uint8_t suppressed = 0;
  std::uint8_t unit_state = 0;
  std::uint32_t identity = 0;
  std::uint8_t x = 0;
  std::uint8_t y = 0;
  std::array<std::uint8_t, kRecordSize> source{};
  std::array<std::uint8_t, kRecordSize> destination{};
  std::uint8_t predicate = 0;
  std::uint8_t action_state = 0;
  bool same_buffer = false;
};

Vector current;
std::array<std::uint8_t, kRecordSize> unit_record{};
std::string events;

std::string hex(std::uint32_t value, unsigned width) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(width) << value;
  return stream.str();
}

void event(const std::string& text) {
  events += text;
  events.push_back(';');
}

std::uintptr_t __cdecl initialize_pair(const void* object) noexcept {
  event("init");
  return reinterpret_cast<std::uintptr_t>(object);
}

const std::uint8_t* __cdecl lookup(std::uint8_t index) noexcept {
  return unit_record.data();
}

std::uint8_t __fastcall suppressed(void*, void*) noexcept {
  event("suppress:" + hex(current.suppressed, 2));
  return current.suppressed;
}

std::uint8_t __fastcall unit_state(const void*, void*) noexcept {
  event("state:" + hex(current.unit_state, 2));
  return current.unit_state;
}

std::uint32_t __fastcall identity(const void*, void*) noexcept {
  event("identity:" + hex(current.identity, 8));
  return current.identity;
}

const std::uint8_t* __fastcall coordinates(const void*, void*) noexcept {
  event("coords");
  return unit_record.data() + 6;
}

std::uint8_t* __fastcall copy_pair(
    std::uint8_t* destination, void*,
    const std::uint8_t* source) noexcept {
  event("copy:" + hex(source[0], 2) + "," + hex(source[1], 2));
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

void __fastcall queue(
    void* receiver, void*, std::uint32_t value,
    std::uint32_t x_arg, std::uint32_t y_arg) noexcept {
  event("queue:" + hex(reinterpret_cast<std::uintptr_t>(receiver), 8) +
        ":" + hex(value, 8) + ":" + hex(x_arg, 8) + ":" +
        hex(y_arg, 8));
}

void __fastcall drain(void* receiver, void*) noexcept {
  event("drain:" +
        hex(reinterpret_cast<std::uintptr_t>(receiver), 8));
}

std::uint8_t __fastcall record_is_below_23(void*, void*) noexcept {
  event("class:" + hex(current.predicate, 2));
  return current.predicate;
}

std::uint8_t __fastcall action_state(
    const std::uint8_t* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto action_index =
      (address - static_cast<std::uintptr_t>(0x004A1B68U)) / 0x48U;
  event("action-index:" + hex(static_cast<std::uint32_t>(action_index), 8));
  event("action-state:" + hex(current.action_state, 2));
  return current.action_state;
}

void install_dependencies() {
  auto& hooks = caocao::native::action_unit_record_dependencies();
  hooks.initialize_pair = &initialize_pair;
  hooks.unit_record = &lookup;
  hooks.suppressed = &suppressed;
  hooks.unit_state = &unit_state;
  hooks.unit_identity = &identity;
  hooks.unit_coordinates = &coordinates;
  hooks.copy_coordinates = &copy_pair;
  hooks.queue_notification = &queue;
  hooks.drain_notifications = &drain;
  hooks.record_is_below_23 = &record_is_below_23;
  hooks.action_record_state = &action_state;
}

std::array<std::uint8_t, kRecordSize> parse_record(const std::string& text) {
  std::array<std::uint8_t, kRecordSize> result{};
  for (std::size_t index = 0; index < kRecordSize; ++index) {
    result[index] = static_cast<std::uint8_t>(
        std::stoul(text.substr(index * 2, 2), nullptr, 16));
  }
  return result;
}

std::string record_hex(const std::uint8_t* record) {
  std::string result;
  result.reserve(kRecordSize * 2);
  for (std::size_t index = 0; index < kRecordSize; ++index) {
    result += hex(record[index], 2);
  }
  return result;
}

std::string snapshot_b5fe(const Vector& vector) {
  current = vector;
  unit_record = vector.source;
  unit_record[6] = vector.x;
  unit_record[7] = vector.y;
  events.clear();
  caocao::native::queue_unit_action_notification(
      nullptr, nullptr, vector.unit_index);
  events.insert(0, "B5FE_events=");
  return events;
}

std::string snapshot_b700(const Vector& vector) {
  current = vector;
  events.clear();
  std::array<std::uint8_t, kRecordSize> source = vector.source;
  std::array<std::uint8_t, kRecordSize> destination = vector.destination;
  auto* const destination_pointer = destination.data();
  const auto* source_pointer = source.data();
  if (vector.same_buffer) {
    destination = source;
    source_pointer = destination.data();
  }
  auto* const result = caocao::native::copy_action_unit_record(
      destination_pointer, nullptr, source_pointer);
  std::string output = "B700_result=";
  output += result == destination_pointer ? "1" : "0";
  output += "_events=";
  output += events;
  output += "bytes=";
  output += record_hex(destination_pointer);
  return output;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string unit_index;
    std::string suppressed_text;
    std::string unit_state_text;
    std::string identity_text;
    std::string x_text;
    std::string y_text;
    std::string source_text;
    std::string destination_text;
    std::string predicate_text;
    std::string action_state_text;
    std::string same_buffer_text;
    std::getline(row, vector.name, '\t');
    std::getline(row, vector.function, '\t');
    std::getline(row, unit_index, '\t');
    std::getline(row, suppressed_text, '\t');
    std::getline(row, unit_state_text, '\t');
    std::getline(row, identity_text, '\t');
    std::getline(row, x_text, '\t');
    std::getline(row, y_text, '\t');
    std::getline(row, source_text, '\t');
    std::getline(row, destination_text, '\t');
    std::getline(row, predicate_text, '\t');
    std::getline(row, action_state_text, '\t');
    std::getline(row, same_buffer_text, '\t');
    vector.unit_index = std::stoul(unit_index, nullptr, 16);
    vector.suppressed = static_cast<std::uint8_t>(
        std::stoul(suppressed_text, nullptr, 16));
    vector.unit_state = static_cast<std::uint8_t>(
        std::stoul(unit_state_text, nullptr, 16));
    vector.identity = static_cast<std::uint32_t>(
        std::stoul(identity_text, nullptr, 16));
    vector.x = static_cast<std::uint8_t>(std::stoul(x_text, nullptr, 16));
    vector.y = static_cast<std::uint8_t>(std::stoul(y_text, nullptr, 16));
    vector.source = parse_record(source_text);
    vector.destination = parse_record(destination_text);
    vector.predicate = static_cast<std::uint8_t>(
        std::stoul(predicate_text, nullptr, 16));
    vector.action_state = static_cast<std::uint8_t>(
        std::stoul(action_state_text, nullptr, 16));
    vector.same_buffer = same_buffer_text == "1";
    result.push_back(vector);
  }
  return result;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  install_dependencies();
  for (const auto& vector : load_vectors(argv[1])) {
    if (vector.function == "B5FE") {
      std::cout << snapshot_b5fe(vector) << '\n';
    } else {
      std::cout << snapshot_b700(vector) << '\n';
    }
  }
  return 0;
}
