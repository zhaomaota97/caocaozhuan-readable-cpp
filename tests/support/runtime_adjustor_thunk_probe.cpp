#include <caocao/native/runtime_primitives.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __cdecl return_ecx() noexcept {
  __asm {
    mov eax, ecx
    ret
  }
}
#endif

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string header;
  std::getline(stream, header);
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) return 4;
    const auto name = line.substr(0, separator);
    const auto adjustment = parse_hex(line.substr(separator + 1));
#if defined(_M_IX86)
    const auto result = caocao::native::native_adjustor_480bd0(
        adjustment, reinterpret_cast<void*>(&return_ecx));
#else
    const auto result = 0U;
#endif
    std::cout << "name=" << name << " result=" << hex32(result) << '\n';
  }
  return 0;
}
