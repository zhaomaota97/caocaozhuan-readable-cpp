#include <caocao/native/static_lifecycle_sequences.hpp>

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

std::ostringstream events;

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

void __cdecl record_step(std::uintptr_t address) noexcept {
  events << hex8(static_cast<std::uint32_t>(address)) << ':';
}

std::string expected_events(const StaticLifecycleSequence& sequence) {
  return hex8(static_cast<std::uint32_t>(sequence.initialize_address)) + ':' +
      hex8(static_cast<std::uint32_t>(sequence.register_address)) + ':';
}

void reset_events() {
  events.str({});
  events.clear();
}

bool run_checks() {
  static_lifecycle_step_entry() = &record_step;
  for (const auto& sequence : static_lifecycle_sequences()) {
    reset_events();
    sequence.invoke();
    const auto expected = expected_events(sequence);
    if (events.str() != expected) {
      std::cerr << sequence.native_address << ": expected " << expected
                << ", observed " << events.str() << '\n';
      reset_static_lifecycle_step_entry();
      return false;
    }
  }
  reset_static_lifecycle_step_entry();
  return true;
}

void print_rows() {
  static_lifecycle_step_entry() = &record_step;
  for (const auto& sequence : static_lifecycle_sequences()) {
    reset_events();
    sequence.invoke();
    std::cout << "name=" << sequence.native_address + 2
              << " events=" << events.str() << '\n';
  }
  reset_static_lifecycle_step_entry();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    print_rows();
    return 0;
  }
  return run_checks() ? 0 : 1;
}
