#include "support/status_path_fixture.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>

namespace {

void expect_contains(const std::string& value,
                     const std::string& expected) {
  if (value.find(expected) != std::string::npos) return;
  std::fprintf(stderr, "missing: %s\nactual: %s\n",
               expected.c_str(), value.c_str());
  std::abort();
}

}  // namespace

int main() {
  std::ifstream input(CAOCAO_SOURCE_DIR "/tests/vectors/status_path.tsv");
  if (!input) return 2;
  std::string header;
  std::getline(input, header);
  std::string line;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto output = status_path_test_support::run(
        status_path_test_support::load_line(line));
    if (output.find("name=alloc-fail ") != std::string::npos) {
      expect_contains(output, "result=ffff");
      expect_contains(output, "object=0000:0000 path=-");
      expect_contains(output, "trace=x=0001;y=0002;alloc=ffff;");
    } else if (output.find("name=no-truncation ") != std::string::npos) {
      expect_contains(output,
                      "path=0000:0000:0300ef000000000000000000");
    } else if (output.find("name=truncate-one ") != std::string::npos) {
      expect_contains(output,
                      "path=0001:0400:03ef00000000000000000000");
    } else if (output.find("name=terminal-code ") != std::string::npos) {
      expect_contains(output,
                      "path=0003:0c00:0212ef000000000000000000");
    }
  }
  return 0;
}
