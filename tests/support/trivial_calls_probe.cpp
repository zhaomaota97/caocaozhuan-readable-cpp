#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr int kVoid = 1;
constexpr int kU8 = 2;
constexpr int kU32 = 3;

struct Row {
  std::uint32_t address{};
  int kind{};
  std::uint32_t value{};
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t used = 0;
  const auto value = std::stoul(text, &used, 16);
  if (used != text.size()) throw 1;
  return static_cast<std::uint32_t>(value);
}

std::vector<std::uint32_t> load_addresses(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<std::uint32_t> addresses;
  while (std::getline(stream, line)) {
    const auto tab = line.find('\t');
    addresses.push_back(parse_hex(line.substr(tab + 1)));
  }
  return addresses;
}

Row invoke(std::uint32_t address, std::array<std::uint8_t, 64>& object) {
  void* self = object.data();
  using namespace caocao::native;
  switch (address) {
    case 0x0040E240: empty_thiscall_40e240(self, 0xA5A5A5A5U); return {address, kVoid, 0};
    case 0x0041799A: empty_thiscall_41799a(self); return {address, kVoid, 0};
    case 0x0042B510: empty_thiscall_42b510(self); return {address, kVoid, 0};
    case 0x00451A44: empty_thiscall_451a44(self); return {address, kVoid, 0};
    case 0x0046D42F: empty_thiscall_46d42f(self); return {address, kVoid, 0};
    case 0x0047C29F: empty_thiscall_47c29f(self); return {address, kVoid, 0};
    case 0x0047C5A9: empty_thiscall_47c5a9(self); return {address, kVoid, 0};
    case 0x0047F96B: empty_cdecl_47f96b(); return {address, kVoid, 0};
    case 0x0040E3D0: return {address, kU32, constant_40e3d0(self)};
    case 0x00410598: return {address, kU32, constant_410598(self)};
    case 0x004108E9: return {address, kU32, constant_4108e9(self, 0xA5A5A5A5U)};
    case 0x004108FB: return {address, kU32, constant_4108fb(self)};
    case 0x00413EF1: return {address, kU32, constant_413ef1()};
    case 0x004143A4: return {address, kU32, constant_4143a4()};
    case 0x0041947E: return {address, kU32, constant_41947e()};
    case 0x0041C3B0: return {address, kU8, constant_41c3b0()};
    case 0x004758A0: return {address, kU32, ignored_return_4758a0(self, 1, 2, 3)};
    case 0x004805C9: return {address, kU32, constant_4805c9()};
    case 0x00480612: return {address, kU32, constant_480612()};
    case 0x0048061D: return {address, kU32, constant_48061d()};
    case 0x0047F96C: return {address, kU32, ignored_return_47f96c(1, 2)};
    default: throw 1;
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto addresses = load_addresses(argv[1]);
  for (std::uint32_t address : addresses) {
    std::array<std::uint8_t, 64> object{};
    const Row row = invoke(address, object);
    std::cout << std::hex << std::setfill('0') << std::setw(8) << row.address;
    std::cout << '\t' << std::dec << row.kind << '\t' << std::hex
              << std::setw(8) << row.value << '\t';
    for (const std::uint8_t byte : object) {
      std::cout << std::setw(2) << static_cast<unsigned>(byte);
    }
    std::cout << '\n';
  }
  return 0;
}
