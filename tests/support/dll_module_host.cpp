#include <windows.h>

#include <cstdint>
#include <cstdlib>

#if defined(_M_IX86)
extern "C" __declspec(dllexport) __declspec(naked)
std::uint32_t __cdecl invoke_native_onexit(std::uintptr_t target,
                                            std::uint32_t handler) {
  __asm {
    push edi
    mov edi, dword ptr [esp + 12]
    mov eax, dword ptr [esp + 8]
    call eax
    pop edi
    ret
  }
}
#endif

int main(int argc, char** argv) {
  if (argc != 2 && argc != 4) return 2;
  const HMODULE module = ::LoadLibraryA(argv[1]);
  if (module == nullptr) return 1;
  if (argc == 4) {
    using SecurityErrorHandler = void(__cdecl*)(std::uint32_t,
                                                 std::uint32_t);
    const auto handler = reinterpret_cast<SecurityErrorHandler>(
        reinterpret_cast<std::uintptr_t>(module) + 0x5733U);
    handler(static_cast<std::uint32_t>(std::strtoul(argv[2], nullptr, 0)),
            static_cast<std::uint32_t>(std::strtoul(argv[3], nullptr, 0)));
    ::Sleep(1000);
    return 0;
  }
  const HANDLE ready = ::CreateEventA(nullptr, TRUE, TRUE, argv[1]);
  if (ready != nullptr) (void)::SetEvent(ready);
  for (;;) ::Sleep(1000);
}
