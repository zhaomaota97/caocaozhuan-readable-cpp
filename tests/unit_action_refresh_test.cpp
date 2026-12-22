#include "support/unit_action_refresh_fixture.hpp"

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = unit_action_refresh_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_action_refresh.tsv");
  if (vectors.size() != 6U) return 10;

  const auto empty = unit_action_refresh_test_support::run(vectors[0]);
  if (contains(empty, "clear-action:")) return 11;
  if (!contains(empty, "mode:unit:72:result=00;")) return 12;
  if (!contains(empty, "refresh-map-region:map-region;"
                        "rebuild-map-render:map-render;return=00000001")) return 13;
  if (!contains(empty, "72:f6:ff:cccccccc;73:f6:ff:cccccccc;")) return 14;

  const auto one = unit_action_refresh_test_support::run(vectors[1]);
  if (!contains(one, "clear-action:unit:00:mask=06;"
                     "clear-status:unit:00:mask=1e;")) return 15;
  if (!contains(one, "action-index:unit:00:result=00000020;"
                     "action-score:unit=00:result=00000100;"
                     "apply-cap:unit:00:limit=00000100;")) return 16;
  if (!contains(one, "00:f0:e1:00000100;")) return 17;

  const auto multiple = unit_action_refresh_test_support::run(vectors[2]);
  if (!contains(multiple, "clear-action:unit:00:mask=06;") ||
      !contains(multiple, "clear-action:unit:02:mask=06;")) return 18;
  if (!contains(multiple, "02:f0:e1:00000106;")) return 19;

  const auto upper = unit_action_refresh_test_support::run(vectors[3]);
  if (!contains(upper, "clear-action:unit:01:mask=06;") ||
      !contains(upper, "clear-action:unit:72:mask=06;")) return 20;
  if (!contains(upper, "72:f0:e1:00000256;")) return 21;

  const auto boundary = unit_action_refresh_test_support::run(vectors[4]);
  if (contains(boundary, "unit:73")) return 22;
  if (!contains(boundary, "73:f6:ff:cccccccc;")) return 23;

  const auto order = unit_action_refresh_test_support::run(vectors[5]);
  const auto region = order.find("refresh-map-region:map-region;");
  const auto render = order.find("rebuild-map-render:map-render;");
  if (region == std::string::npos || render == std::string::npos ||
      region > render) return 24;
  return 0;
}
