#include "support/text_formatting_fixture.hpp"

#include <iostream>
#include <string>

namespace {

using text_formatting_test_support::Vector;

std::string buffer_prefix(const std::string& row, std::size_t length) {
  const auto marker = row.find(" buffer=");
  return marker == std::string::npos
             ? std::string{}
             : row.substr(marker + 8, length * 2U);
}

bool contains(const std::string& value, const std::string& expected) {
  return value.find(expected) != std::string::npos;
}

int fail(const Vector& vector, const std::string& actual,
         const std::string& expected) {
  std::cerr << "case=" << vector.name << '\n'
            << "actual:   " << actual << '\n'
            << "expected: " << expected << '\n';
  return 1;
}

}  // namespace

int main() {
  using namespace text_formatting_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_formatting.tsv");
  if (vectors.size() != 20U) return 10;

  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.empty()) return fail(vector, row, "nonempty snapshot");
    if (vector.name == "e56b-c" &&
        buffer_prefix(row, 4) != "41454200") {
      return fail(vector, row, "AXB followed by terminator");
    }
    if (vector.name == "e56b-string-width" &&
        buffer_prefix(row, 9) != "5b6162636465665d00") {
      return fail(vector, row, "oversized width leaves the string unchanged");
    }
    if (vector.name == "e56b-string-left" &&
        buffer_prefix(row, 11) != "5b61626320202020205d00") {
      return fail(vector, row, "left-aligned string padding");
    }
    if (vector.name == "e56b-string-precision" &&
        buffer_prefix(row, 8) != "5b20206162635d00") {
      return fail(vector, row, "width is based on the full string before precision");
    }
    if (vector.name == "e56b-string-null" &&
        buffer_prefix(row, 7) != "5b202020205d00") {
      return fail(vector, row, "null string as the fixed empty string");
    }
    if (vector.name == "e56b-d-positive" &&
        buffer_prefix(row, 8) != "5b30303030375d00") {
      return fail(vector, row, "zero-padded decimal");
    }
    if (vector.name == "e56b-d-negative") {
      if (buffer_prefix(row, 9) != "5b2020202d34325d00" ||
          !contains(row, "args=0000002a")) {
        return fail(vector, row, "negative decimal and in-place absolute value");
      }
    }
    if (vector.name == "e56b-percent" &&
        buffer_prefix(row, 5) != "3130302500") {
      return fail(vector, row, "literal percent");
    }
    if (vector.name == "e56b-mode0-stop") {
      if (!contains(row, "result=00001234") ||
          !contains(row, "char=41:") ||
          contains(row, "char=42:")) {
        return fail(vector, row, "nonzero parser result stops after A");
      }
    }
    if (vector.name == "faa0-d" &&
        (!contains(row, "order=begin;end;") ||
         buffer_prefix(row, 5) != "5b31325d00")) {
      return fail(vector, row, "wrapper ordering and output");
    }
  }
  return 0;
}
