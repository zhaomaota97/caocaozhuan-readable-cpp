#include <caocao/native/import_thunks.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::array<std::uintptr_t, 8> arguments;
  std::uintptr_t return_value;
};

struct CapturedCall {
  std::array<std::uintptr_t, 8> arguments{};
  std::uint32_t count = 0;
};

CapturedCall captured;
std::uintptr_t callback_return = 0;

std::uintptr_t __stdcall capture_dde(
    void* data, std::uint32_t data_size, void* conversation,
    void* item, std::uint32_t format, std::uint32_t transaction_type,
    std::uint32_t timeout, std::uint32_t* result) noexcept {
  captured.arguments = {
      reinterpret_cast<std::uintptr_t>(data), data_size,
      reinterpret_cast<std::uintptr_t>(conversation),
      reinterpret_cast<std::uintptr_t>(item), format, transaction_type,
      timeout, reinterpret_cast<std::uintptr_t>(result)};
  captured.count += 1U;
  return callback_return;
}

void __stdcall capture_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  captured.arguments = {
      reinterpret_cast<std::uintptr_t>(target_frame),
      reinterpret_cast<std::uintptr_t>(target_ip),
      reinterpret_cast<std::uintptr_t>(exception_record),
      reinterpret_cast<std::uintptr_t>(return_value), 0, 0, 0, 0};
  captured.count += 1U;
}

std::uintptr_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal vector value: " + text);
  }
  return static_cast<std::uintptr_t>(value);
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");

  std::vector<Vector> vectors;
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 11> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      if (index + 1U != fields.size()) {
        if (separator == std::string::npos) {
          throw std::runtime_error("malformed vector row: " + line);
        }
        start = separator + 1U;
      }
    }
    Vector vector;
    vector.name = fields[0];
    vector.function = static_cast<std::uint32_t>(parse_hex(fields[1]));
    for (std::size_t index = 0; index < vector.arguments.size(); ++index) {
      vector.arguments[index] = parse_hex(fields[index + 2U]);
    }
    vector.return_value = parse_hex(fields[10]);
    vectors.push_back(vector);
  }
  return vectors;
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

void run_vector(const Vector& vector) {
  captured = {};
  callback_return = vector.return_value;
  std::uintptr_t result = 0;
  if (vector.function == 0x0047c74eU) {
    const auto previous = caocao::native::dde_client_transaction_entry();
    caocao::native::set_dde_client_transaction_entry(&capture_dde);
    result = caocao::native::dde_client_transaction_47c74e(
        reinterpret_cast<void*>(vector.arguments[0]),
        static_cast<std::uint32_t>(vector.arguments[1]),
        reinterpret_cast<void*>(vector.arguments[2]),
        reinterpret_cast<void*>(vector.arguments[3]),
        static_cast<std::uint32_t>(vector.arguments[4]),
        static_cast<std::uint32_t>(vector.arguments[5]),
        static_cast<std::uint32_t>(vector.arguments[6]),
        reinterpret_cast<std::uint32_t*>(vector.arguments[7]));
    caocao::native::set_dde_client_transaction_entry(previous);
  } else if (vector.function == 0x00484ed0U) {
    const auto previous = caocao::native::rtl_unwind_entry();
    caocao::native::set_rtl_unwind_entry(&capture_unwind);
    caocao::native::rtl_unwind_484ed0(
        reinterpret_cast<void*>(vector.arguments[0]),
        reinterpret_cast<void*>(vector.arguments[1]),
        reinterpret_cast<void*>(vector.arguments[2]),
        reinterpret_cast<void*>(vector.arguments[3]));
    caocao::native::set_rtl_unwind_entry(previous);
  } else {
    throw std::runtime_error("unknown vector function: " + vector.name);
  }

  std::cout << "name=" << vector.name << " calls=" << captured.count
            << " args=";
  for (std::size_t index = 0; index < vector.arguments.size(); ++index) {
    if (index != 0) std::cout << ',';
    print_hex(static_cast<std::uint32_t>(captured.arguments[index]));
  }
  std::uint32_t matches = 0;
  const std::size_t compared = vector.function == 0x0047c74eU ? 8U : 4U;
  for (std::size_t index = 0; index < compared; ++index) {
    if (captured.arguments[index] == vector.arguments[index]) {
      matches |= 1U << index;
    }
  }
  std::cout << " matches=";
  print_hex(matches);
  if (vector.function == 0x0047c74eU) {
    std::cout << " result=";
    print_hex(static_cast<std::uint32_t>(result));
  }
  std::cout << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2 && argc != 3) return 2;
  for (const auto& vector : load_vectors(argv[1])) {
    if (argc == 2 || vector.name == argv[2]) run_vector(vector);
  }
  return 0;
}
