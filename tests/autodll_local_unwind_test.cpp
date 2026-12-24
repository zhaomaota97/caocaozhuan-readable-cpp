#include <caocao/native/autodll_local_unwind.hpp>
#include <caocao/native/autodll_exception_context.hpp>

#include <intrin.h>

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct State {
  std::uint32_t cleanup_mask = 0;
  std::uint32_t capture_count = 0;
  std::uint32_t cleanup_count = 0;
  std::int32_t pending_cleanup = -1;
  bool bad = false;
  LocalUnwindRegistration* registration = nullptr;
};

State state;

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

template <std::uint32_t Id>
void __cdecl cleanup() noexcept;

std::int32_t cleanup_id(std::uint32_t address) noexcept {
  const std::array<std::uint32_t, 6> entries{{
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&cleanup<0>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&cleanup<1>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&cleanup<2>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&cleanup<3>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&cleanup<4>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&cleanup<5>)),
  }};
  for (std::int32_t index = 0; index < 6; ++index) {
    if (entries[static_cast<std::size_t>(index)] == address) return index;
  }
  return -1;
}

void check_registration() noexcept {
#if defined(_M_IX86)
  auto* const node = reinterpret_cast<std::uint32_t*>(__readfsdword(0));
  const auto expected_scope = state.pending_cleanup == 5
      ? 0xFFFFFFFFU : state.pending_cleanup >= 0
      ? static_cast<std::uint32_t>(state.pending_cleanup + 1)
      : 0xFFFFFFFEU;
  if (node[1] != 0x10004360U || node[2] != expected_scope ||
      node[3] != static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(state.registration))) {
    state.bad = true;
  }
#else
  state.bad = true;
#endif
}

void __cdecl record_capture(
    std::uint32_t token, std::uint32_t cleanup_entry) noexcept {
  ++state.capture_count;
  state.pending_cleanup = cleanup_id(cleanup_entry);
  if (token != 0x101U || state.pending_cleanup < 0) state.bad = true;
  check_registration();
  std::uint32_t frame[3] = {0U, 0U, token};
  capture_autodll_exception_context(
      cleanup_entry, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(frame)), token);
  const auto capture = autodll_exception_context_snapshot();
  if (capture.accumulator != cleanup_entry || capture.selected_value != token ||
      capture.frame_pointer != static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(frame))) {
    state.bad = true;
  }
}

void record_cleanup(std::uint32_t id) noexcept {
  ++state.cleanup_count;
  state.cleanup_mask |= 1U << id;
  if (state.pending_cleanup != static_cast<std::int32_t>(id)) state.bad = true;
  check_registration();
  state.pending_cleanup = -1;
}

template <std::uint32_t Id>
void __cdecl cleanup() noexcept {
  record_cleanup(Id);
}

std::string run(std::uint32_t current, std::uint32_t stop, bool& okay) {
  std::array<LocalUnwindHandlerEntry, 6> handlers{{
      {1, 0U, &cleanup<0>},
      {2, 1U, &cleanup<1>},
      {3, 0U, &cleanup<2>},
      {4, 0U, &cleanup<3>},
      {5, 0U, &cleanup<4>},
      {-1, 0U, &cleanup<5>},
  }};
  LocalUnwindRegistration registration{
      0U, 1U, handlers.data(), static_cast<std::int32_t>(current)};
#if defined(_M_IX86)
  const auto previous = static_cast<std::uint32_t>(__readfsdword(0));
#endif
  state = {};
  state.registration = &registration;
  reset_autodll_local_unwind_capture_dependencies();
  autodll_local_unwind_capture_dependencies() = &record_capture;
  local_unwind2_autodll(&registration, static_cast<std::int32_t>(stop));
#if defined(_M_IX86)
  if (static_cast<std::uint32_t>(__readfsdword(0)) != previous) {
    state.bad = true;
  }
#endif
  if (state.pending_cleanup != -1) state.bad = true;
  okay = !state.bad;
  std::ostringstream output;
  output << std::uppercase << std::hex << std::setfill('0');
  output << "name=" << std::setw(0) << current << "_" << stop;
  output.str("");
  output.clear();
  const auto finish = [&](std::uint32_t value, int width = 8) {
    output << std::setw(width) << value;
  };
  finish(state.cleanup_mask);
  output << ' ' << state.capture_count << ' ' << state.cleanup_count << ' ';
  finish(static_cast<std::uint32_t>(registration.current_index));
  output << " 1 " << (state.bad ? 1 : 0);
  reset_autodll_local_unwind_capture_dependencies();
  return output.str();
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
    std::string current;
    std::string stop;
    row >> name >> current >> stop;
    if (!row) return 5;
    bool okay = false;
    const auto output = run(parse_hex(current), parse_hex(stop), okay);
    std::cout << name << ' ' << output << '\n';
    if (!okay) {
      std::cerr << "AutoDLL local-unwind mismatch for " << name << '\n';
      return 6;
    }
  }
  return 0;
}
