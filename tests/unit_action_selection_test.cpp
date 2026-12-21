#include "support/unit_action_selection_fixture.hpp"

#include <iostream>
#include <initializer_list>
#include <string>
#include <string_view>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

bool contains_all(
    const std::string& text,
    std::initializer_list<std::string_view> parts) {
  for (const auto part : parts) {
    if (!contains(text, std::string(part))) return false;
  }
  return true;
}

}  // namespace

int main() {
  using namespace unit_action_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_action_selection.tsv");
  if (vectors.size() != 12U) return 10;

  auto result = run(vectors[0]);
  if (result.result != 0xA7U ||
      !contains(result.trace, "status:05:00;") ||
      contains(result.trace, "fill:") || result.selected_unit != 0xEEU) {
    return 11;
  }

  result = run(vectors[1]);
  if (result.result != 0xFFU || result.action != 0U ||
      result.interaction != 0U ||
      !contains(result.trace, "special:05:42;select:01:00:ff:ff;") ||
      !contains(result.trace, "outline:00000403:ff:00;prepare;refresh;") ||
      !contains(result.trace, "sound:01:01") ||
      !contains(result.trace, "wait;cursor:00000000;")) {
    std::cerr << result.trace << std::endl;
    std::cerr << static_cast<unsigned>(result.result) << ' '
              << static_cast<unsigned>(result.action) << ' '
              << result.interaction << ' '
              << contains(result.trace, "special:05:42;select:01:00:ff:ff;")
              << ' ' << contains(result.trace,
                  "outline:00000403:ff:00;prepare;refresh;")
              << ' ' << contains(result.trace,
                  "sound:01:01") << ' ' << contains(result.trace,
                  "wait;cursor:00000000;") << std::endl;
    return 12;
  }

  result = run(vectors[2]);
  if (result.result != 0xFFU || !contains_all(result.trace, {
      "title:00000002:0048e314;",
      "outline:00000403:ff:00;prepare;refresh;",
      "sound:01:01;wait;"})) return 13;

  result = run(vectors[3]);
  if (result.result != 0xFFU || !contains_all(result.trace, {
      "expand:03:04:01:01:00;",
      "title:00000002:0048e2fc;"})) return 14;

  result = run(vectors[4]);
  if (result.result != 3U || result.action != 0U ||
      result.interaction != 0U ||
      !contains(result.trace, "class:0000008c:17;") ||
      !contains(result.trace, "lookup:000012e0;occupant:02:03:03;") ||
      !contains(result.trace, "group:05:01;group:03:00;")) return 15;

  result = run(vectors[5]);
  if (result.result != 3U || !contains_all(result.trace, {
      "expand:08:09:03:01:00;",
      "group:05:01;group:03:01;"})) return 16;

  result = run(vectors[6]);
  if (result.result != 3U || !contains_all(result.trace, {
      "lookup:000012d5;sound:02:01;",
      "title:00000002:0048e350;",
      "pump;lookup:000012eb;"})) {
    std::cerr << result.trace << std::endl;
    return 17;
  }

  result = run(vectors[7]);
  if (result.result != 3U || !contains_all(result.trace, {
      "occupant:01:01:ff;",
      "lookup:000012d6;occupant:02:02:03;"})) {
    return 18;
  }

  result = run(vectors[8]);
  if (result.result != 4U || !contains_all(result.trace, {
      "group:05:01;group:03:01;sound:02:01;",
      "title:00000002:0048e33c;"}) ||
      !contains(result.trace, "group:04:00;")) return 19;

  result = run(vectors[9]);
  if (result.result != 4U || !contains_all(result.trace, {
      "group:05:01;group:03:00;sound:02:01;",
      "title:00000002:0048e32c;"}) ||
      !contains(result.trace, "group:04:01;")) return 20;

  result = run(vectors[10]);
  if (result.result != 0xFFU ||
      !contains(result.trace, "class:000000d2:19;") ||
      !contains(result.trace, "outline:00000b0a:ff:00;") ||
      !contains(result.trace, "select:02:03:ff:ff;")) return 21;

  result = run(vectors[11]);
  if (result.result != 7U || !contains_all(result.trace, {
      "select:00:00:05:06;",
      "occupant:05:06:07;",
      "group:07:00;"})) return 22;
  return 0;
}
