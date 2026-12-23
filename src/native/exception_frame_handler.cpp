#include <caocao/native/exception_frame_handler.hpp>

#include <caocao/native/exception_frame_bridge.hpp>
#include <caocao/native/exception_unwind_restore.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t load_word(const void* object, std::uint32_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

void store_word(
    void* object, std::uint32_t offset, std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + offset) = value;
}

[[noreturn]] void tail_jump_exception_continuation(void* frame) noexcept;

#if defined(_M_IX86)
__declspec(naked) void tail_jump_exception_continuation(
    void*) noexcept {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov ebx, eax
    mov esp, dword ptr [ebx + 1Ch]
    mov ebp, dword ptr [ebx + 20h]
    jmp dword ptr [ebx + 18h]
  }
}
#else
[[noreturn]] void tail_jump_exception_continuation(void*) noexcept {
  __builtin_trap();
}
#endif

}  // namespace

std::uint32_t __cdecl handle_exception_frame(
    void* exception_record, void* frame, std::uint32_t context) noexcept {
#if defined(_M_IX86)
  __asm cld
#endif
  if ((load_word(exception_record, 0x04U) & 0x66U) != 0U) {
    store_word(frame, 0x24U, 1U);
    return 1U;
  }

  (void)exception_frame_dispatch_dependencies()(
      exception_record,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(frame, 0x0CU))),
      context, 0U,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(frame, 0x08U))),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(frame, 0x10U))),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(frame, 0x14U))),
      1U);
  if (load_word(frame, 0x24U) == 0U) {
    unwind_exception_frame(frame, exception_record);
  }
  tail_jump_exception_continuation(frame);
}

}  // namespace caocao::native
