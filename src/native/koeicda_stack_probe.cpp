#include <caocao/native/koeicda_stack_probe.hpp>

#include <cstdint>

namespace caocao::native {

#if defined(_M_IX86)
namespace {

extern "C" __declspec(naked) void __cdecl koeicda_stack_probe_raw() noexcept {
  __asm {
    cmp eax, 1000h
    jae probe_pages
    neg eax
    add eax, esp
    add eax, 4
    test dword ptr [eax], eax
    xchg eax, esp
    mov eax, dword ptr [eax]
    push eax
    ret
  probe_pages:
    push ecx
    lea ecx, [esp + 8]
  probe_loop:
    sub ecx, 1000h
    sub eax, 1000h
    test dword ptr [ecx], eax
    cmp eax, 1000h
    jae probe_loop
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

__declspec(naked) std::uint32_t __stdcall run_koeicda_stack_probe(
    std::uint32_t) noexcept {
  __asm {
    push ebx
    mov ebx, esp
    mov eax, dword ptr [ebx + 8]
    call koeicda_stack_probe_raw
    mov eax, ebx
    sub eax, esp
    mov esp, ebx
    pop ebx
    ret 4
  }
}
#else
std::uint32_t __stdcall run_koeicda_stack_probe(
    std::uint32_t) noexcept {
  return 0U;
}
#endif

}  // namespace caocao::native
