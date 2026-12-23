#include <caocao/native/exception_register_bridge.hpp>

#include <caocao/native/exception_frame_bridge.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl dispatch_register_exception_frame_impl(
    void* exception_record, void* frame, std::uint32_t context,
    std::uint32_t frame_flags, void* incoming_register) noexcept {
  return exception_frame_dispatch_dependencies()(
      exception_record, frame, context, frame_flags, incoming_register,
      nullptr, nullptr, 0U);
}

}  // namespace

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __cdecl
dispatch_register_exception_frame(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    sub esp, 4
    push ebx
    push esi
    push edi
    cld
    mov dword ptr [ebp - 4], eax
    push dword ptr [ebp - 4]
    push dword ptr [ebp + 14h]
    push dword ptr [ebp + 10h]
    push dword ptr [ebp + 0Ch]
    push dword ptr [ebp + 8]
    call dispatch_register_exception_frame_impl
    add esp, 14h
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret
  }
}
#else
std::uint32_t __cdecl dispatch_register_exception_frame(
    void* exception_record, void* frame, std::uint32_t context,
    std::uint32_t frame_flags) noexcept {
  return dispatch_register_exception_frame_impl(
      exception_record, frame, context, frame_flags, nullptr);
}
#endif

}  // namespace caocao::native
