#include <caocao/native/autodll_crt_memory.hpp>

namespace caocao::native {

void* __cdecl fill_autodll_memory(
    void* destination, std::int32_t value, std::uint32_t count) noexcept {
  void* const result = destination;
  auto* output = static_cast<unsigned char*>(destination);
  const auto byte = static_cast<unsigned char>(value);
  for (std::uint32_t index = 0; index < count; ++index) {
    output[index] = byte;
  }
  return result;
}

namespace {

char* copy_string_to_terminator(char* output, const char* source) noexcept {
  while ((*output++ = *source++) != '\0') {
  }
  return output;
}

}  // namespace

char* __cdecl copy_autodll_string(
    char* destination, const char* source) noexcept {
  char* const result = destination;
  copy_string_to_terminator(destination, source);
  return result;
}

char* __cdecl copy_autodll_string_with_zero_padding(
    char* destination, const char* source, std::uint32_t count) noexcept {
  char* const result = destination;
  while (count != 0U && *source != '\0') {
    *destination++ = *source++;
    --count;
  }
  while (count != 0U) {
    *destination++ = '\0';
    --count;
  }
  return result;
}

char* __cdecl concatenate_autodll_string(
    char* destination, const char* source) noexcept {
  char* const result = destination;
  while (*destination != '\0') ++destination;
  copy_string_to_terminator(destination, source);
  return result;
}

std::uint32_t __cdecl autodll_string_length(const char* text) noexcept {
  const char* cursor = text;
  while (*cursor != '\0') ++cursor;
  return static_cast<std::uint32_t>(cursor - text);
}

void* __cdecl move_autodll_memory(
    void* destination, const void* source, std::uint32_t count) noexcept {
  void* const result = destination;
  auto* output = static_cast<unsigned char*>(destination);
  const auto* input = static_cast<const unsigned char*>(source);
  const auto output_address = reinterpret_cast<std::uintptr_t>(output);
  const auto input_address = reinterpret_cast<std::uintptr_t>(input);
  if (output_address < input_address) {
    for (std::uint32_t index = 0; index < count; ++index) {
      output[index] = input[index];
    }
  } else if (output_address > input_address) {
    for (std::uint32_t index = count; index != 0; --index) {
      output[index - 1] = input[index - 1];
    }
  }
  return result;
}

void* __cdecl move_autodll_memory_duplicate(
    void* destination, const void* source, std::uint32_t count) noexcept {
  return move_autodll_memory(destination, source, count);
}

}  // namespace caocao::native
