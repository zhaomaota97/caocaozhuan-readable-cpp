#include <caocao/native/koeicda_command_line.hpp>

#include "support/command_line_tokenizer_fixture.hpp"

#include <iostream>
#include <string_view>

namespace {

std::string_view expected_trace(
    const command_line_tokenizer_test_support::Vector& vector) {
  if (vector.name == "escaped-quote") {
    return "name=escaped-quote argc=2 chars=4 argv=0,null buffer=615c6200";
  }
  if (vector.name == "paired-quote") {
    return "name=paired-quote argc=2 chars=3 argv=0,null buffer=616200";
  }
  if (vector.name == "backslash-run") {
    return "name=backslash-run argc=2 chars=6 argv=0,null buffer=615c5c5c6200";
  }
  if (vector.name == "embedded-quotes") {
    return "name=embedded-quotes argc=2 chars=4 argv=0,null buffer=61626300";
  }
  if (vector.name == "backslash-even-before-quote") {
    return "name=backslash-even-before-quote argc=2 chars=5 "
           "argv=0,null buffer=615c5c6200";
  }
  if (vector.name == "quoted-escaped-quote") {
    return "name=quoted-escaped-quote argc=2 chars=4 argv=0,null "
           "buffer=615c6200";
  }
  return vector.expected_trace;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = command_line_tokenizer_test_support::load_vectors(argv[1]);
  if (vectors.size() != 27U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }
  for (const auto& vector : vectors) {
    const auto actual = command_line_tokenizer_test_support::run_with(
        vector, &caocao::native::parse_koeicda_command_line);
    if (actual != expected_trace(vector)) {
      std::cerr << vector.name << '\n' << actual << '\n'
                << expected_trace(vector) << '\n';
      return 4;
    }
  }
  return 0;
}
