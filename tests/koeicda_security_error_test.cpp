#include "support/koeicda_security_error_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_security_error_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 6U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }

  if (run(vectors[0]).find(
          "handler=00000001:0000004d;exit=00000003;message=;"
          "exit-code=00000003;") == std::string::npos) {
    return 4;
  }

  run(vectors[1]);
  const std::string missing =
      "Buffer overrun detected!\n\nProgram: <program name unknown>\n\n"
      "A buffer overrun has been detected which has corrupted the program's\n"
      "internal state.  The program cannot safely continue execution and must\n"
      "now be terminated.\n";
  if (context().message != missing) return 5;

  run(vectors[2]);
  if (context().message.find("Program: C:\\game\\Ekd5.exe\n\n") ==
      std::string::npos) {
    return 6;
  }

  run(vectors[3]);
  const std::string long_path =
      "C:\\a-very-long-directory-name\\another-long-directory\\Ekd5.exe";
  const auto tail = "..." + long_path.substr(long_path.size() - 46U);
  if (context().message.find("Program: " + tail + "\n\n") ==
      std::string::npos) {
    return 7;
  }

  run(vectors[4]);
  if (context().message.find("Program: " + std::string(49U, 'b') + "\n\n") ==
      std::string::npos) {
    return 8;
  }

  run(vectors[5]);
  if (context().message.find("Buffer overrun detected!") != 0U ||
      context().exit_code != 3U) {
    return 9;
  }
  return 0;
}
