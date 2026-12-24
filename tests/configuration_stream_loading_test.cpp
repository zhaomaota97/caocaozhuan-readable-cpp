#include "support/configuration_stream_loading_fixture.hpp"

#include <cassert>
#include <string>

int main() {
  using namespace configuration_stream_loading_test_support;

  Vector single;
  single.name = "single-normal";
  single.seed = 1;
  single.average_level = 0x2C;
  single.record_available = 1;
  single.record_ready = 1;
  single.band = 0;
  single.text_value = 7;
  const auto single_row = run(single);
  assert(single_row.find(" result=00000001 ") != std::string::npos);
  assert(single_row.find("r=23:17") != std::string::npos);
  assert(single_row.find("c=") == std::string::npos);
  assert(single_row.find("i=") != std::string::npos);

  Vector group;
  group.name = "group-normal";
  group.group = true;
  group.seed = 1;
  group.action_level_first = 4;
  group.action_level_second = 9;
  group.record_available = 1;
  group.record_ready = 0;
  const auto group_row = run(group);
  assert(group_row.find(" result=00000001 ") != std::string::npos);
  assert(group_row.find("p=1103:") != std::string::npos);
  assert(group_row.find("c=") != std::string::npos);

  Vector sentinel;
  sentinel.name = "group-sentinel";
  sentinel.group = true;
  sentinel.abort_position = 7;
  const auto sentinel_row = run(sentinel);
  assert(sentinel_row.find(" result=00000005 ") != std::string::npos);
  return 0;
}
