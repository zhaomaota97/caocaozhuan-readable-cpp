#include <caocao/native/unit_class_attack_editor.hpp>

#include <cstdint>
#include <cstring>

int main() {
  using namespace caocao::native;
  reset_unit_class_attack_editor_fallback();

  for (std::uint8_t index = 0; index < kUnitClassCount; ++index) {
    const auto* const name = unit_class_attack_editor_name(index);
    if (name == nullptr || name[0] == '\0') return 1;
    if (unit_class_attack_range(index) != 0U) return 2;
  }
  if (std::strcmp(unit_class_attack_editor_name(0), "\xC8\xBA\xD0\xDB") != 0) {
    return 3;
  }
  if (unit_class_attack_editor_name(kUnitClassCount)[0] != '\0') return 4;

  if (!set_unit_class_attack_range(0U, 15U)) return 5;
  if (!set_unit_class_attack_range(52U, 7U)) return 6;
  if (unit_class_attack_range(0U) != 15U ||
      unit_class_attack_range(52U) != 7U) {
    return 7;
  }
  if (set_unit_class_attack_range(53U, 1U)) return 8;
  if (set_unit_class_attack_range(0U, 16U)) return 9;
  if (unit_class_attack_range(0U) != 15U) return 10;

  reset_unit_class_attack_editor_fallback();
  if (unit_class_attack_range(0U) != 0U ||
      unit_class_attack_range(52U) != 0U) {
    return 11;
  }
  return 0;
}
