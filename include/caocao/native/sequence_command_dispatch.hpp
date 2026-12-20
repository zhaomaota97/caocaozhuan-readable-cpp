#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

constexpr std::size_t kSequenceCommandHandlerCount = 0x6aU;

using SequenceCommandHandler = std::uint32_t (__cdecl*)(void*) noexcept;

struct SequenceCommandDispatchDependencies {
  std::array<SequenceCommandHandler, kSequenceCommandHandlerCount> handlers;
};

SequenceCommandDispatchDependencies&
sequence_command_dispatch_dependencies() noexcept;
void reset_sequence_command_dispatch_dependencies() noexcept;

// Native function 0x004109EF. Consume one packed command word, handle the two
// fixed results and the out-of-range default, otherwise dispatch the complete
// 0x02..0x6B range through the recovered command handler table.
std::uint32_t __cdecl dispatch_sequence_command_4109ef(
    void* packed_command) noexcept;

}  // namespace caocao::native
