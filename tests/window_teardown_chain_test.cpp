#include "support/window_teardown_chain_fixture.hpp"

#include <string>

int main() {
  using namespace window_teardown_chain_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_teardown_chain.tsv");
  if (vectors.size() != 7U) return 10;
  const auto d207 = run(vectors[0]);
  if (d207.find("unlink_tracker=15000000:11000000;") == std::string::npos) {
    return 11;
  }
  const auto e9db = run(vectors[2]);
  if (e9db.find("destroy_child=") == std::string::npos ||
      e9db.find("unlink_tracker=25000000:21000000;") == std::string::npos) {
    return 12;
  }
  const auto detach = run(vectors[4]);
  if (detach.find(
          "show=32000000:00000000:38000000;"
          "show=33000000:00000000:39000000;"
          "parent=32000000:34000000:3a000000;"
          "parent=33000000:34000000:3b000000;"
          "teardown=self;") == std::string::npos) {
    return 13;
  }
  return 0;
}
