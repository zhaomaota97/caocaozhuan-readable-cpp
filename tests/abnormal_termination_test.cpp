#include <caocao/native/runtime_primitives.hpp>

#include <array>
#include <cstdint>
#include <intrin.h>

int main() {
  alignas(4) std::array<std::uint32_t, 4> registration{};
  alignas(4) std::array<std::uint32_t, 4> nested{};
  registration[1] = 0x00480f10U;
  registration[2] = 0x11223344U;
  registration[3] = reinterpret_cast<std::uint32_t>(nested.data());
  nested[3] = 0x11223344U;
  const auto previous = __readfsdword(0);
  __writefsdword(0, reinterpret_cast<std::uint32_t>(registration.data()));
  const auto matched = caocao::native::abnormal_termination_480f9a();
  nested[3] = 0x11223345U;
  const auto mismatched = caocao::native::abnormal_termination_480f9a();
  __writefsdword(0, previous);
  if (matched != 1U) return 1;
  if (mismatched != 0U) return 2;
  return 0;
}
