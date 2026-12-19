#include <caocao/native/fixed_exit_registrations.hpp>

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

std::int32_t result = 0;
std::ostringstream events;

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::int32_t __cdecl register_exit(std::uintptr_t callback) noexcept {
  events << "callback:" << hex32(static_cast<std::uint32_t>(callback)) << ':';
  return result;
}

void print_rows() {
  constexpr std::int32_t kResults[] = {0x12345678, 0};
  for (const auto& registration : fixed_exit_registrations()) {
    for (const auto observed : kResults) {
      result = observed;
      events.str({});
      events.clear();
      const auto returned = registration.invoke();
      std::cout << "name=" << registration.native_address + 2 << '-'
                << hex32(static_cast<std::uint32_t>(observed))
                << " result=" << hex32(static_cast<std::uint32_t>(returned))
                << " events=" << events.str() << '\n';
    }
  }
}

bool run_checks() {
  reset_fixed_exit_registration_entry();
  fixed_exit_registration_entry() = &register_exit;
  constexpr std::int32_t kResults[] = {0x12345678, 0};
  for (const auto& registration : fixed_exit_registrations()) {
    for (const auto observed : kResults) {
      result = observed;
      events.str({});
      events.clear();
      const auto returned = registration.invoke();
      const auto callback = hex32(static_cast<std::uint32_t>(registration.callback));
      if (returned != observed || events.str() != "callback:" + callback + ':') {
        std::cerr << registration.native_address << ": expected callback "
                  << callback << " result " << observed << ", observed "
                  << events.str() << returned << '\n';
        reset_fixed_exit_registration_entry();
        return false;
      }
    }
  }
  reset_fixed_exit_registration_entry();
  return true;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    reset_fixed_exit_registration_entry();
    fixed_exit_registration_entry() = &register_exit;
    print_rows();
    reset_fixed_exit_registration_entry();
    return 0;
  }
  return run_checks() ? 0 : 1;
}
