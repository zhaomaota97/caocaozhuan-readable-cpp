#pragma once

#include <cstdint>

namespace caocao::native {

struct ExceptionFrameChainEntry {
  std::int32_t next;
  std::uint32_t callback;
};

struct ExceptionFrameChainTable {
  std::uint32_t reserved;
  std::int32_t count;
  const ExceptionFrameChainEntry* entries;
};

// Recover 0x00482170. Walk the frame's current exception-chain index until it
// reaches stop_index, invoking each non-null callback through
// __CallSettingFrame with language value 0x103 and EBP based on the frame
// object. Invalid indices terminate through the registered runtime abort path.
// On a callback exception, publish the current index before propagating.
void __cdecl cleanup_exception_frame_chain(
    void* frame_object, void* unused_state,
    const ExceptionFrameChainTable* table, std::int32_t stop_index);

}  // namespace caocao::native
