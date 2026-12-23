#include <caocao/native/startup_heap.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string_view>

namespace {
constexpr std::uint32_t kStatic = 0x0048f568U;
std::uint32_t retry_calls = 0;

int retry_callback(std::uint32_t) noexcept {
  ++retry_calls;
  return retry_calls == 1 ? 1 : 0;
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

void fill_block(std::uint32_t block, std::size_t size) {
  auto* bytes = static_cast<std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(block)));
  for (std::size_t index = 0; index < size; ++index) {
    bytes[index] = static_cast<std::uint8_t>(index * 37U + 11U);
  }
}

std::uint32_t block_hash(std::uint32_t block, std::size_t size) {
  return fnv1a(static_cast<const std::uint8_t*>(
                   reinterpret_cast<const void*>(
                       static_cast<std::uintptr_t>(block))),
               size);
}

std::uint32_t normalized_page_hash(
    const caocao::native::StartupHeapSnapshot& snapshot) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t offset = 0; offset < 0x10000U; ++offset) {
    std::uint8_t value = snapshot.region_bytes[offset];
    if (offset % 0x1000U < 4) {
      const auto page = offset / 0x1000U * 0x1000U;
      std::uint32_t relative = 0;
      for (std::size_t byte = 0; byte < 4; ++byte) {
        relative |= static_cast<std::uint32_t>(
            snapshot.region_bytes[page + byte]) << (byte * 8);
      }
      relative -= snapshot.region_begin;
      value = static_cast<std::uint8_t>(relative >> (offset % 4 * 8));
    }
    hash ^= value;
    hash *= 16777619U;
  }
  return hash;
}

std::uint32_t page_directory_hash(
    const caocao::native::StartupHeapSnapshot& snapshot) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t page = 0; page < 16; ++page) {
    const auto* bytes = snapshot.region_bytes + page * 0x1000U + 8U;
    for (std::size_t index = 0; index < 0xf0U; ++index) {
      hash ^= bytes[index];
      hash *= 16777619U;
    }
  }
  return hash;
}

std::uint32_t page_available_hash(
    const caocao::native::StartupHeapSnapshot& snapshot) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t page = 0; page < 16; ++page) {
    const auto offset = page * 0x1000U + 4U;
    for (std::size_t byte = 0; byte < 4; ++byte) {
      hash ^= snapshot.region_bytes[offset + byte];
      hash *= 16777619U;
    }
  }
  return hash;
}

const char* classify(std::uint32_t value, std::uint32_t metadata) {
  if (value == kStatic) return "static";
  if (value == metadata) return "self";
  return "dynamic";
}

void print_snapshot(std::string_view name,
                    const caocao::native::StartupHeapSnapshot& snapshot) {
  std::cout << name << ".next="
            << classify(snapshot.next, snapshot.metadata) << '\n';
  std::cout << name << ".previous="
            << classify(snapshot.previous, snapshot.metadata) << '\n';
  std::cout << name << ".descriptor-delta="
            << snapshot.descriptor_table - snapshot.metadata << '\n';
  std::cout << name << ".page-delta="
            << snapshot.page_header_table - snapshot.metadata << '\n';
  std::cout << name << ".span="
            << snapshot.region_end - snapshot.region_begin << '\n';
  std::cout << name << ".descriptor-hash="
            << fnv1a(snapshot.descriptor_bytes, 0x2000U)
            << '\n';
  std::cout << name << ".page-directory-hash="
            << page_directory_hash(snapshot) << '\n';
  std::cout << name << ".page-available=";
  for (std::size_t page = 0; page < 16; ++page) {
    std::uint32_t value = 0;
    std::memcpy(&value,
                snapshot.region_bytes + page * 0x1000U + 4U,
                sizeof(value));
    if (page != 0) std::cout << ',';
    std::cout << value;
  }
  std::cout << '\n';
  std::cout << name << ".page-available-hash="
            << page_available_hash(snapshot) << '\n';
  std::cout << name << ".page-hash=" << normalized_page_hash(snapshot)
            << '\n';
  std::cout << name << ".current="
            << classify(caocao::native::startup_heap_current_metadata(),
                        snapshot.metadata)
            << '\n';
  std::cout << name << ".cursor-index="
            << ((snapshot.descriptor_table - snapshot.metadata - 0x18U) / 8U)
            << '\n';
  std::cout << name << ".candidate-index="
            << ((snapshot.page_header_table == 0)
                    ? -1
                    : static_cast<std::int32_t>(
                          (snapshot.page_header_table - snapshot.metadata -
                           0x18U) /
                          8U))
            << '\n';
  std::cout << name << ".reclaim-count="
            << caocao::native::startup_heap_reclaim_count() << '\n';
}

}  // namespace

