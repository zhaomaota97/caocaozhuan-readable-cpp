#include <caocao/native/autodll_exception_context.hpp>
#include <caocao/native/autodll_exception_registration.hpp>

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

std::string bytes_as_hex(const void* function, std::size_t size) {
  constexpr char digits[] = "0123456789abcdef";
  const auto* bytes = static_cast<const std::uint8_t*>(function);
  std::string output(size * 2U, '0');
  for (std::size_t index = 0; index < size; ++index) {
    output[index * 2U] = digits[bytes[index] >> 4U];
    output[index * 2U + 1U] = digits[bytes[index] & 0x0FU];
  }
  return output;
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
    std::cout << "name=" << name << " selected="
              << hex32(capture.selected_value) << " accumulator="
              << hex32(capture.accumulator) << " frame_match="
              << (capture.frame_pointer == frame_pointer ? 1 : 0) << '\n';
  }
  std::cout << "seh_prolog=" << bytes_as_hex(
      reinterpret_cast<const void*>(&caocao::native::seh_prolog_autodll),
      59U) << '\n';
  std::cout << "seh_epilog=" << bytes_as_hex(
      reinterpret_cast<const void*>(&caocao::native::seh_epilog_autodll),
      17U) << '\n';
  return 0;
}
