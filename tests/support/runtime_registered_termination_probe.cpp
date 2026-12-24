#include <caocao/native/runtime_registered_termination.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

bool called = false;
std::uint32_t continuation_result = 0;

std::uint32_t __cdecl callback_entry() noexcept {
  called = true;
  return 0xDEADBEEFU;
}

std::uint32_t __cdecl continuation_entry() noexcept {
  return continuation_result;
}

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
  if (!std::getline(stream, header)) return 4;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1);
    const auto third = line.find('\t', second + 1);
    if (first == std::string::npos || second == std::string::npos ||
        third == std::string::npos) {
      return 5;
    }
    const auto name = line.substr(0, first);
    const auto present = parse_hex(line.substr(first + 1, second - first - 1));
    continuation_result = parse_hex(line.substr(third + 1));
    caocao::native::RuntimeRegisteredCallback callback =
        present != 0U ? &callback_entry : nullptr;
    caocao::native::runtime_registered_termination_dependencies() =
        {&callback, &continuation_entry};
    called = false;
    const auto result =
        caocao::native::run_registered_runtime_termination();
    caocao::native::reset_runtime_registered_termination_dependencies();
    std::cout << "name=" << name << " called=" << called
              << " result=" << hex32(result) << '\n';
  }
  return 0;
}
