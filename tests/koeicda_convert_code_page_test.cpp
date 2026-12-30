#include "support/koeicda_convert_code_page_fixture.hpp"

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_realloc.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <iostream>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

bool verify_default_dependencies() {
  using namespace caocao::native;
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_realloc_dependencies();
  reset_koeicda_convert_code_page_dependencies();
  if (initialize_runtime_heap(1) == 0) return false;

  std::string source(5000U, 'A');
  auto length = static_cast<std::uint32_t>(source.size());
  auto* const converted = convert_koeicda_code_page(
      65001U, 1252U, source.data(), &length, nullptr, 0);
  auto& crt = koeicda_crt_dependencies();
  const bool private_allocation =
      converted != nullptr &&
      ::HeapValidate(static_cast<HANDLE>(crt.heap_handle), 0, converted) != FALSE;
  koeicda_free(converted);

  terminate_runtime_heap();
  reset_koeicda_convert_code_page_dependencies();
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_realloc_dependencies();
  return private_allocation;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      koeicda_convert_code_page_test_support::load_vectors(argv[1]);
  if (vectors.size() < 16U) return 3;
  if (!verify_default_dependencies()) return 4;
  for (const auto& vector : vectors) {
    const auto result = koeicda_convert_code_page_test_support::run(vector);
    if (result.find("name=" + vector.name) != 0U) {
      std::cerr << "FAILED: " << vector.name << '\n';
      return 1;
    }
  }
  return 0;
}
