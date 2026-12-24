#include <windows.h>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

std::array<std::uint8_t, 0x1000> section_buffer{};
std::string events;
std::uint32_t last_error = 0;

std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

void __stdcall record_set_last_error(std::uint32_t error) {
  last_error = error;
  events += "last-error:" + hex32(error) + ';';
}

std::uint32_t __stdcall raise_no_memory_after_event(
    void* section, std::uint32_t spin_count) {
  const auto offset = static_cast<std::uint32_t>(
      static_cast<std::uint8_t*>(section) - section_buffer.data());
  events += "spin:" + hex32(offset) + ':' + hex32(spin_count) + ';';
  ::RaiseException(0xC0000017U, 0U, 0U, nullptr);
  return 1U;
}

void patch_pointer(void* address, const void* replacement) {
  DWORD previous = 0;
  const auto page = reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(address) & ~0xFFFU);
  if (!::VirtualProtect(page, 0x1000U, PAGE_EXECUTE_READWRITE, &previous)) {
    std::abort();
  }
  *static_cast<const void**>(address) = replacement;
  DWORD ignored = 0;
  (void)::VirtualProtect(page, 0x1000U, previous, &ignored);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const HMODULE module = ::LoadLibraryA(argv[1]);
  if (module == nullptr) return 1;

  const auto base = reinterpret_cast<std::uintptr_t>(module);
  *reinterpret_cast<std::uintptr_t*>(base + 0xA408U) =
      reinterpret_cast<std::uintptr_t>(&raise_no_memory_after_event);
  patch_pointer(reinterpret_cast<void*>(base + 0x7044U),
                reinterpret_cast<const void*>(&record_set_last_error));

  using InitializeEntry = std::uint32_t(__stdcall*)(void*, std::uint32_t);
  const auto initialize = reinterpret_cast<InitializeEntry>(base + 0x3D20U);
  const auto result = initialize(section_buffer.data() + 0x400U, 0xFA0U);
  std::cout << "initialize_spin_no_memory returns=" << hex32(result)
            << " events=" << events
            << " state=locks=none handle=ffffffff errno="
            << hex32(last_error) << '\n';
  return result == 0U && last_error == 8U ? 0 : 3;
}
