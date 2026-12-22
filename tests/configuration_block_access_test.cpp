#include <configuration_block_access_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace configuration_block_access_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/configuration_block_access.tsv");
  if (vectors.size() != 5U) return 1;

  if (run(vectors[0]) !=
      "init;open:name=SVCMN.E5S:mode=00000002;path:name=SVCMN.E5S;create;"
      "write:offset=00000000:length=0000006c:sum=5a:content=5a;close;"
      "release;output=00") return 10;
  if (run(vectors[1]) !=
      "init;open:name=SVCMN.E5S:mode=00000002;"
      "write:offset=00000003:length=00000001:sum=7f:content=7f;close;"
      "release;output=00") return 11;

  const auto low_byte = run(vectors[2]);
  if (!contains(low_byte,
                "write:offset=00000000:length=0000006c:sum=55:content=00")) {
    return 12;
  }
  const auto read_existing = run(vectors[3]);
  if (!contains(read_existing,
                "read:index=00000000:length=00000001;close;release;"
                "output=c4")) {
    return 13;
  }
  const auto read_missing = run(vectors[4]);
  if (!contains(read_missing,
                "read:index=000000ff:length=00000001;close;release;"
                "output=9d")) {
    return 14;
  }
  return 0;
}
