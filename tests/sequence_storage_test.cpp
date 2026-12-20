#include <caocao/native/sequence_storage.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

using Dependencies = caocao::native::SequenceStorageDependencies;

struct FakeAllocator {
  std::array<std::uint8_t, 0x2000> arena{};
  std::uint32_t next = 0x1000;
  std::uint32_t allocation_index = 0;
  std::uint32_t fail_allocation = 0;
  std::vector<std::uint32_t> allocation_sizes;
  std::vector<std::uint32_t> freed;
  std::uint32_t retry = 0x11223344U;
};

FakeAllocator fake;

std::uint32_t arena_base() noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fake.arena.data()));
}

std::uint32_t __cdecl swap_retry(std::uint32_t value) noexcept {
  const auto previous = fake.retry;
  fake.retry = value;
  return previous;
}

std::uint32_t __cdecl allocate_block(std::uint32_t size) noexcept {
  ++fake.allocation_index;
  fake.allocation_sizes.push_back(size);
  if (fake.allocation_index == fake.fail_allocation) return 0U;
  const auto block = arena_base() + fake.next;
  fake.next += (size + 0x3fU) & ~0x3fU;
  return block;
}

void __cdecl free_block(std::uint32_t block) noexcept {
  fake.freed.push_back(block);
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4);
}

std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4);
  return value;
}

void reset_fake() {
  fake = FakeAllocator{};
  auto& dependencies = caocao::native::sequence_storage_dependencies();
  dependencies = {&swap_retry, &allocate_block, &free_block};
}

void check(bool condition, int failure) {
  if (!condition) std::exit(failure);
}

}  // namespace

int main() {
  {
    reset_fake();
    std::array<std::uint8_t, 0x40> object{};
    const std::uint32_t sizes[] = {3, 7, 9};
    check(caocao::native::replace_sequence_pointer_array_40fe1f(
              object.data(), nullptr, 3, sizes) == 1U,
          1);
    check(load_u32(object.data(), 0x18) == 3U, 2);
    check(load_u32(object.data(), 0x1c) == arena_base() + 0x1000U, 3);
    check(fake.allocation_sizes == std::vector<std::uint32_t>({12, 3, 7, 9}), 4);
    check(load_u32(reinterpret_cast<void*>(arena_base() + 0x1000U), 0) ==
              arena_base() + 0x1040U,
          5);
    check(load_u32(reinterpret_cast<void*>(arena_base() + 0x1000U), 4) ==
              arena_base() + 0x1080U,
          6);
    check(load_u32(reinterpret_cast<void*>(arena_base() + 0x1000U), 8) ==
              arena_base() + 0x10c0U,
          7);
    check(fake.retry == 0x11223344U, 8);
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x40> object{};
    store_u32(object.data(), 0x18, 2);
    store_u32(object.data(), 0x1c, arena_base() + 0x400U);
    store_u32(reinterpret_cast<void*>(arena_base() + 0x400U), 0,
              arena_base() + 0x500U);
    store_u32(reinterpret_cast<void*>(arena_base() + 0x400U), 4,
              arena_base() + 0x600U);
    const std::uint32_t sizes[] = {1};
    check(caocao::native::replace_sequence_pointer_array_40fe1f(
              object.data(), nullptr, 1, sizes) == 1U,
          9);
    check(fake.freed == std::vector<std::uint32_t>({arena_base() + 0x500U,
                                                    arena_base() + 0x600U,
                                                    arena_base() + 0x400U}),
          10);
    check(fake.retry == 0x11223344U, 11);
  }
  {
    reset_fake();
    fake.fail_allocation = 3;
    std::array<std::uint8_t, 0x40> object{};
    const std::uint32_t sizes[] = {1, 2, 3};
    check(caocao::native::replace_sequence_pointer_array_40fe1f(
              object.data(), nullptr, 3, sizes) == 0U,
          12);
    check(fake.freed == std::vector<std::uint32_t>({arena_base() + 0x1040U,
                                                    arena_base() + 0x1000U}),
          13);
    check(fake.retry == 0x11223344U, 14);
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x80> object{};
    store_u32(object.data(), 0x18, 2);
    store_u32(object.data(), 0x1c, arena_base() + 0x400U);
    store_u32(reinterpret_cast<void*>(arena_base() + 0x400U), 0,
              arena_base() + 0x600U);
    store_u32(reinterpret_cast<void*>(arena_base() + 0x400U), 4,
              arena_base() + 0x700U);
    const std::uint32_t counts[] = {3, 2};
    check(caocao::native::fill_sequence_pointer_blocks_40ff90(
              object.data(), nullptr, 2, counts) == 1U,
          15);
    for (std::uint32_t index = 0; index < 8; ++index) {
      check(*reinterpret_cast<std::uint8_t*>(arena_base() + 0x600U + index) ==
                (index < 3 ? 0xffU : 0U),
            16);
      check(*reinterpret_cast<std::uint8_t*>(arena_base() + 0x700U + index) ==
                (index < 2 ? 0xffU : 0U),
            17);
    }
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x40> object{};
    store_u32(object.data(), 0x18, 2);
    store_u32(object.data(), 0x1c, arena_base() + 0x400U);
    store_u32(reinterpret_cast<void*>(arena_base() + 0x400U), 0,
              arena_base() + 0x600U);
    store_u32(reinterpret_cast<void*>(arena_base() + 0x400U), 4, 0);
    const std::uint32_t counts[] = {1, 1};
    check(caocao::native::fill_sequence_pointer_blocks_40ff90(
              object.data(), nullptr, 2, counts) == 0U,
          18);
    check(fake.freed ==
              std::vector<std::uint32_t>({arena_base() + 0x400U}),
          19);
    check(caocao::native::fill_sequence_pointer_blocks_40ff90(
              object.data(), nullptr, 1, counts) == 0U,
          20);
  }
  return 0;
}
