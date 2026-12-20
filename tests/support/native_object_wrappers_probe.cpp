#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_wrappers.hpp>

#include <cstddef>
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
  std::uint32_t count{};
  std::uint8_t seed{};
};

void* active_object = nullptr;
std::string events;

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::string object_hex(const void* object, std::size_t size) {
  static constexpr char digits[] = "0123456789abcdef";
  const auto* bytes = static_cast<const std::uint8_t*>(object);
  std::string result(size * 2, '0');
  for (std::size_t index = 0; index < size; ++index) {
    result[index * 2] = digits[bytes[index] >> 4U];
    result[index * 2 + 1] = digits[bytes[index] & 0x0FU];
  }
  return result;
}

void event_for(void* object, const char* prefix) {
  events += prefix;
  events += std::to_string(static_cast<std::uint8_t*>(object) -
                           static_cast<std::uint8_t*>(active_object));
  events += '/';
}

void __fastcall destroy_surface(void* object, void*) noexcept {
  event_for(object, "s=");
}

void __fastcall destroy_base(void* object, void*) noexcept {
  event_for(object, "b=");
}

void __fastcall destroy_base_subobject(void*, void*) noexcept {
  events += "B=0/";
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open object-wrapper vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("incomplete object-wrapper row");
    }
    vector.operation = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing count");
    vector.count = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing seed");
    vector.seed = static_cast<std::uint8_t>(number(field));
    vectors.push_back(vector);
  }
  return vectors;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = native_object_wrapper_dependencies();
    hooks.destroy_surface = &destroy_surface;
    hooks.destroy_base = &destroy_base;
    native_object_composite_dependencies().destroy_base_subobject =
        &destroy_base_subobject;

    alignas(4) std::uint8_t object[0x120]{};
    active_object = object;
    for (const auto& vector : load(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      std::memset(object, vector.seed, sizeof(object));
      set_native_object_count_4b68c8(vector.count);
      events.clear();
      void* result = nullptr;
      std::string result_text = "void";
      if (vector.operation == 0x0047B2D0U) {
        result = initialize_surface_holder_47b2d0(object, nullptr);
        result_text = result == object ? "self" : "other";
      } else if (vector.operation == 0x0047B350U) {
        result = initialize_small_surface_holder_47b350(object, nullptr);
        result_text = result == object ? "self" : "other";
      } else if (vector.operation == 0x0047B120U) {
        destroy_surface_holder_47b120(object, nullptr);
      } else if (vector.operation == 0x0047B170U) {
        destroy_small_surface_holder_47b170(object, nullptr);
      } else if (vector.operation == 0x0047B080U) {
        result = initialize_surface_composite_47b080(object, nullptr);
        result_text = result == object ? "self" : "other";
      } else if (vector.operation == 0x0047AFF0U) {
        destroy_surface_composite_47aff0(object, nullptr);
      } else if (vector.operation == 0x0047B230U) {
        result = initialize_medium_surface_composite_47b230(object, nullptr);
        result_text = result == object ? "self" : "other";
      } else if (vector.operation == 0x0047B1C0U) {
        destroy_medium_surface_composite_47b1c0(object, nullptr);
      } else {
        result_text = "unknown";
      }
      const bool composite = vector.operation == 0x0047B080U ||
                             vector.operation == 0x0047AFF0U ||
                             vector.operation == 0x0047B230U ||
                             vector.operation == 0x0047B1C0U;
      std::cout << "name=" << vector.name << " result=" << result_text
                << " count=" << hex32(global_object_count_4b68c8())
                << " object=" << object_hex(object, composite ? 0x120 : 0x40)
                << " events=" << events << '\n';
    }
    active_object = nullptr;
    reset_native_object_composite_dependencies();
    reset_native_object_wrapper_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
