#include "support/destruct_cpp_exception_object_fixture.hpp"

#include <array>
#include <cstdint>
#include <utility>

int main() {
  using namespace destruct_cpp_exception_object_test_support;

  const Vector null_record{"null-record", false, true, 0x11223344U,
                           0x89ABCDEFU};
  if (run(null_record) !=
      "name=null-record status=SKIPPED object=00000000 result=PREVIOUS "
      "restored=YES") {
    return 1;
  }

  const Vector null_target{"null-target", true, false, 0x10203040U,
                           0x89ABCDEFU};
  if (run(null_target) !=
      "name=null-target status=SKIPPED object=00000000 result=00000000 "
      "restored=YES") {
    return 2;
  }

  const std::array<std::pair<std::uint32_t, std::uint32_t>, 6> cases{{
      {0U, 0U},
      {1U, 0xFFFFFFFFU},
      {0x004A1000U, 0x13579BDFU},
      {0x80000000U, 0x2468ACE0U},
      {0xFFFFFFFFU, 0x01020304U},
      {0xC001D00DU, 0xDEADBEEFU},
  }};
  for (const auto& [object, result] : cases) {
    const Vector vector{"callback", true, true, object, result};
    const auto expected = "name=callback status=INVOKED object=" + hex8(object) +
                          " result=" + hex8(result) + " restored=YES";
    if (run(vector) != expected) return 3;
  }

  return 0;
}
