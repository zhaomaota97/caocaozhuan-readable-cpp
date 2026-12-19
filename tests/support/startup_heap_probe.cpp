#include <caocao/native/startup_heap.hpp>

#include <cstdint>
#include <iostream>
#include <string_view>

namespace {
constexpr std::uint32_t kStatic = 0x0048f568U;

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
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
  std::cout << name << ".page-hash=" << normalized_page_hash(snapshot)
            << '\n';
}

}  // namespace

int main() {
  using namespace caocao::native;
  std::cout << "startup-result=" << initialize_startup_heap_483bc0() << '\n';
  std::cout << "handle-nonzero=" << (startup_heap_handle_4bd764() != 0) << '\n';
  const auto first = snapshot_startup_heap(kStatic);
  std::cout << "first.metadata=static\n";
  print_snapshot("first", first);

  const auto second_address = initialize_private_heap_483ea0();
  std::cout << "second-result-nonzero=" << (second_address != 0) << '\n';
  std::cout << "second.metadata=dynamic\n";
  print_snapshot("second", snapshot_startup_heap(second_address));
  print_snapshot("list", snapshot_startup_heap(kStatic));
  return 0;
}
