#include "support/campaign_transition_action_restore_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace support = campaign_transition_action_restore_test_support;

support::Vector vector_named(const char* name) {
  for (const auto& vector : support::load_vectors(
           CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_action_restore.tsv")) {
    if (vector.name == name) return vector;
  }
  std::cerr << "missing vector: " << name << '\n';
  std::exit(1);
}

void require(bool condition, const char* message) {
  if (condition) return;
  std::cerr << "FAIL: " << message << '\n';
  std::exit(1);
}

int main() {
  const auto missing = support::run(vector_named("missing_unit"));
  require(missing.find(" result=-1") != std::string::npos,
          "missing unit must fail");
  require(missing.find("place=") == std::string::npos,
          "missing unit must not be placed");

  const auto type_three = support::run(vector_named("configuration_three"));
  require(type_three.find(" result=-1") != std::string::npos,
          "configuration three must return failure");
  require(type_three.find("place=04,03;apply=04,03,0,0;") != std::string::npos,
          "configuration three must place before apply");

  const auto out_of_bounds = support::run(vector_named("x_out_of_bounds"));
  require(out_of_bounds.find(" result=-1") != std::string::npos,
          "outside coordinate must fail");
  require(out_of_bounds.find("place=") == std::string::npos,
          "outside coordinate must not change placement");

  const auto empty = support::run(vector_named("empty_target_ffff"));
  require(empty.find(" result=1") != std::string::npos,
          "empty coordinate must succeed");
  require(empty.find("clear=06;set=80;store-status=00;") !=
              std::string::npos,
          "temporary branch and status must be installed");
  require(empty.find("complete;store-status=05;clear=80;set=f7;"
                     "forward=01,02;") != std::string::npos,
          "saved state must be restored before forwarding");
  require(empty.find("target=") == std::string::npos,
          "0xFFFF target must not be stored");

  const auto occupied = support::run(vector_named("occupied_nearest"));
  require(occupied.find("occupant=04,03;class=07;nearest=04,03,07;"
                        "copy=06,05;place=06,05;") != std::string::npos,
          "occupied target must use the nearest compatible cell");
  require(occupied.find("target=03;byte04=09;select=09,ff;refresh;") !=
              std::string::npos,
          "small target must refresh image and map last");

  const auto invalid_status = support::run(vector_named("status_out_of_range"));
  require(invalid_status.find("store-status=09;") != std::string::npos,
          "out-of-range restore must still reach the store helper");
  require(invalid_status.find("record=09000607ff0102a5f70000") !=
              std::string::npos,
          "out-of-range status must remain zero after the guarded store");

  std::cout << "campaign transition action restore: 6 cases passed\n";
  return 0;
}
