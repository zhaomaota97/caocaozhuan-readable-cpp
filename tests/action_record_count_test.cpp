#include <caocao/native/action_record_count.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

bool enabled[0xAE]{};
std::uint8_t records[4]{};
std::string events;
std::uint32_t condition_calls = 0;
std::uint32_t configuration_calls = 0;
std::uint32_t triple_calls = 0;

void check(bool condition) {
  if (!condition) std::exit(1);
}

void clear_state() {
  for (auto& value : enabled) value = false;
  records[0] = 0;
  records[1] = 0;
  records[2] = 0;
  records[3] = 0;
  events.clear();
  condition_calls = 0;
  configuration_calls = 0;
  triple_calls = 0;
}

std::uint32_t __fastcall condition_band(const void* record) noexcept {
  ++condition_calls;
  events += record == reinterpret_cast<const void*>(0x004A1140U) ? 'b' : 'B';
  return 2;
}

std::int32_t __cdecl configuration_clear(std::uint32_t index) noexcept {
  ++configuration_calls;
  events += enabled[index] ? 'e' : 'x';
  return enabled[index] ? 1 : 0;
}

std::uint32_t __fastcall record_triple(
    const void* record, void*, std::uint32_t band) noexcept {
  ++triple_calls;
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  check(address >= 0x004A1B68U && address < 0x004A1B68U + 0xAEU * 0x48U);
  check((address - 0x004A1B68U) % 0x48U == 0);
  check(band < 4);
  events += 't';
  return records[band];
}

}  // namespace

int main() {
  auto& hooks = action_record_count_dependencies();
  hooks.condition_band = &condition_band;
  hooks.configuration_clear = &configuration_clear;
  hooks.record_triple = &record_triple;

  clear_state();
  check(count_action_records_467676(2) == 0);
  check(condition_calls == 1 && configuration_calls == 0xAE);
  check(triple_calls == 0);

  clear_state();
  for (auto& value : enabled) value = true;
  records[2] = 2;
  check(count_action_records_467676(2) == 0xAE);
  check(condition_calls == 1 && configuration_calls == 0xAE);
  check(triple_calls == 0xAE);

  clear_state();
  enabled[0] = true;
  enabled[17] = true;
  enabled[0xAD] = true;
  records[2] = 2;
  check(count_action_records_467676(2) == 3);
  check(triple_calls == 3);

  clear_state();
  for (auto& value : enabled) value = true;
  records[2] = 0x02;
  check(count_action_records_467676(0x102) == 0);
  check(triple_calls == 0xAE);

  clear_state();
  for (auto& value : enabled) value = true;
  records[2] = 0x02;
  check(count_action_records_467676(0xFFFFFFFFU) == 0);
  check(condition_calls == 1);

  clear_state();
  for (std::uint32_t index = 0; index < 128; ++index) enabled[index] = true;
  records[2] = 2;
  check(count_action_records_467676(2) == 0x80);

  reset_action_record_count_dependencies();
  std::cout << "O\n";
  return 0;
}
