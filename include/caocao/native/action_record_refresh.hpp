#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordResetEntry = void(__fastcall*)(void* receiver,
                                                  void* unused_edx) noexcept;
using ActionRecordSelectEntry = void*(__fastcall*)(void* receiver,
                                                    void* unused_edx,
                                                    std::int32_t index) noexcept;
using ActionRecordApplyEntry = void(__fastcall*)(void* receiver,
                                                  void* unused_edx,
                                                  void* record) noexcept;

struct ActionRecordRefreshDependencies {
  ActionRecordResetEntry reset_465392;
  ActionRecordSelectEntry select_463f9c;
  ActionRecordApplyEntry apply_4688eb;
};

ActionRecordRefreshDependencies& action_record_refresh_dependencies() noexcept;
void reset_action_record_refresh_dependencies() noexcept;

// Native function 0x00468BD1. For a signed nonnegative index, call the reset
// method, resolve the selected record through 0x00463F9C, and apply that exact
// pointer through 0x004688EB. Negative indices perform no calls.
void __fastcall action_record_refresh_468bd1(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

}  // namespace caocao::native
