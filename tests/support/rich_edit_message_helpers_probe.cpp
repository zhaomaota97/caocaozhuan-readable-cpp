#include <caocao/native/rich_edit_message_helpers.hpp>

#include <cstddef>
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
  std::int32_t index{};
  std::uint32_t choice{};
  std::int32_t message_result{};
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

void __fastcall play_forced(
    void* state, void*, std::int32_t sound) noexcept {
  events += "p=" + hex32(pointer_value(state)) + ':' +
            hex32(static_cast<std::uint32_t>(sound)) + '/';
}

std::uint32_t __cdecl read_choice(const void*, std::int32_t) noexcept {
  return active->choice;
}

std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  events += "m=" + hex32(pointer_value(window)) + ':' + hex32(message) + ':' +
            hex32(wparam) + ':' +
            hex32(static_cast<std::uint32_t>(lparam)) + '/';
  return active->message_result;
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open rich-edit vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("incomplete rich-edit row");
    }
    vector.operation = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing index");
    vector.index = static_cast<std::int32_t>(number(field));
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing choice");
    vector.choice = number(field);
    if (!std::getline(row, field, '\t')) {
      throw std::runtime_error("missing message result");
    }
    vector.message_result = static_cast<std::int32_t>(number(field));
    vectors.push_back(vector);
  }
  return vectors;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = rich_edit_message_dependencies();
    hooks.play_forced_sound = &play_forced;
    hooks.read_choice = &read_choice;
    hooks.send_message = &send_message;

    alignas(4) std::uint8_t object[0x20]{};
    *reinterpret_cast<std::uint32_t*>(object + 0x10) = 0x61000000U;
    *reinterpret_cast<std::uint32_t*>(object + 0x18) = 0x62000000U;

    for (const auto& vector : load(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      active = const_cast<Vector*>(&vector);
      events.clear();
      std::uint32_t result = 0;
      if (vector.operation == 0x00465392U) {
        update_fixed_rich_edit_bold_465392();
      } else if (vector.operation == 0x00465453U) {
        result = static_cast<std::uint32_t>(rich_edit_choice_bias_465453(
            object, nullptr, vector.index));
      } else {
        result = 0xFFFFFFFFU;
      }
      std::cout << "name=" << vector.name << " result=" << hex32(result)
                << " events=" << events << '\n';
    }
    active = nullptr;
    reset_rich_edit_message_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
