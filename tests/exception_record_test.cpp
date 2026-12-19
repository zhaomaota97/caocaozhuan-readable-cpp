#include <caocao/native/runtime_primitives.hpp>

#include <array>
#include <cstdint>

int main() {
  alignas(4) std::array<std::uint32_t, 8> record{};
  record[0] = 0xe06d7363U;
  record[4] = 3U;
  record[5] = 0x19930520U;
  record[6] = 0x11111111U;
  record[7] = 0U;
  void* pointer = record.data();
  if (caocao::native::is_cpp_exception_record_482430(&pointer) != 1U) {
    return 1;
  }
  record[7] = 1U;
  if (caocao::native::is_cpp_exception_record_482430(&pointer) != 0U) {
    return 2;
  }
  record[7] = 0U;
  record[5] = 0x19930521U;
  if (caocao::native::is_cpp_exception_record_482430(&pointer) != 0U) {
    return 3;
  }
  return 0;
}
