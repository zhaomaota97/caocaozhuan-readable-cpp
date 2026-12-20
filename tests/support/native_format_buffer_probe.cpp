#include <caocao/native/character_output.hpp>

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
  std::string format;
  bool string_first = false;
  std::uint32_t argument1 = 0;
  std::uint32_t argument2 = 0;
  std::uint32_t argument3 = 0;
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open format-buffer vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 6U) throw std::runtime_error("bad format row");
    Vector vector;
    vector.name = fields[0];
    vector.format = fields[1];
    vector.string_first = number(fields[2]) != 0U;
    vector.argument1 = number(fields[3]);
    vector.argument2 = number(fields[4]);
    vector.argument3 = number(fields[5]);
    vectors.push_back(vector);
  }
  return vectors;
}

std::string bytes(const std::array<std::uint8_t, 64>& buffer) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto value : buffer) {
    stream << std::setw(2) << static_cast<unsigned>(value);
  }
  return stream.str();
}

std::string run(const Vector& vector) {
  std::array<char, 128> output{};
  output.fill(static_cast<char>(0xa5));
  constexpr char first_string[] = "ABC";
  if (vector.string_first) {
    caocao::native::format_into_buffer_480422(
        output.data(), vector.format.c_str(), first_string,
        vector.argument1, vector.argument2, vector.argument3);
  } else {
    caocao::native::format_into_buffer_480422(
        output.data(), vector.format.c_str(), vector.argument1,
        vector.argument2, vector.argument3);
  }
  std::array<std::uint8_t, 64> comparable{};
  std::memcpy(comparable.data(), output.data(), comparable.size());
  return "name=" + vector.name + " result=00000000 bytes=" +
         bytes(comparable);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
