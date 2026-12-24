#include <caocao/native/runtime_exception_resume.hpp>

#include <cstdint>

namespace caocao::native {

#if defined(_M_IX86)
#pragma warning(push)
#pragma warning(disable : 4733)
__declspec(naked) void __stdcall resume_native_exception_context(
    void*, void*) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    push ecx
    push ebx
    push esi
    push edi
    mov eax, dword ptr [ebp + 0x0c]
    add eax, 0x0c
    mov dword ptr [ebp - 4], eax
    mov ebx, dword ptr fs:[0]
    mov eax, dword ptr [ebx]
    mov dword ptr fs:[0], eax
    mov eax, dword ptr [ebp + 8]
    mov ebx, dword ptr [ebp + 0x0c]
    mov esp, dword ptr [ebx - 4]
    mov ebp, dword ptr [ebp - 4]
    jmp eax
  }
}
#pragma warning(pop)
#else
void __stdcall resume_native_exception_context(void*, void*) noexcept {}
#endif

}  // namespace caocao::native
