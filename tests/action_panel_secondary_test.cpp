#include "support/action_panel_secondary_fixture.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
  using namespace action_panel_secondary_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_secondary.tsv");
  if (vectors.size() != 12U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }
  const std::vector<std::string> expected = {
      "name=empty byte1=5a events=",
      "name=zero-two-units byte1=04 events=draw:03:05:00000000:00000000:00000000:00000000:00000002:01;field-attack:00000009;cap-attack:00000009;field-move:0000000b;cap-move:0000000b;class:00000006;secondary:00000001:00000002;clear:03:00000020;draw:04:05:00000000:00000000:00000000:00000000:00000003:01;field-attack:00000009;cap-attack:00000009;field-move:0000000b;cap-move:0000000b;class:00000006;secondary:00000001:00000003;clear:04:00000020;",
      "name=all-markers-hit byte1=07 events=mark:23:01;bits:07:00000008;state:32;random:0000003c:01;bits:07:00000008;mark:24:01;bits:07:00000010;state:32;mark:25:01;bits:07:00000002;state:32;mark:26:01;bits:07:00000004;draw:07:07:00000078:00000050:00000000:00000000:00000141:00;field-attack:0000005a;cap-attack:ffffffe2;field-move:00000064;cap-move:00000014;class:00000004;secondary:00000001:00000141;field-attack:0000005a;class:00000004;mark:3e:01;zero:01;binding:00000057:00;clear:07:00000020;",
      "name=random-miss byte1=09 events=mark:23:01;bits:09:00000008;state:32;random:0000003c:00;mark:24:01;bits:09:00000010;state:32;mark:25:01;bits:09:00000002;state:32;mark:26:01;bits:09:00000004;draw:09:02:0000000a:00000000:00000000:00000000:00000005:01;field-attack:0000000a;cap-attack:00000000;field-move:00000000;cap-move:00000000;class:00000005;secondary:00000001:00000005;field-attack:0000000a;class:00000005;mark:3e:00;clear:09:00000020;",
      "name=state-one-hit byte1=0a events=mark:23:00;state:31;mark:24:00;state:31;random:0000003c:01;bits:0a:00000010;mark:25:00;state:31;mark:26:00;draw:0a:06:00000001:00000002:00000000:00000000:00000009:01;field-attack:00000005;cap-attack:00000004;field-move:00000004;cap-move:00000002;class:00000007;secondary:00000001:00000009;field-attack:00000005;class:00000007;mark:3e:00;clear:0a:00000020;",
      "name=state-star-hit byte1=0c events=mark:23:00;state:2a;mark:24:00;state:2a;mark:25:00;state:2a;random:0000003c:01;bits:0c:00000002;mark:26:00;draw:0c:06:00000001:00000002:00000000:00000000:00000009:01;field-attack:00000005;cap-attack:00000004;field-move:00000004;cap-move:00000002;class:00000007;secondary:00000001:00000009;field-attack:00000005;class:00000007;mark:3e:00;clear:0c:00000020;",
      "name=sound-direct byte1=0b events=mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:0b:03:00000003:00000004:00000000:00000000:00000007:01;field-attack:00000008;cap-attack:00000005;field-move:00000009;cap-move:00000005;class:00000008;secondary:00000001:00000007;field-attack:00000008;class:00000008;mark:3e:01;zero:00;sound:57:0b:00000000:00000001;clear:0b:00000020;",
      "name=sound-config byte1=0d events=mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:0d:03:00000003:00000004:00000000:00000000:00000007:01;field-attack:00000008;cap-attack:00000005;field-move:00000009;cap-move:00000005;class:00000008;secondary:00000001:00000007;field-attack:00000008;class:00000008;mark:3e:01;zero:01;binding:00000057:01;sound:57:0d:00000000:00000000;clear:0d:00000020;",
      "name=sound-config-miss byte1=0e events=mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:0e:03:00000003:00000004:00000000:00000000:00000007:01;field-attack:00000008;cap-attack:00000005;field-move:00000009;cap-move:00000005;class:00000008;secondary:00000001:00000007;field-attack:00000008;class:00000008;mark:3e:01;zero:01;binding:00000057:00;clear:0e:00000020;",
      "name=attack-limit-zero byte1=0f events=mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:0f:03:00000005:00000001:00000000:00000000:00000001:01;field-attack:00000000;cap-attack:fffffffb;field-move:00000003;cap-move:00000002;class:00000008;secondary:00000001:00000001;field-attack:00000000;clear:0f:00000020;",
      "name=attack-negative byte1=10 events=mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:10:03:ffffffff:00000001:00000000:00000000:00000001:01;field-attack:00000002;cap-attack:00000003;field-move:00000002;cap-move:00000001;class:00000008;secondary:00000001:00000001;clear:10:00000020;",
      "name=two-candidates byte1=02 events=mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:01:04:00000002:00000003:00000000:00000000:00000004:01;field-attack:0000000a;cap-attack:00000008;field-move:0000000b;cap-move:00000008;class:00000009;secondary:00000001:00000004;field-attack:0000000a;class:00000009;mark:3e:00;clear:01:00000020;mark:23:00;state:00;mark:24:00;state:00;mark:25:00;state:00;mark:26:00;draw:02:04:00000006:00000007:00000000:00000000:00000008:01;field-attack:0000000a;cap-attack:00000004;field-move:0000000b;cap-move:00000004;class:00000009;secondary:00000001:00000008;field-attack:0000000a;class:00000009;mark:3e:00;clear:02:00000020;",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run_vector(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << actual << "\nexpected:\n" << expected[index] << '\n';
      return 1;
    }
  }
  return 0;
}
