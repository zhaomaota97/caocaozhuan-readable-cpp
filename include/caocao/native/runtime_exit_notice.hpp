#pragma once

#include <cstdint>

namespace caocao::native {

using RuntimeExitNoticeEntry = void(__cdecl*)(std::uint32_t notice) noexcept;
using RuntimeExitCallback = void(__cdecl*)() noexcept;

struct RuntimeExitNoticeDependencies {
  std::uint32_t* exit_mode;
  std::uint32_t* diagnostic_mode;
  RuntimeExitNoticeEntry report_notice;
  RuntimeExitCallback* callback_slot;
};

RuntimeExitNoticeDependencies& runtime_exit_notice_dependencies() noexcept;
void reset_runtime_exit_notice_dependencies() noexcept;

// Emit the two native shutdown notices and invoke the optional registered
// callback only when the exit mode is one, or when exit mode is zero and the
// diagnostic mode is one. All other combinations leave every dependency idle.
void __cdecl publish_runtime_exit_notices() noexcept;

}  // namespace caocao::native
