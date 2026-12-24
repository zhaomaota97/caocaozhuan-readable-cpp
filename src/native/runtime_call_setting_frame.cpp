#include <caocao/native/runtime_call_setting_frame.hpp>

#include <caocao/native/exception_context_capture.hpp>

#include <cstdint>

extern "C" void __cdecl publish_call_setting_frame_context(
    std::uint32_t selected_value, std::uint32_t accumulator,
    std::uint32_t frame_pointer) noexcept {
  caocao::native::capture_exception_context_from_selected_register(
      selected_value, accumulator, frame_pointer);
}

namespace caocao::native {

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __stdcall call_setting_frame_recovered(
    void*, void*, std::int32_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    sub esp, 4
    push ebx
    push ecx

    // The callback's EBP is the frame object plus its three-dword header.
    mov eax, dword ptr [ebp + 0Ch]
    add eax, 0Ch
    mov dword ptr [ebp - 4], eax
    mov ebx, dword ptr [ebp + 8]

    push eax
    push ebx
    push dword ptr [ebp + 10h]
    call publish_call_setting_frame_context
    add esp, 0Ch

    push ebp
    mov ebp, dword ptr [ebp - 4]
    push esi
    push edi
    call ebx
    pop edi
    pop esi

    mov ebx, ebp
    pop ebp
    mov ecx, dword ptr [ebp + 10h]
    cmp ecx, 100h
    jne publish_second_context
    mov ecx, 2

  publish_second_context:
    push ebp
    mov ebp, ebx
    push eax
    push ebx
    push eax
    push ecx
    call publish_call_setting_frame_context
    add esp, 0Ch
    pop eax
    pop ebp
    pop ecx
    pop ebx
    leave
    ret 0Ch
  }
}
#else
std::uint32_t __stdcall call_setting_frame_recovered(
    void* callback, void* frame_object, std::int32_t call_type) noexcept {
  const auto frame_pointer = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(frame_object) + 0x0CU);
  const auto entry = reinterpret_cast<CallSettingFrameCallback>(callback);
  capture_exception_context_from_selected_register(
      static_cast<std::uint32_t>(call_type),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(entry)),
      frame_pointer);
  const auto result = entry();
  capture_exception_context_from_selected_register(
      call_type == 0x100 ? 2U : static_cast<std::uint32_t>(call_type), result,
      frame_pointer);
  return result;
}
#endif

}  // namespace caocao::native
