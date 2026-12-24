#include "support/configuration_record_loading_fixture.hpp"

#include <string>

int main() {
  using namespace configuration_record_loading_test_support;
  const Vector class_records{"class", false, 0x40U, 2U, 0x5AU, 3U,
                             0xFFFFFFFFU};
  const auto class_output = run(class_records);
  if (class_output.find("result=00000001") == std::string::npos ||
      class_output.find("lookups=00492f90:0000000f") ==
          std::string::npos) {
    return 1;
  }

  const Vector unit_records{"unit", true, 0xFFU, 0xFDU, 0xA5U, 1U,
                            0xFFFFFFFFU};
  const auto unit_output = run(unit_records);
  if (unit_output.find("result=00000001") == std::string::npos ||
      unit_output.find("lookups=00492f90:00000023") ==
          std::string::npos) {
    return 2;
  }

  const Vector class_abort{"abort", false, 1U, 0U, 0U, 0U, 10U};
  if (run(class_abort).find("result=00000005") == std::string::npos) {
    return 3;
  }

  const Vector unit_skip{"skip", true, 1U, 0U, 0U, 4U, 0xFFFFFFFFU};
  const auto skip_output = run(unit_skip);
  if (skip_output.find("result=00000001") == std::string::npos ||
      skip_output.find("lookups= ") == std::string::npos) {
    return 4;
  }
  return 0;
}
