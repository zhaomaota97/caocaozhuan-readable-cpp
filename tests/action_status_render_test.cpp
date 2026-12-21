#include "support/action_status_render_fixture.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

std::uint32_t checks = 0;

void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}

}  // namespace

int main() {
  using action_status_render_test_support::Vector;
  using action_status_render_test_support::run;
  expect(run(Vector{"ordinary", 0U, 0U, 0U}) ==
         "name=ordinary events=state=00000004/shadow=00000001/"
         "color=00000012/shadowIndex=0000002a/copy=object/"
         "draw=%s:RECORD/color=00000012/shadowIndex=00000000/"
         "shadow=00000000/");
  expect(run(Vector{"highlight", 0U, 2U, 1U}) ==
         "name=highlight events=mask=00000002:00000001/"
         "state=00000004/shadow=00000001/color=00000018/"
         "shadowIndex=0000002a/copy=object/draw=%s:RECORD/"
         "color=00000012/shadowIndex=00000000/shadow=00000000/");
  expect(run(Vector{"one", 1U, 0U, 0U}).find(
             "shadowIndex=000000ad") != std::string::npos);
  expect(run(Vector{"two", 2U, 0U, 0U}).find(
             "shadowIndex=000000ac") != std::string::npos);
  expect(run(Vector{"three", 3U, 0U, 0U}).find(
             "shadowIndex=000000ac") != std::string::npos);
  expect(run(Vector{"four", 4U, 2U, 1U}).find(
             "color=00000018") != std::string::npos);
  std::cout << "O\n";
  return 0;
}
