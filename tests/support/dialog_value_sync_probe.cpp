#include <caocao/native/dialog_value_sync.hpp>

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
using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation{};
  std::uint32_t current_value{};
  std::uint32_t expected{};
  std::uint32_t signed_mode{};
  std::uint32_t translated{};
  std::uint32_t set_result{};
  std::string current_text;
  std::string new_text;
  std::uint32_t captured{};
  std::uint32_t object4{};
  std::uint32_t object2c{};
  std::uint32_t window_text_result{};
};

Vector* active = nullptr;
std::string events;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::uint32_t load(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4);
  return value;
}

void store(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4);
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::uint32_t __stdcall get_integer(
    void*, std::int32_t, std::int32_t* flag, std::int32_t) noexcept {
  events += "g";
  *flag = static_cast<std::int32_t>(active->translated);
  return active->current_value;
}
std::int32_t __stdcall set_integer(
    void*, std::int32_t, std::uint32_t value, std::int32_t) noexcept {
  events += "s=" + hex32(value) + '/';
  return static_cast<std::int32_t>(active->set_result);
}
std::int32_t __stdcall get_text(
    void*, char* output, std::int32_t) noexcept {
  events += "x";
  const auto length = static_cast<std::int32_t>(active->current_text.size());
  std::memcpy(output, active->current_text.data(),
              static_cast<std::size_t>(length) + 1);
  return active->window_text_result;
}
std::int32_t __stdcall set_text(void*, const char* value) noexcept {
  events += "t=" + std::string(value) + '/';
  return static_cast<std::int32_t>(active->set_result);
}
void* __stdcall get_capture() noexcept {
  events += "c=" + hex32(active->captured) + '/';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(active->captured));
}
std::int32_t __stdcall release_capture() noexcept {
  events += "r/";
  return 1;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open dialog vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    std::getline(row, vector.name, '\t');
    const auto read = [&row](std::uint32_t* value) {
      std::string text;
      if (!std::getline(row, text, '\t')) return false;
      *value = number(text);
      return true;
    };
    if (!read(&vector.operation) || !read(&vector.current_value) ||
        !read(&vector.expected) || !read(&vector.signed_mode) ||
        !read(&vector.translated) || !read(&vector.set_result) ||
        !std::getline(row, vector.current_text, '\t') ||
        !std::getline(row, vector.new_text, '\t') ||
        !read(&vector.captured) || !read(&vector.object4) ||
        !read(&vector.object2c) || !read(&vector.window_text_result)) {
      throw std::runtime_error("incomplete dialog vector");
    }
    result.push_back(vector);
  }
  return result;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    active = nullptr;
    auto& hooks = dialog_value_sync_dependencies();
    hooks.get_dialog_item_int = &get_integer;
    hooks.set_dialog_item_int = &set_integer;
    hooks.get_window_text = &get_text;
    hooks.set_window_text = &set_text;
    hooks.get_capture = &get_capture;
    hooks.release_capture = &release_capture;

    for (const auto& vector : load_vectors(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      active = const_cast<Vector*>(&vector);
      events.clear();
      alignas(4) std::uint8_t object[0x30]{};
      store(object, 4, vector.object4);
      store(object, 0x2c, vector.object2c);
      std::uint32_t result = 0;
      if (vector.operation == 0x00468E1AU) {
        result = static_cast<std::uint32_t>(sync_dialog_uint_468e1a(
            nullptr, 0x123, vector.expected,
            static_cast<std::int32_t>(vector.signed_mode)));
      } else if (vector.operation == 0x00468E67U) {
        result = static_cast<std::uint32_t>(sync_window_text_468e67(
            nullptr, reinterpret_cast<const std::uint8_t*>(
                         vector.new_text.c_str())));
      } else if (vector.operation == 0x0046A72EU) {
        increment_and_release_capture_46a72e(object);
      } else {
        result = 0xffffffffU;
      }
      std::cout << "name=" << vector.name << " result=" << hex32(result)
                << " field2c=" << hex32(load(object, 0x2c))
                << " events=" << events << '\n';
    }
    active = nullptr;
    reset_dialog_value_sync_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
