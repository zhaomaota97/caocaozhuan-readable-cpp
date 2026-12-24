#include <caocao/native/runtime_registered_termination.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

namespace {

std::uint32_t callback_result = 0;
std::uint32_t continuation_result = 0;
std::size_t callback_calls = 0;
std::size_t continuation_calls = 0;

std::uint32_t __cdecl callback_entry() noexcept {
  ++callback_calls;
  return callback_result;
}

std::uint32_t __cdecl continuation_entry() noexcept {
  ++continuation_calls;
  return continuation_result;
}

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    const auto present = parse_hex(line.substr(first + 1, second - first - 1));
    callback_result = parse_hex(line.substr(second + 1, third - second - 1));
    continuation_result = parse_hex(line.substr(third + 1));

    caocao::native::RuntimeRegisteredCallback callback =
        present != 0U ? &callback_entry : nullptr;
    caocao::native::runtime_registered_termination_dependencies() =
        {&callback, &continuation_entry};
    callback_calls = 0;
    continuation_calls = 0;
    const auto result =
        caocao::native::run_registered_runtime_termination();
    caocao::native::reset_runtime_registered_termination_dependencies();
    if (result != continuation_result || continuation_calls != 1U ||
        callback_calls != (present != 0U ? 1U : 0U)) {
      std::cerr << "registered termination mismatch\n";
      return 6;
    }
  }
  return 0;
}
