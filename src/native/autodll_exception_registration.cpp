#include <caocao/native/autodll_exception_registration.hpp>

#include <cstdint>

namespace caocao::native {

#if defined(_M_IX86)
#pragma warning(push)
#pragma warning(disable : 4733)
__declspec(naked) void __cdecl seh_prolog_autodll(
    std::uint32_t, std::uint32_t) noexcept {
  __asm {
    push 10002590h
    mov eax, dword ptr fs:[0]
    push eax
    mov eax, dword ptr [esp + 0x10]
    mov dword ptr [esp + 0x10], ebp
    lea ebp, [esp + 0x10]
    sub esp, eax
    push ebx
    push esi
    push edi
    mov eax, dword ptr [ebp - 8]
    mov dword ptr [ebp - 0x18], esp
    push eax
    mov eax, dword ptr [ebp - 4]
    mov dword ptr [ebp - 4], 0FFFFFFFFh
    mov dword ptr [ebp - 8], eax
    lea eax, [ebp - 0x10]
    mov dword ptr fs:[0], eax
    ret
  }
}

__declspec(naked) void __cdecl seh_epilog_autodll() noexcept {
  __asm {
    mov ecx, dword ptr [ebp - 0x10]
    mov dword ptr fs:[0], ecx
    pop ecx
    pop edi
    pop esi
    pop ebx
    leave
    push ecx
    ret
  }
}
#pragma warning(pop)
#else
void __cdecl seh_prolog_autodll(std::uint32_t, std::uint32_t) noexcept {}
void __cdecl seh_epilog_autodll() noexcept {}
#endif

}  // namespace caocao::native
