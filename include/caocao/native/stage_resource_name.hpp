#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x0041A995. Copy the fixed "SV00D.E5S" template after
// replacing bytes two and three with unsigned stage/10 and stage%10 plus the
// ASCII digit base, and replacing byte four with E for kind one, S for kind
// two and D for every other kind. No two-digit clamp is applied to the first
// generated character.
void __cdecl format_stage_resource_name_41a995(
    char* output, std::uint32_t stage, std::int32_t kind) noexcept;

}  // namespace caocao::native
