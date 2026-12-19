#pragma once

#include <cstdint>

namespace caocao::native {

using GetTickCountEntry = std::uint32_t(__stdcall*)();

void set_get_tick_count_entry(GetTickCountEntry entry) noexcept;
GetTickCountEntry get_tick_count_entry_function() noexcept;

std::uint32_t tick_count_divided_by_50_47eb97() noexcept;

}  // namespace caocao::native
