#include <caocao/native/stage_resource_name.hpp>

#include <caocao/native/scalar_fields.hpp>

#include <array>

namespace caocao::native {

void __cdecl format_stage_resource_name_41a995(
    char* output, std::uint32_t stage, std::int32_t kind) noexcept {
  std::array<char, 10> name = {'S', 'V', '0', '0', 'D', '.', 'E', '5', 'S',
                               '\0'};
  name[2] = static_cast<char>(stage / 10U + 0x30U);
  name[3] = static_cast<char>(stage % 10U + 0x30U);
  if (kind == 1) name[4] = 'E';
  else if (kind == 2) name[4] = 'S';
  (void)string_copy_47fc7d(output, name.data());
}

}  // namespace caocao::native
