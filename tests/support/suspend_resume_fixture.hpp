#pragma once

#include <caocao/native/suspend_resume.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <sstream>
#include <string>
#include <vector>

namespace suspend_resume_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t field_14 = 0;
  std::uint32_t field_18 = 0;
  std::uint32_t field_1c = 0;
  std::uint32_t field_20 = 0;
};

inline const Vector* current = nullptr;
inline std::string events;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string ascii(std::initializer_list<unsigned char> bytes) {
  return std::string(bytes.begin(), bytes.end());
}

inline void append(const std::string& event) {
  events += event;
  events += ';';
}

inline void __cdecl pause_mci() noexcept {
  append(ascii({109, 99, 105, 45, 112, 97, 117, 115, 101}));
}

inline void __fastcall pause_cd(void* holder, void*) noexcept {
  append(ascii({99, 100, 45, 112, 97, 117, 115, 101, 61}) +
         hex32(pointer_value(holder)));
}

inline void __fastcall stop_direct_sound(void* state, void*) noexcept {
  append(ascii({115, 111, 117, 110, 100, 45, 115, 116, 111, 112, 61}) +
         hex32(pointer_value(state)));
}

inline std::uint32_t __fastcall get_field_14(const void* object, void*) noexcept {
  append(ascii({103, 101, 116, 49, 52, 61}) +
         hex32(pointer_value(object)));
  return current->field_14;
}

inline void __fastcall set_field_14(
    void* object, void*, std::uint32_t value) noexcept {
  append(ascii({115, 101, 116, 49, 52, 61}) +
         hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::uint32_t __fastcall get_field_18(const void* object, void*) noexcept {
  append(ascii({103, 101, 116, 49, 56, 61}) +
         hex32(pointer_value(object)));
  return current->field_18;
}

inline void __fastcall set_field_18(
    void* object, void*, std::uint32_t value) noexcept {
  append(ascii({115, 101, 116, 49, 56, 61}) +
         hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::uint32_t __fastcall get_field_1c(const void* object, void*) noexcept {
  append(ascii({103, 101, 116, 49, 67, 61}) +
         hex32(pointer_value(object)));
  return current->field_1c;
}

inline void __fastcall set_field_1c(
    void* object, void*, std::uint32_t value) noexcept {
  append(ascii({115, 101, 116, 49, 67, 61}) +
         hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::uint32_t __fastcall get_field_20(const void* object, void*) noexcept {
  append(ascii({103, 101, 116, 50, 48, 61}) +
         hex32(pointer_value(object)));
  return current->field_20;
}

inline void __fastcall set_field_20(
    void* object, void*, std::uint32_t value) noexcept {
  append(ascii({115, 101, 116, 50, 48, 61}) +
         hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::int32_t __fastcall resume_direct_sound(void* state, void*) noexcept {
  append(ascii({115, 111, 117, 110, 100, 45, 114, 101, 115, 117, 109, 101, 61}) +
         hex32(pointer_value(state)));
  return 1;
}

inline std::uint32_t __fastcall resume_cd(void* holder, void*) noexcept {
  append(ascii({99, 100, 45, 114, 101, 115, 117, 109, 101, 61}) +
         hex32(pointer_value(holder)));
  return 1;
}

inline std::uint32_t __cdecl resume_mci() noexcept {
  append(ascii({109, 99, 105, 45, 114, 101, 115, 117, 109, 101}));
  return 1;
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  suspend_resume_dependencies() = {
      &pause_mci,
      &pause_cd,
      &stop_direct_sound,
      &get_field_14,
      &set_field_14,
      &get_field_18,
      &set_field_18,
      &get_field_1c,
      &set_field_1c,
      &get_field_20,
      &set_field_20,
      &resume_direct_sound,
      &resume_cd,
      &resume_mci,
  };

  if (vector.function == 0x0047BD26U) {
    suspend_audio_and_preserve_layout_47bd26();
  } else {
    resume_audio_and_preserve_layout_47bd9d();
  }

  const auto output = ascii({110, 97, 109, 101, 61}) + vector.name +
                      ascii({32, 116, 114, 97, 99, 101, 61}) + events +
                      ascii({32, 114, 101, 115, 117, 108, 116, 61}) +
                      hex32(0);
  reset_suspend_resume_dependencies();
  current = nullptr;
  return output;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 6U) continue;
    vectors.push_back({
        fields[0],
        parse_word(fields[1]),
        parse_word(fields[2]),
        parse_word(fields[3]),
        parse_word(fields[4]),
        parse_word(fields[5]),
    });
  }
  return vectors;
}

}  // namespace suspend_resume_test_support
