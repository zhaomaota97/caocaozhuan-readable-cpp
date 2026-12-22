#include <progress_resource_loading_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace progress_resource_loading_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/progress_resource_loading.tsv");
  if (vectors.size() != 4U) return 1;
  if (run(vectors[0]) !=
      "init;open;destroy;result=00000000:output=00000000") return 10;
  if (run(vectors[1]) !=
      "init;open;decode:index=ffffffff:output=yes;close;destroy;"
      "result=00000000:output=000000a5") return 11;
  const auto success = run(vectors[2]);
  if (!contains(success, "decode:index=00000007:output=yes;close;destroy;"
                         "result=00000001:output=000000a5")) return 12;
  const auto null_output = run(vectors[3]);
  if (!contains(null_output, "decode:index=80000000:output=no;close;destroy;"
                             "result=00000001:output=00000000")) return 13;
  return 0;
}
