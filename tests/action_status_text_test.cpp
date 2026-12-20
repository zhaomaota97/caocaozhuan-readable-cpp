#include <caocao/native/action_status_text.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

std::uint32_t check_number = 0;
std::string captured;

void expect(bool condition) {
  ++check_number;
  if (condition) return;
  std::cerr << check_number << '\n';
  std::exit(1);
}

int __stdcall capture_text(void*, const char* text) noexcept {
  captured = text;
  return 1;
}

void reset_record(std::uint8_t unit_index = 0U) {
  caocao::native::seed_differential_unit_records_4b2c50(0U);
  captured.clear();
  if (unit_index != 0xffU) {
    auto* const record =
        caocao::native::differential_unit_record_4b2c50(unit_index);
    (void)record;
  }
}

void set_neutral_stats() {
  auto* const record =
      caocao::native::differential_unit_record_4b2c50(0U);
  record[0x18] = 3U;
  record[0x1a] = 3U;
  record[0x19] = 3U;
  record[0x1b] = 3U;
  record[0x1c] = 3U;
}

}  // namespace

int main() {
  using namespace caocao::native;
  auto& hooks = action_status_text_dependencies();
  hooks.set_window_text = &capture_text;
  constexpr char normal[] = "\xD5\xFD\xB3\xA3";
  constexpr char confused[] = "\xBB\xEC\xC2\xD2 ";
  constexpr char decrease[] = "\xB9\xA5\xBB\xF7\xC1\xA6\xBC\xF5\xC9\xD9 ";
  constexpr char complete[] = "\xD5\xFD\xB3\xA3 \xD0\xD0\xB6\xAF\xCD\xEA\xB1\xCF";

  reset_record(0xffU);
  set_action_status_text_478a0f(reinterpret_cast<void*>(0x610000U), 0xffU);
  expect(captured == normal);

  reset_record();
  set_neutral_stats();
  set_action_status_text_478a0f(reinterpret_cast<void*>(0x610000U), 0U);
  expect(captured == normal);

  reset_record();
  set_neutral_stats();
  differential_unit_record_4b2c50(0U)[0x1e] = 8U;
  set_action_status_text_478a0f(reinterpret_cast<void*>(0x610000U), 0U);
  expect(captured == confused);

  reset_record();
  set_neutral_stats();
  differential_unit_record_4b2c50(0U)[0x18] = 2U;
  set_action_status_text_478a0f(reinterpret_cast<void*>(0x610000U), 0U);
  expect(captured == decrease);

  reset_record();
  set_neutral_stats();
  {
    auto* const record = differential_unit_record_4b2c50(0U);
    record[0x0d] = 2U;
  }
  set_action_status_text_478a0f(reinterpret_cast<void*>(0x610000U), 0U);
  expect(captured == complete);

  reset_action_status_text_dependencies();
  std::cout << "O\n";
  return 0;
}
