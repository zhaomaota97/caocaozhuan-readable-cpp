#pragma once

#include <cstdint>

namespace caocao::native {

struct ExceptionCatchTypeDescriptor {
  std::uint32_t reserved0;
  std::uint32_t reserved1;
  std::uint8_t active;
};

struct ExceptionCatchHandlerDescriptor {
  std::uint32_t flags;
  const ExceptionCatchTypeDescriptor* type_descriptor;
  std::uint32_t destination_offset;
};

struct ExceptionCatchCopyDescriptor {
  std::uint32_t flags;
  std::uint32_t reserved0;
  std::uint32_t adjustment[3];
  std::uint32_t size;
  void* copy_function;
};

// Recover 0x00482460. Copy or convert the C++ exception object referenced by
// record+0x18 into frame+0x0C+handler destination offset. Pointer catches store
// an adjusted member pointer; ordinary catches move the descriptor-sized bytes;
// non-null copy functions are reached through the recovered member-call thunk.
// Every memory access follows the original IsBadReadPtr/IsBadWritePtr/IsBadCodePtr
// validation order, with failed validation routed through runtime termination.
void __cdecl copy_exception_catch_object(
    void* exception_record, void* frame_object,
    const ExceptionCatchHandlerDescriptor* handler,
    const ExceptionCatchCopyDescriptor* copy) noexcept;

}  // namespace caocao::native
