#include "support/koeicda_lcmap_string_a_fixture.hpp"

#include <caocao/native/koeicda_convert_code_page.hpp>
#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_realloc.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <iostream>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

HANDLE private_heap = nullptr;
bool private_conversion = false;

std::int32_t __cdecl fixed_parse_long(const char*) noexcept {
  return 1252;
}

char* __cdecl checked_convert_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept {
  auto* const result = caocao::native::convert_koeicda_code_page(
      source_code_page, destination_code_page, source, source_length,
      destination, destination_capacity);
  if (result != nullptr) {
    private_conversion =
        ::HeapValidate(private_heap, 0, result) != FALSE;
  }
  return result;
}

bool verify_default_dependencies() {
  using namespace caocao::native;
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_realloc_dependencies();
  reset_koeicda_lcmap_string_dependencies();
  koeicda_runtime_dependencies().parse_long = &fixed_parse_long;
  if (initialize_runtime_heap(1) == 0) return false;

  auto mode = 2U;
  auto& hooks = koeicda_lcmap_string_dependencies();
  hooks.mode = &mode;
  hooks.convert_code_page = &checked_convert_code_page;
  private_heap = static_cast<HANDLE>(koeicda_crt_dependencies().heap_handle);
  private_conversion = false;

  std::string source(5000U, 'A');
  std::vector<char> destination(source.size() + 32U);
  (void)map_koeicda_string_a(
      0x0409U, 0U, source.data(), static_cast<int>(source.size()),
      destination.data(), static_cast<int>(destination.size()), 65001U, 0);

  terminate_runtime_heap();
  reset_koeicda_lcmap_string_dependencies();
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_realloc_dependencies();
  return private_conversion;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      koeicda_lcmap_string_a_test_support::load_vectors(argv[1]);
  if (vectors.size() < 16U) return 3;
  if (!verify_default_dependencies()) return 4;
  for (const auto& vector : vectors) {
    const auto result = koeicda_lcmap_string_a_test_support::run(vector);
    if (result.find("name=" + vector.name) != 0U) {
      std::cerr << "FAILED: " << vector.name << '\n';
      return 1;
    }
  }
  return 0;
}
