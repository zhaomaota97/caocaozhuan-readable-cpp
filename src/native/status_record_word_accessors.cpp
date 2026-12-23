#include <caocao/native/status_record_word_accessors.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

std::uint16_t* word_at(void* record, std::size_t offset) noexcept {
  return reinterpret_cast<std::uint16_t*>(
      static_cast<std::uint8_t*>(record) + offset);
}

std::uint32_t read_word_preserving_pointer_high(void* record,
                                                 std::size_t offset) noexcept {
  const auto pointer = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  return (pointer & 0xffff0000U) | *word_at(record, offset);
}

}  // namespace

std::uint32_t __fastcall read_status_record_state(void* record) noexcept {
  return read_word_preserving_pointer_high(record, 0x30U);
}

std::uint32_t __fastcall read_status_record_field_04(void* record) noexcept {
  return read_word_preserving_pointer_high(record, 0x04U);
}

std::uint32_t __fastcall read_status_record_field_06(void* record) noexcept {
  return read_word_preserving_pointer_high(record, 0x06U);
}

std::uint32_t __fastcall read_status_record_field_0a(void* record) noexcept {
  return read_word_preserving_pointer_high(record, 0x0aU);
}

std::uint32_t __fastcall read_status_record_field_0c(void* record) noexcept {
  return read_word_preserving_pointer_high(record, 0x0cU);
}

void __fastcall write_status_record_first_word(
    void* record, std::uint16_t value) noexcept {
  *word_at(record, 0U) = value;
}

void __fastcall write_status_record_field_2c(
    void* record, std::uint16_t value) noexcept {
  *word_at(record, 0x2cU) = value;
}

void __fastcall write_status_record_state(
    void* record, std::uint16_t value) noexcept {
  *word_at(record, 0x30U) = value;
}

}  // namespace caocao::native
