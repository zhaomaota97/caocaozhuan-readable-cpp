#include "support/mark_resource_load_fixture.hpp"

#include <cstdlib>
#include <string>

namespace support = mark_resource_load_test_support;

namespace {

void expect(bool condition, int code) {
  if (!condition) std::exit(code);
}

}  // namespace

int main() {
  const support::Case normal_case = {1U, 0x004C1000U, 0x1C7E0U,
                                     {1U, 1U, 1U}};
  const auto normal = support::run(normal_case);
  expect(normal == 1U, 10);
  expect(
      support::output ==
          "initialize;initialize;open:MARK.E5:mode=00000000:was=00000000;"
          "probe;read:handle=11223344:offset=00000000:"
          "destination=004c1000:bytes=0001c7e0;"
          "close:handle=11223344:result=00000001;"
          "close:handle=00000000:result=00000001;"
          "close:handle=00000000:result=00000001;",
      11);

  const support::Case open_failed_case = {0U, 0x004C2000U, 0U,
                                          {1U, 1U, 1U}};
  expect(support::run(open_failed_case) == 1U, 12);
  expect(
      support::output.find(
          "read:handle=00000000:offset=00000000:"
          "destination=004c2000:bytes=0001c7e0;") !=
          std::string::npos,
      13);

  const support::Case close_retry_case = {1U, 0x004C3000U, 0x1C7E0U,
                                          {0U, 1U, 1U}};
  expect(support::run(close_retry_case) == 1U, 14);
  expect(
      support::output.find(
          "close:handle=11223344:result=00000000;"
          "close:handle=11223344:result=00000001;") !=
          std::string::npos,
      15);

  const support::Case close_failed_case = {1U, 0U, 0U, {0U, 0U, 0U}};
  expect(support::run(close_failed_case) == 0U, 16);
  expect(
      support::output.find(
          "close:handle=11223344:result=00000000;"
          "close:handle=11223344:result=00000000;"
          "close:handle=00000000:result=00000000;") !=
          std::string::npos,
      17);
  return 0;
}
