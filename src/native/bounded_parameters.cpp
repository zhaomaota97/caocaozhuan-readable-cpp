#include <caocao/native/bounded_parameters.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {

void __fastcall store_bounded_parameter_406f54(
    void* object, void*, std::uint32_t selector,
    std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  switch (selector & 0xFFU) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      bytes[0x15U + (selector & 0xFFU)] = static_cast<std::uint8_t>(
          value < 0xFFU ? value : 0xFFU);
      break;
    case 5: {
      const auto bounded = value < 500U ? value : 500U;
      std::memcpy(bytes + 0x1C, &bounded, sizeof(bounded));
      break;
    }
    case 6:
      bytes[0x20] = static_cast<std::uint8_t>(
          value < 250U ? value : 250U);
      break;
    default:
      break;
  }
}

}  // namespace caocao::native
