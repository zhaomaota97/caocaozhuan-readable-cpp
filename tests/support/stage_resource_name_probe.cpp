#include <stage_resource_name_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace stage_resource_name_test_support;
  for (const auto& vector : load_vectors(argv[1]))
    std::cout << run(vector) << '\n';
  return 0;
}
