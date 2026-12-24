#include <caocao/native/runtime_stack_probe.hpp>

#include <cstdint>

namespace caocao::native {

#if defined(_M_IX86)
namespace {

extern "C" __declspec(naked) void __cdecl runtime_stack_probe_16() noexcept {
  __asm {
    push ecx
    cmp eax, 1000h
    lea ecx, [esp + 8]
    jb probe_tail
  probe_pages:
    sub ecx, 1000h
    sub eax, 1000h
    test dword ptr [ecx], eax
    cmp eax, 1000h
    jae probe_pages
  probe_tail:
    sub ecx, eax
    mov eax, esp
    test dword ptr [ecx], eax
    mov esp, ecx
    mov ecx, dword ptr [eax]
    mov eax, dword ptr [eax + 4]
    push eax
    ret
  }
}

}  // namespace

__declspec(naked) std::uint32_t __stdcall run_runtime_stack_probe_16(
    std::uint32_t) noexcept {
  __asm {
    push ebx
    mov ebx, esp
    mov eax, dword ptr [ebx + 8]
    call runtime_stack_probe_16
    mov eax, ebx
    sub eax, esp
    mov esp, ebx
    pop ebx
    ret 4
  }
}
#else
std::uint32_t __stdcall run_runtime_stack_probe_16(
    std::uint32_t) noexcept {
  return 0U;
}
#endif

}  // namespace caocao::native