int main() {
  using namespace caocao::native;
  std::cout << "startup-result=" << initialize_startup_heap() << '\n';
  std::cout << "handle-nonzero=" << (startup_heap_handle() != 0) << '\n';
  const auto first = snapshot_startup_heap(kStatic);
  std::cout << "first.metadata=static\n";
  print_snapshot("first", first);

  const auto second_address = initialize_private_heap();
  std::cout << "second-result-nonzero=" << (second_address != 0) << '\n';
  std::cout << "second.metadata=dynamic\n";
  print_snapshot("second", snapshot_startup_heap(second_address));
  print_snapshot("list", snapshot_startup_heap(kStatic));

  const auto region = snapshot_startup_heap(kStatic).region_begin;
  std::cout << "limit-result="
            << allocate_heap_block_main(0xffffffe1U) << '\n';

  std::array<std::uint32_t, 256> blocks{};
  for (std::size_t index = 0; index < blocks.size(); ++index) {
    blocks[index] = allocate_heap_block_main(480);
    if (blocks[index] == 0) {
      std::cout << "allocation-failed=" << index << '\n';
      return 1;
    }
  }
  for (std::size_t index = 0; index < blocks.size(); ++index) {
    if (index == 0 || index == 7 || index == 8 ||
        index == 127 || index == 128 || index == 255) {
      std::cout << "block-" << index << '='
                << (blocks[index] - region) << '\n';
    }
  }
  for (std::size_t index = blocks.size(); index != 0; --index) {
    free_heap_block_main(blocks[index - 1]);
  }
  std::cout << "reclaim-count=" << startup_heap_reclaim_count()
            << '\n';
  print_snapshot("allocated", snapshot_startup_heap(kStatic));

  const auto reused = allocate_heap_block_main(0);
  std::cout << "zero-block="
            << (reused == 0 ? 0 : reused - region) << '\n';
  free_heap_block_main(reused);
  std::cout << "zero-reclaim-count="
            << startup_heap_reclaim_count() << '\n';

  const auto extra = allocate_heap_block_main(480);
  const auto extra_metadata =
      snapshot_startup_heap(startup_heap_current_metadata());
  std::cout << "post-reclaim-block="
            << (extra == 0 ? 0 : extra - extra_metadata.region_begin)
            << '\n';
  print_snapshot("post-reclaim", extra_metadata);
  free_heap_block_main(extra);

  const auto null_resized = reallocate_heap_block(0, 37);
  fill_block(null_resized, 37);
  std::cout << "realloc-null-size="
            << heap_block_size(null_resized) << '\n';
  std::cout << "realloc-null-hash=" << block_hash(null_resized, 37) << '\n';
  std::cout << "realloc-zero-result="
            << reallocate_heap_block(null_resized, 0) << '\n';

  const auto grow_original = allocate_heap_block_main(16);
  const auto grow_neighbor = allocate_heap_block_main(480);
  fill_block(grow_original, 16);
  free_heap_block_main(grow_neighbor);
  const auto grown = reallocate_heap_block(grow_original, 480);
  std::cout << "realloc-grow-same=" << (grown == grow_original) << '\n';
  std::cout << "realloc-grow-size=" << heap_block_size(grown)
            << '\n';
  std::cout << "realloc-grow-hash=" << block_hash(grown, 16) << '\n';

  const auto shrunk = reallocate_heap_block(grown, 100);
  std::cout << "realloc-shrink-same=" << (shrunk == grown) << '\n';
  std::cout << "realloc-shrink-size=" << heap_block_size(shrunk)
            << '\n';
  std::cout << "realloc-shrink-hash=" << block_hash(shrunk, 16) << '\n';

  const auto same_size = allocate_heap_block_main(480);
  fill_block(same_size, 16);
  const auto same_resized = reallocate_heap_block(same_size, 470);
  std::cout << "realloc-same-moved=" << (same_resized != same_size)
            << '\n';
  std::cout << "realloc-same-size=" << heap_block_size(same_resized)
            << '\n';
  std::cout << "realloc-same-hash=" << block_hash(same_resized, 16)
            << '\n';
  free_heap_block_main(same_resized);

  const auto blocked = allocate_heap_block_main(32);
  const auto blocker = allocate_heap_block_main(32);
  fill_block(blocked, 32);
  const auto moved = reallocate_heap_block(blocked, 480);
  std::cout << "realloc-moved-different=" << (moved != blocked) << '\n';
  std::cout << "realloc-moved-size=" << heap_block_size(moved)
            << '\n';
  std::cout << "realloc-moved-hash=" << block_hash(moved, 32) << '\n';
  free_heap_block_main(blocker);
  free_heap_block_main(moved);
  free_heap_block_main(shrunk);

  const auto external = allocate_heap_block_main(481);
  fill_block(external, 481);
  const auto external_resized = reallocate_heap_block(external, 700);
  std::cout << "realloc-external-size="
            << heap_block_size(external_resized) << '\n';
  std::cout << "realloc-external-hash="
            << block_hash(external_resized, 481) << '\n';
  free_heap_block_main(external_resized);

  const auto wrapper_block = allocate_heap_block_default_allocate(33);
  fill_block(wrapper_block, 33);
  std::cout << "wrapper-block-nonzero="
            << (wrapper_block != 0) << '\n';
  std::cout << "wrapper-size=" << heap_block_size(wrapper_block)
            << '\n';
  std::cout << "wrapper-hash=" << block_hash(wrapper_block, 33) << '\n';
  free_heap_block_default_free_heap_block(wrapper_block);

  struct ZeroCase {
    const char* name;
    std::int32_t element_size;
    std::int32_t element_count;
  };
  const std::array<ZeroCase, 18> zero_cases{{
      {"zero-product", 0, 0},
      {"unit", 1, 1},
      {"sixteen", 2, 8},
      {"odd", 3, 7},
      {"small-240", 15, 16},
      {"small-256", 16, 16},
      {"small-304", 17, 17},
      {"small-boundary", 30, 16},
      {"heap-496", 31, 16},
      {"heap-512", 32, 16},
      {"heap-10000", 100, 100},
      {"wrapped-zero", 0x10000, 0x10000},
      {"wrapped-nonzero", 0x10001, 0x10000},
      {"negative-product", -1, -1},
      {"oversized-ff0", -16, 1},
      {"oversized-ffffffff", -1, 1},
      {"oversized-fffffffe", 0x7fffffff, 2},
      {"oversized-ffffffe0", -32, 1},
  }};
  std::array<std::uint32_t, zero_cases.size()> zero_blocks{};
  for (std::size_t index = 0; index < zero_cases.size(); ++index) {
    const auto& item = zero_cases[index];
    const auto block = allocate_zeroed_block(
        item.element_size, item.element_count);
    zero_blocks[index] = block;
    std::cout << "zeroed-" << item.name << '=';
    if (block == 0) {
      std::cout << "null\n";
      continue;
    }
    auto bytes = static_cast<std::uint32_t>(item.element_size) *
                 static_cast<std::uint32_t>(item.element_count);
    if (bytes < 0xffffffe1U) {
      bytes = bytes == 0U ? 0x10U : (bytes + 0xfU) & 0xfffffff0U;
    }
    std::uint32_t metadata = 0;
    std::uint32_t page = 0;
    const auto header = locate_block_header(block, &metadata, &page);
    if (header != 0) {
      std::cout << "page:" << block - page;
    } else {
      std::cout << "external";
    }
    std::cout << ",size=" << heap_block_size(block)
              << ",hash=" << block_hash(block, bytes) << '\n';
  }
  for (const auto block : zero_blocks) {
    if (block != 0) free_heap_block_main(block);
  }
  std::cout << "zeroed-reclaim-count="
            << startup_heap_reclaim_count() << '\n';

  const auto previous_callback = exchange_global(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &retry_callback)));
  retry_calls = 0;
  set_startup_heap_retry_flag(1);
  const auto zero_retry_result = allocate_zeroed_block(-16, 1);
  std::cout << "zero-retry-result=" << zero_retry_result << '\n';
  std::cout << "zero-retry-calls=" << retry_calls << '\n';
  retry_calls = 0;
  const auto zero_retry_once_result = allocate_zeroed_block(-31, 1);
  std::cout << "zero-retry-once-result=" << zero_retry_once_result << '\n';
  std::cout << "zero-retry-once-calls=" << retry_calls << '\n';
  retry_calls = 0;
  const auto retry_result = allocate_heap_block_main(0xffffffe0U);
  set_startup_heap_retry_flag(0);
  std::cout << "retry-result=" << retry_result << '\n';
  std::cout << "retry-calls=" << retry_calls << '\n';
  exchange_global(previous_callback);

  const auto vector_initial_block =
      caocao::native::initialize_heap_vector();
  const auto vector_initial_begin =
      caocao::native::startup_heap_vector_begin();
  const auto vector_initial_end =
      caocao::native::startup_heap_vector_end();
  std::cout << "vector-initial-nonzero="
            << (vector_initial_block != 0) << '\n';
  std::cout << "vector-initial-empty="
            << (vector_initial_begin == vector_initial_end) << '\n';
  std::cout << "vector-initial-capacity="
            << caocao::native::heap_block_size(vector_initial_begin)
            << '\n';
  const std::array<std::uint32_t, 36> vector_values{
      0x11111111U, 0x22222222U, 0x33333333U,
      0x44444444U, 0x55555555U, 0x66666666U,
      0x77777777U, 0x88888888U, 0x99999999U,
      0xAAAAAAAAU, 0x10000001U, 0x10000002U,
      0x10000003U, 0x10000004U, 0x10000005U,
      0x10000006U, 0x10000007U, 0x10000008U,
      0x10000009U, 0x1000000AU, 0x1000000BU,
      0x1000000CU, 0x1000000DU, 0x1000000EU,
      0x1000000FU, 0x10000010U, 0x10000011U,
      0x10000012U, 0x10000013U, 0x10000014U,
      0x10000015U, 0x10000016U, 0x10000017U,
      0x10000018U, 0x10000019U, 0x1000001AU};
  std::cout << "vector-direct-results=";
  for (std::size_t index = 0; index < vector_values.size(); ++index) {
    if (index != 0) std::cout << ',';
    std::cout << caocao::native::append_heap_vector(
        vector_values[index]);
  }
  std::cout << '\n';
  std::cout << "vector-boolean-results="
            << caocao::native::append_heap_vector_boolean(0xABCDEF01U)
            << ',' << caocao::native::append_heap_vector_boolean(0)
            << '\n';
  const auto vector_begin = caocao::native::startup_heap_vector_begin();
  const auto vector_end = caocao::native::startup_heap_vector_end();
  std::cout << "vector-count=" << (vector_end - vector_begin) / 4U << '\n';
  std::cout << "vector-capacity="
            << caocao::native::heap_block_size(vector_begin) << '\n';
  std::cout << "vector-values=";
  for (std::uint32_t address = vector_begin; address < vector_end;
       address += 4U) {
    if (address != vector_begin) std::cout << ',';
    std::uint32_t value = 0;
    std::memcpy(&value,
                reinterpret_cast<const void*>(
                    static_cast<std::uintptr_t>(address)),
                sizeof(value));
    std::cout << value;
  }
  std::cout << '\n';
  return 0;
}
