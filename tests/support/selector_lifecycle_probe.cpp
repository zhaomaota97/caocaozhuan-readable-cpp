#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/selector_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t variant;
};

std::uintptr_t registered_callback = 0;

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

std::int32_t __cdecl capture_registration(std::uintptr_t callback) {
  registered_callback = callback;
  return 1;
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 5> fields;
  std::size_t start = 0;
  for (std::size_t index = 0; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]), parse_hex(fields[2])};
}

std::string run_vector(const Vector& vector) {
  registered_callback = 0;
  seed_differential_selector_lifecycle_state(vector.variant);
  fixed_exit_registration_entry() = &capture_registration;

  if (vector.function == 0x0042678FU) {
    initialize_selector_entries_42678f();
  } else if (vector.function == 0x004267BEU) {
    destroy_selector_entries_4267be();
  } else if (vector.function == 0x00426780U) {
    initialize_selector_entries_and_register_exit_426780();
  } else if (vector.function == 0x004267E5U) {
    initialize_default_selector_4267e5();
  } else if (vector.function == 0x00426806U) {
    destroy_default_selector_426806();
  } else if (vector.function == 0x004267D6U) {
    initialize_default_selector_and_register_exit_4267d6();
  }

  reset_fixed_exit_registration_entry();
  const auto snapshot = selector_lifecycle_snapshot();
  const auto entries_hash = fnv1a(
      snapshot.entries_49cef8.data(), snapshot.entries_49cef8.size());
  const auto default_hash = fnv1a(
      snapshot.object_4a1100.data(), snapshot.object_4a1100.size());

  return std::string("case=") + vector.name +
         " result=" + hex32(0) +
         " entries=" + hex32(entries_hash) +
         " default=" + hex32(default_hash) +
         " registration=" + hex32(static_cast<std::uint32_t>(
             registered_callback));
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) std::cout << run_vector(parse_vector(line)) << '\n';
  }
  return 0;
}
