#include <caocao/native/action_record_count.hpp>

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
  std::uint32_t selection{};
  std::uint32_t band{};
  std::uint32_t enabled_mode{};
  std::uint8_t records[4]{};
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

void event(const std::string& value) { events += value + '/'; }

bool enabled(std::uint32_t index) {
  switch (active->enabled_mode) {
    case 1: return true;
    case 2: return index % 17U == 0U;
    case 3: return (index & 1U) != 0U;
    case 4: return index < 128U;
    default: return false;
  }
}

std::uint32_t __fastcall condition_band(const void* record) noexcept {
  event("b=" + hex32(pointer_value(record)));
  return active->band;
}

std::int32_t __cdecl configuration_clear(std::uint32_t index) noexcept {
  event("c=" + hex32(index));
  return enabled(index) ? 1 : 0;
}

std::uint32_t __fastcall record_triple(
    const void* record, void*, std::uint32_t band) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto index = (address - 0x004A1B68U) / 0x48U;
  event("t=" + hex32(index) + ':' + hex32(band));
  return active->records[band & 3U];
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-record vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("incomplete action-record row");
    }
    vector.operation = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing selection");
    vector.selection = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing band");
    vector.band = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing enabled mode");
    vector.enabled_mode = static_cast<std::uint32_t>(std::stoul(field));
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing records");
    std::istringstream records(field);
    std::string value;
    for (std::uint32_t index = 0; index < 4; ++index) {
      if (!std::getline(records, value, ',')) {
        throw std::runtime_error("incomplete record values");
      }
      vector.records[index] = static_cast<std::uint8_t>(number(value));
    }
    vectors.push_back(vector);
  }
  return vectors;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = action_record_count_dependencies();
    hooks.condition_band = &condition_band;
    hooks.configuration_clear = &configuration_clear;
    hooks.record_triple = &record_triple;

    for (const auto& vector : load(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      active = const_cast<Vector*>(&vector);
      events.clear();
      const auto result = vector.operation == 0x00467676U
          ? static_cast<std::uint32_t>(count_action_records_467676(vector.selection))
          : 0xFFFFFFFFU;
      std::cout << "name=" << vector.name << " result=" << hex32(result)
                << " events=" << events << '\n';
    }
    active = nullptr;
    reset_action_record_count_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
