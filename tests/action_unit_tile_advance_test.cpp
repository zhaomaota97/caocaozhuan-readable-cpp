#include <action_unit_tile_advance_fixture.hpp>

#include <cstdlib>
#include <iostream>
#include <string>

int main() {
  using namespace action_unit_tile_advance_test_support;
  Vector right{};
  right.name = "right";
  right.direction = 1U;
  right.camera_x = 0U;
  right.camera_y = 0U;
  right.viewport_width = 0x3C0U;
  right.viewport_height = 0x3C0U;
  right.map_width = 0x1EU;
  right.map_height = 0x1EU;
  right.unit_x = 5U;
  right.unit_y = 5U;
  right.unit_class = 1U;
  right.neighbor_x = 6U;
  right.neighbor_y = 5U;
  right.source_occupant = 3U;
  right.destination_occupant = 0xFFU;
  right.class_code = 1U;
  right.action_class = 4U;

  const auto result = run(right);
  if (result.find("T5,5") == std::string::npos ||
      result.find("C288,296,48,48,00000000") == std::string::npos ||
      result.find("P288,296,48,48,00000001") == std::string::npos ||
      result.find("O00000004,00000506") == std::string::npos) {
    std::cout << result << '\n';
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
