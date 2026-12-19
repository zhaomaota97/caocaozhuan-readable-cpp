#include "support/palette_loading_fixture.hpp"

#include <exception>
#include <string>

int main() {
  try {
    const auto vectors = palette_loading_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/palette_loading.tsv");
    if (vectors.size() != 12U) return 10;
    for (const auto& vector : vectors) {
      const auto output = palette_loading_test_support::run(vector);
      const auto trace_prefix = vector.operation == 0x41e050U
                                    ? "trace=reset;mode=00000007;"
                                    : "trace=mode=00000007;";
      if (output.find("name=" + vector.name) == std::string::npos ||
          output.find(trace_prefix) == std::string::npos ||
          output.find(" palette=") == std::string::npos ||
          output.find(" lookup=") == std::string::npos) {
        return 11;
      }
    }
  } catch (const std::exception&) {
    return 12;
  }
  return 0;
}
