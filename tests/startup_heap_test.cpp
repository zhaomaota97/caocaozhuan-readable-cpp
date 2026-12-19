#include <caocao/native/startup_heap.hpp>

#include <cstdlib>
#include <cstring>
#include <iostream>

namespace {
void require(bool condition, const char* message) {
  if (condition) return;
  std::cerr << message << '\n';
  std::exit(1);
}
}  // namespace

int main() {
  using namespace caocao::native;
  require(initialize_startup_heap_483bc0() == 1,
          "private heap initialization must succeed");
  require(startup_heap_handle_4bd764() != 0,
          "private heap handle must be stored");

  const auto first = snapshot_startup_heap(0x0048f568U);
  require(first.metadata == 0x0048f568U,
          "first heap metadata must use the static descriptor");
  require(first.next == 0x0048f568U && first.previous == 0x0048f568U,
          "static descriptor must initially link to itself");
  require(first.descriptor_table == 0x0048f580U,
          "descriptor table must start at metadata + 0x18");
  require(first.page_header_table == 0x0048f600U,
          "page-header table must start at metadata + 0x98");
  require(first.region_end - first.region_begin == 0x400000U,
          "heap reservation must span four MiB");
  for (std::size_t index = 0; index < 16; ++index) {
    require(first.descriptor_prefix[index] == 0xf0U,
            "the first sixteen descriptor classes must be zero-sized");
  }
  require(first.descriptor_prefix[16] == 0xffffffffU,
          "descriptor class sixteen must use the invalid sentinel");
  require(first.first_pages[0][0] - first.region_begin == 8U,
          "first page pointer must target page + 8");
  require(first.first_pages[0][1] == 0xf0U &&
              first.first_pages[0][2] == 0xffU,
          "first page header values must match the native layout");
  require(first.last_pages[1][0] - first.region_begin == 0xf008U,
          "last committed page pointer must match the native layout");

  const auto second_metadata = initialize_private_heap_483ea0();
  require(second_metadata != 0 && second_metadata != 0x0048f568U,
          "second initialization must allocate a dynamic descriptor");
  const auto second = snapshot_startup_heap(second_metadata);
  require(second.next == 0x0048f568U && second.previous == 0x0048f568U,
          "dynamic descriptor must link to the sentinel");
  require(second.descriptor_table - second.metadata == 0x18U &&
              second.page_header_table - second.metadata == 0x98U,
          "dynamic descriptor tables must preserve native offsets");
  require(second.region_end - second.region_begin == 0x400000U,
          "dynamic heap reservation must span four MiB");

  const auto list = snapshot_startup_heap(0x0048f568U);
  require(list.next == second_metadata && list.previous == second_metadata,
          "sentinel must point at the newly appended descriptor");
  require(initialize_heap_vector_481120() != 0,
          "vector initialization must allocate the native 128-byte buffer");
  const std::uint32_t vector_begin = startup_heap_vector_begin_4bd890();
  require(startup_heap_vector_end_4bd88c() == vector_begin,
          "new vector storage must begin empty");
  require(heap_block_size_482bc0(vector_begin) == 128U,
          "vector storage must start with the native 128-byte capacity");
  for (std::uint32_t index = 0; index < 36; ++index) {
    const auto value = 0x10000000U + index;
    require(append_heap_vector_481080(value) == value,
            "vector append must return the appended value");
  }
  require(append_heap_vector_boolean_481100(0xABCDEF01U) == 0,
          "nonzero vector append must report boolean success");
  require(append_heap_vector_boolean_481100(0) == -1,
          "zero append must preserve the native false-negative result");
  const auto final_vector_end = startup_heap_vector_end_4bd88c();
  require(final_vector_end - vector_begin == 38U * sizeof(std::uint32_t),
          "vector append must advance the tail by one dword per call");
  require(heap_block_size_482bc0(vector_begin) == 160U,
          "repeated appends must preserve the 16-byte growth increment");
  return 0;
}
