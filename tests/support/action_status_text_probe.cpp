#include <caocao/native/action_status_text.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstdint>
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
  std::uint32_t unit_index = 0;
  std::uint32_t flags = 0;
  std::uint32_t status = 0;
  std::uint32_t stats[5]{};
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open status-text vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 9U) throw std::runtime_error("bad status-text row");
    Vector vector;
    vector.name = fields[0];
    vector.unit_index = number(fields[1]);
    vector.flags = number(fields[2]);
    vector.status = number(fields[3]);
    for (std::size_t index = 0; index < 5U; ++index) {
      vector.stats[index] = number(fields[4U + index]);
    }
    vectors.push_back(vector);
  }
  return vectors;
}

std::string text;

int __stdcall capture_text(void*, const char* value) noexcept {
  text = value;
  return 1;
}

std::string hex(const std::string& value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const unsigned char byte : value) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

std::string run(const Vector& vector) {
  caocao::native::seed_differential_unit_records_4b2c50(0U);
  if (vector.unit_index != 0xffU) {
    auto* const record = caocao::native::differential_unit_record_4b2c50(
        vector.unit_index);
    record[0x1e] = static_cast<std::uint8_t>(vector.flags);
    record[0x0d] = static_cast<std::uint8_t>(vector.status);
    constexpr std::size_t offsets[5] = {0x18U, 0x1aU, 0x19U, 0x1bU, 0x1cU};
    for (std::size_t index = 0; index < 5U; ++index) {
      record[offsets[index]] = static_cast<std::uint8_t>(vector.stats[index]);
    }
  }
  text.clear();
  caocao::native::set_action_status_text_478a0f(
      reinterpret_cast<void*>(0x00610000U),
      static_cast<std::uint8_t>(vector.unit_index));
  return "name=" + vector.name + " text=" + hex(text);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    auto& hooks = caocao::native::action_status_text_dependencies();
    hooks.set_window_text = &capture_text;
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    caocao::native::reset_action_status_text_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
