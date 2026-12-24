#include "support/autodll_command_line_initializer_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      autodll_command_line_initializer_test_support::load_vectors(argv[1]);
  if (vectors.size() != 9U) return 9;
  const auto plain =
      autodll_command_line_initializer_test_support::run(vectors[2]);
  if (plain.find("allocate=0000000c:yes;compat=00;module=module-path;"
                 "module-data=433a2f43616f63616f2f456b64352e65786500;"
                 "command=command;arguments=allocation;argc=1;") ==
      std::string::npos) return 10;
  const auto failure =
      autodll_command_line_initializer_test_support::run(vectors[6]);
  if (failure.find("arguments=cdcdcdcd;argc=305419896;memory=null;"
                   "result=ffffffff;") == std::string::npos) return 11;
  const auto initialized =
      autodll_command_line_initializer_test_support::run(vectors[7]);
  if (initialized.find("init=allocate=") == std::string::npos) return 12;
  return 0;
}
