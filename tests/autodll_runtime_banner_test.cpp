#include <caocao/native/autodll_runtime_banner.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::uint32_t> messages;
std::uint32_t callback_count = 0;

void __cdecl record_message(std::uint32_t identifier) noexcept {
  messages.push_back(identifier);
}

void __cdecl record_callback() noexcept {
  ++callback_count;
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
    std::istringstream row(line);
    std::string name;
    std::string shutdown;
    std::string diagnostic;
    std::string callback;
    row >> name >> shutdown >> diagnostic >> callback;
    if (!row) return 5;

    caocao::native::reset_autodll_runtime_banner_dependencies();
    auto& hooks = caocao::native::autodll_runtime_banner_dependencies();
    hooks.state->shutdown_mode = parse_hex(shutdown);
    hooks.state->diagnostic_mode = parse_hex(diagnostic);
    hooks.state->diagnostic_callback =
        callback == "1"
            ? reinterpret_cast<std::uintptr_t>(&record_callback)
            : 0U;
    hooks.write_message = &record_message;
    messages.clear();
    callback_count = 0;
    caocao::native::display_autodll_runtime_banner();

    if (!messages.empty() &&
        (messages.size() != 2U || messages[0] != 0xFCU ||
         messages[1] != 0xFFU)) {
      std::cerr << "AutoDLL banner message mismatch for " << name << '\n';
      return 6;
    }
    if (callback_count != (messages.empty() ? 0U : (callback == "1" ? 1U : 0U))) {
      std::cerr << "AutoDLL banner callback mismatch for " << name << '\n';
      return 7;
    }
  }
  return 0;
}
