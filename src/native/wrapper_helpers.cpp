#include <caocao/native/wrapper_helpers.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {

void* clear_six_stride_and_return_4731ec(void* object) noexcept {
  clear_six_stride_state_473179(object);
  return object;
}

void* identity_and_return_44f940(void* object) noexcept {
  (void)pointer_self_45f710(object);
  return object;
}

void* clear_first_u32_and_return_4032b0(void* object) noexcept {
  return clear_first_u32_403320(object);
}

void* identity_offset_four_and_return_418ac0(void* object) noexcept {
  (void)pointer_self_45f710(
      static_cast<const std::uint8_t*>(object) + 4U);
  return object;
}

void* identity_offset_2cb_and_return_425a90(void* object) noexcept {
  (void)pointer_self_45f710(
      static_cast<const std::uint8_t*>(object) + 0x2cbU);
  return object;
}

void* identity_offset_425_and_return_406580(void* object) noexcept {
  (void)pointer_self_45f710(
      static_cast<const std::uint8_t*>(object) + 0x425U);
  return object;
}

void* set_word_ffff_and_clear_byte_42b4b0(void* object) noexcept {
  set_word_ffff_42aab0(object);
  static_cast<std::uint8_t*>(object)[8] = 0;
  return object;
}

void query_word_bit_44f860(
    const void* object, std::uint32_t value) noexcept {
  (void)word_bit_and_value_44f7f0(
      static_cast<const std::uint8_t*>(object) + 0x3d08U, value);
}

void query_word_bit_44f7d0(
    const void* object, std::uint32_t value) noexcept {
  (void)word_bit_and_value_44f7f0(
      static_cast<const std::uint8_t*>(object) + 0x3d04U, value);
}

std::uint32_t small_record_entry_40beb8(
    std::uint32_t index) noexcept {
  return index < 0x68U ? 0x004a1140U + index * 0x19U : 0U;
}

}  // namespace caocao::native
