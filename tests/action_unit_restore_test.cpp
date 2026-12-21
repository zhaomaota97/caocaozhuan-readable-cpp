#include "support/action_unit_restore_fixture.hpp"

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0U;
  for (std::size_t offset = 0U;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

}  // namespace

int main() {
  const auto vectors = action_unit_restore_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_restore.tsv");
  if (vectors.size() != 7U) return 10;

  const auto full = action_unit_restore_test_support::run(vectors[0]);
  if (!contains(full, "state:unit:00:result=02;") ||
      !contains(full, "origin:map:x=12:y=34;") ||
      !contains(full, "clear-bits:unit:00:mask=06:before=06:after=00;") ||
      !contains(full, "display:text=text:prefix=41484f565d646b72:index=12345678:mode=00000000;") ||
      !contains(full, "set-bits:unit:00:mask=06:before=00:after=06;") ||
      !contains(full, "refresh:unit:00;")) {
    std::cerr << full << '\n';
    return 11;
  }

  const auto last = action_unit_restore_test_support::run(vectors[1]);
  if (!contains(last, "state:unit:72:result=02;") ||
      !contains(last, "mask:unit:72:mask=02:result=00000000;") ||
      !contains(last, "wait;display:text=text:") ||
      contains(last, "clear-bits:")) return 12;

  const auto state_one = action_unit_restore_test_support::run(vectors[2]);
  if (!contains(state_one, "state:unit:33:result=01;") ||
      contains(state_one, "origin:")) return 13;

  const auto missing = action_unit_restore_test_support::run(vectors[3]);
  if (count(missing, "action-index:unit=") != 0x73U ||
      contains(missing, "state:")) return 14;

  const auto only_two = action_unit_restore_test_support::run(vectors[4]);
  if (!contains(only_two, "mask:unit:10:mask=02:result=00000001;") ||
      !contains(only_two, "mask:unit:10:mask=04:result=00000000;") ||
      !contains(only_two, "wait;display:text=text:") ||
      contains(only_two, "clear-bits:")) return 15;

  const auto only_four = action_unit_restore_test_support::run(vectors[5]);
  if (!contains(only_four, "mask:unit:11:mask=02:result=00000000;") ||
      contains(only_four, "clear-bits:")) return 16;

  const auto middle = action_unit_restore_test_support::run(vectors[6]);
  if (!contains(middle, "state:unit:39:result=02;") ||
      !contains(middle, "mask=06")) return 17;
  return 0;
}
