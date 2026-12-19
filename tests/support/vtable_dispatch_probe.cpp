#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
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
  std::uint32_t field;
  std::uint32_t argument0;
  std::uint32_t argument1;
};

struct CallbackState {
  void* object = nullptr;
  std::uint32_t* field = nullptr;
  std::uint32_t calls = 0;
  void* received_object = nullptr;
  std::uint32_t field_seen = 0;
  std::uint32_t argument_seen = 0;
  std::uint32_t replacement = 0;
};

CallbackState* active_callback = nullptr;

struct DecrementCallback {
  static void __fastcall invoke(void* object, void*) noexcept {
    auto& state = *active_callback;
    state.calls += 1U;
    state.received_object = object;
    state.field_seen = *state.field;
    *state.field = state.replacement;
  }
};

struct StoreCallback {
  static void __fastcall invoke(
      void* object, void*, std::uint32_t argument) noexcept {
    auto& state = *active_callback;
    state.calls += 1U;
    state.received_object = object;
    state.field_seen = *state.field;
    state.argument_seen = argument;
    *state.field = state.replacement;
  }
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("invalid hexadecimal vector value: " + text);
  }
  return static_cast<std::uint32_t>(value);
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
    std::array<std::string, 5> fields;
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
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4])});
  }
  return vectors;
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

void run_vector(const Vector& vector) {
  std::array<std::uint8_t, 0x100> object{};
  std::array<std::uint8_t, 0x44> vtable{};
  std::uintptr_t method = 0;
  std::size_t field_offset = 0;
  std::size_t vtable_offset = 0;
  std::uint32_t replacement = 0;

  if (vector.function == 0x00463e95U) {
    method = reinterpret_cast<std::uintptr_t>(&DecrementCallback::invoke);
    field_offset = 0x20U;
    vtable_offset = 0x40U;
    replacement = 0xdeadbeefU;
  } else if (vector.function == 0x00464d2bU) {
    method = reinterpret_cast<std::uintptr_t>(&StoreCallback::invoke);
    field_offset = 0x1cU;
    vtable_offset = 0x3cU;
    replacement = 0xcafebabeU;
  } else {
    throw std::runtime_error("unknown vector function: " + vector.name);
  }

  std::memcpy(vtable.data() + vtable_offset, &method, sizeof(method));
  const auto table_address = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &table_address, sizeof(table_address));
  auto* field = reinterpret_cast<std::uint32_t*>(object.data() + field_offset);
  *field = vector.field;

  CallbackState state;
  state.object = object.data();
  state.field = field;
  state.replacement = replacement;
  active_callback = &state;
  if (vector.function == 0x00463e95U) {
    caocao::native::decrement_and_dispatch_463e95(object.data());
  } else {
    caocao::native::store_and_dispatch_464d2b(
        object.data(), vector.argument0, vector.argument1);
  }
  active_callback = nullptr;

  std::cout << "name=" << vector.name << " field=";
  print_hex(*field);
  std::cout << " calls=" << state.calls << " ecx="
            << (state.received_object == state.object ? 1 : 0) << " seen=";
  print_hex(state.field_seen);
  std::cout << " arg=";
  print_hex(state.argument_seen);
  std::cout << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector : load_vectors(argv[1])) run_vector(vector);
  return 0;
}
