#include <caocao/native/game_time.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

std::uint32_t current_tick = 0;

std::uint32_t __stdcall get_current_tick() noexcept {
  return current_tick;
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string name;
  std::string tick;
  std::string expected;
  if (!(stream >> name >> tick >> expected)) return 4;
  const auto previous = caocao::native::get_tick_count_entry_function();
  caocao::native::set_get_tick_count_entry(get_current_tick);
  while (stream >> name >> tick >> expected) {
    current_tick = static_cast<std::uint32_t>(std::stoul(tick, nullptr, 16));
    const auto result = caocao::native::tick_count_divided_by_50_47eb97();
    std::cout << "name=" << name << " result=";
    print_hex(result);
    std::cout << " expected=";
    print_hex(static_cast<std::uint32_t>(std::stoul(expected, nullptr, 16)));
    std::cout << '\n';
  }
  caocao::native::set_get_tick_count_entry(previous);
  return 0;
}
