#include <caocao/native/runtime_exception_resume.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

struct ResumeSnapshot {
  std::uint32_t eax;
  std::uint32_t ebx;
  std::uint32_t ebp;
  std::uint32_t fs;
};

ResumeSnapshot snapshot{};
std::uint32_t previous_fs = 0;
std::array<std::uint32_t, 4> mini_stack{};

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

#if defined(_M_IX86)
#pragma warning(push)
#pragma warning(disable : 4733)
__declspec(naked) void __cdecl resume_target() noexcept {
  __asm {
    mov dword ptr [snapshot], eax
    mov dword ptr [snapshot + 4], ebx
    mov dword ptr [snapshot + 8], ebp
    mov eax, dword ptr fs:[0]
    mov dword ptr [snapshot + 12], eax
    mov esp, esi
    pop ebp
    pop ebx
    pop esi
    ret
  }
}

__declspec(naked) void __stdcall invoke_resume_for_test(
    void*, void*, void*, std::uint32_t, void*) noexcept {
  __asm {
    push esi
    push ebx
    push ebp
    mov esi, esp
    mov edx, dword ptr [esi + 0x14]
    mov eax, dword ptr fs:[0]
    mov dword ptr [previous_fs], eax
    mov dword ptr [edx], eax
    mov dword ptr fs:[0], edx
    mov ecx, dword ptr [esi + 0x20]
    mov edx, dword ptr [esi + 0x18]
    mov dword ptr [edx - 4], ecx
    mov eax, dword ptr [esi + 0x1c]
    mov dword ptr [edx + 0x0c], eax
    lea eax, resume_continuation
    mov dword ptr [ecx], eax
    mov dword ptr [ecx + 4], 0
    mov dword ptr [ecx + 8], 0
    push edx
    push dword ptr [esi + 0x10]
    call caocao::native::resume_native_exception_context
  resume_continuation:
    mov esp, esi
    pop ebp
    pop ebx
    pop esi
    ret 20
  }
}
#pragma warning(pop)
#endif

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string header;
  if (!std::getline(stream, header)) return 4;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) return 5;
    const auto name = line.substr(0, separator);
    const auto registration_value = parse_hex(line.substr(separator + 1));
#if defined(_M_IX86)
    alignas(4) std::array<std::uint32_t, 8> registration_storage{};
    auto* const registration = registration_storage.data() + 1;
    std::array<std::uint32_t, 2> current_registration{};
    mini_stack.fill(0U);
    snapshot = {};
    invoke_resume_for_test(
        reinterpret_cast<void*>(&resume_target), current_registration.data(),
        registration, registration_value, mini_stack.data());
    std::ostringstream result;
    result << "name=" << name
           << " target-hit="
           << (snapshot.eax ==
                       reinterpret_cast<std::uint32_t>(&resume_target))
           << " registration-hit="
           << (snapshot.ebx == reinterpret_cast<std::uint32_t>(registration))
           << " ebp-offset=" << std::hex << std::nouppercase
           << std::setfill('0') << std::setw(8)
           << (snapshot.ebp - reinterpret_cast<std::uint32_t>(registration))
           << " fs-restored=" << (snapshot.fs == previous_fs);
    std::cout << result.str() << '\n';
#else
    std::cout << "name=" << name << " unsupported\n";
#endif
  }
  return 0;
}
