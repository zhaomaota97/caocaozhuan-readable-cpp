#include <caocao/native/autodll_exception_context.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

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
    std::string accumulator;
    std::string frame_value;
    std::string preservation;
    row >> name >> accumulator >> frame_value >> preservation;
    if (!row) return 5;

    std::array<std::uint32_t, 4> frame{};
    frame.fill(parse_hex(preservation));
    frame[2] = parse_hex(frame_value);
    const auto frame_pointer = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(frame.data()));
    caocao::native::capture_autodll_exception_context(
        parse_hex(accumulator), frame_pointer, frame[2]);
    const auto capture =
        caocao::native::autodll_exception_context_snapshot();
    if (capture.accumulator != parse_hex(accumulator) ||
        capture.selected_value != frame[2] ||
        capture.frame_pointer != frame_pointer) {
      std::cerr << "AutoDLL exception-context mismatch for " << name << '\n';
      return 6;
    }
  }
  return 0;
}
