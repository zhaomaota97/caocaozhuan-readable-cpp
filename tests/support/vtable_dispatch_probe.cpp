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
  void* first_compare_object = nullptr;
  std::uint32_t first_compare_argument0 = 0;
  std::uint32_t first_compare_argument1 = 0;
  void* second_compare_object = nullptr;
  std::uint32_t second_compare_argument0 = 0;
  std::uint32_t second_compare_argument1 = 0;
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

struct CompareCallback {
  static std::uint32_t __fastcall invoke(
      void* object, void*, std::uint32_t first,
      std::uint32_t second) noexcept {
    auto& state = *active_callback;
    state.calls += 1U;
    if (state.calls == 1U) {
      state.first_compare_object = object;
      state.first_compare_argument0 = first;
      state.first_compare_argument1 = second;
      return 0x11223344U;
    }
    state.second_compare_object = object;
    state.second_compare_argument0 = first;
    state.second_compare_argument1 = second;
    return 0x01020304U;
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
  std::array<std::uint8_t, 0x58> vtable{};
  std::uintptr_t method = 0;
  std::size_t field_offset = 0;
  std::size_t vtable_offset = 0;
  std::uint32_t replacement = 0;
  std::uint32_t result = 0;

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
  } else if (vector.function == 0x0046cb68U) {
    method = reinterpret_cast<std::uintptr_t>(CompareCallback::invoke);
    vtable_offset = 0x54U;
  } else {
    throw std::runtime_error("unknown vector function: " + vector.name);
  }

  std::memcpy(vtable.data() + vtable_offset, &method, sizeof(method));
  const auto table_address = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &table_address, sizeof(table_address));
  auto* field = reinterpret_cast<std::uint32_t*>(object.data() + field_offset);
  if (vector.function != 0x0046cb68U) *field = vector.field;

  CallbackState state;
  state.object = object.data();
  state.field = field;
  state.replacement = replacement;
  active_callback = &state;
  if (vector.function == 0x00463e95U) {
    caocao::native::decrement_and_dispatch_463e95(object.data());
  } else if (vector.function == 0x00464d2bU) {
    caocao::native::store_and_dispatch_464d2b(
        object.data(), vector.argument0, vector.argument1);
  } else {
    result = static_cast<std::uint32_t>(
        caocao::native::compare_via_vtable_54_46cb68(
            object.data(), vector.argument0, vector.argument1,
            vector.field));
  }
  active_callback = nullptr;

  if (vector.function == 0x0046cb68U) {
    std::cout << "name=" << vector.name << " result=";
    print_hex(result);
    std::cout << " calls=" << state.calls << " first_ecx="
              << (state.first_compare_object == object.data() ? 1 : 0)
              << " first_arg0=";
    print_hex(state.first_compare_argument0);
    std::cout << " first_arg1=";
    print_hex(state.first_compare_argument1);
    std::cout << " second_ecx="
              << (state.second_compare_object == object.data() ? 1 : 0)
              << " second_arg0_low=";
    print_hex(state.second_compare_argument0 & 0xffU);
    const auto object_bits = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object.data()));
    std::cout << " second_arg0_high_ecx="
              << ((state.second_compare_argument0 & 0xffffff00U) ==
                          (object_bits & 0xffffff00U)
                      ? 1 : 0)
              << " second_arg1=";
    print_hex(state.second_compare_argument1);
    std::cout << '\n';
    return;
  }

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
