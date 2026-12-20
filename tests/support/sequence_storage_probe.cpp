#include <caocao/native/sequence_storage.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string case_name;
  std::uint32_t address = 0;
  std::array<std::uint32_t, 3> values{};
  std::uint32_t object_count = 0;
  std::uint32_t setup = 0;
  std::uint32_t fail_allocation = 0;
};

struct FakeAllocator {
  std::array<std::uint8_t, 0x2000> arena{};
  std::uint32_t next = 0x1000;
  std::uint32_t allocation_index = 0;
  std::uint32_t fail_allocation = 0;
  std::uint32_t retry = 0x11223344U;
  std::vector<std::uint32_t> allocation_sizes;
  std::vector<std::uint32_t> freed_offsets;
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
  const auto base = arena_base();
  fake.freed_offsets.push_back(block >= base && block < base + fake.arena.size()
                                   ? block - base
                                   : 0xffffffffU);
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4);
}

std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4);
  return value;
}

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::string offset_hex(std::uint32_t pointer) {
  const auto base = arena_base();
  if (pointer >= base && pointer < base + fake.arena.size()) {
    return hex8(pointer - base);
  }
  if (pointer == 0U) return "null";
  return "other";
}

template <typename Container>
std::string join_offsets(const Container& values) {
  std::ostringstream stream;
  stream << '[';
  bool first = true;
  for (const auto value : values) {
    if (!first) stream << ',';
    first = false;
    stream << offset_hex(value);
  }
  stream << ']';
  return stream.str();
}

std::string join_sizes() {
  std::ostringstream stream;
  stream << '[';
  for (std::size_t index = 0; index < fake.allocation_sizes.size(); ++index) {
    if (index != 0) stream << ',';
    stream << hex8(fake.allocation_sizes[index]);
  }
  stream << ']';
  return stream.str();
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) std::exit(1);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::vector<std::string> values;
    std::string field;
    while (std::getline(fields, field, '\t')) values.push_back(field);
    if (values.size() != 8) std::exit(2);
    Vector vector;
    vector.case_name = values[0];
    vector.address = static_cast<std::uint32_t>(std::stoul(values[1], nullptr, 0));
    for (std::size_t index = 0; index < 3; ++index) {
      vector.values[index] =
          static_cast<std::uint32_t>(std::stoul(values[2 + index], nullptr, 0));
    }
    vector.object_count =
        static_cast<std::uint32_t>(std::stoul(values[5], nullptr, 0));
    vector.setup =
        static_cast<std::uint32_t>(std::stoul(values[6], nullptr, 0));
    vector.fail_allocation =
        static_cast<std::uint32_t>(std::stoul(values[7], nullptr, 0));
    result.push_back(vector);
  }
  return result;
}

std::string snapshot(const Vector& vector) {
  fake = FakeAllocator{};
  fake.fail_allocation = vector.fail_allocation;
  for (std::size_t index = 0; index < fake.arena.size(); ++index) {
    fake.arena[index] = static_cast<std::uint8_t>((index * 7U + 3U) & 0xffU);
  }

  std::array<std::uint8_t, 0x4000> object{};
  const auto base = arena_base();
  if (vector.address == 0x0040FE1FU) {
    if (vector.setup != 0) {
      store_u32(object.data(), 0x18, vector.object_count);
      store_u32(object.data(), 0x1c, base + 0x400U);
      store_u32(reinterpret_cast<void*>(base + 0x400U), 0, base + 0x500U);
      store_u32(reinterpret_cast<void*>(base + 0x400U), 4, base + 0x600U);
    }
  } else {
    store_u32(object.data(), 0x18, vector.object_count);
    store_u32(object.data(), 0x1c, base + 0x400U);
    for (std::uint32_t index = 0; index < 3; ++index) {
      const auto block = vector.setup == index + 1U ? 0U
          : base + 0x600U + index * 0x80U;
      store_u32(reinterpret_cast<void*>(base + 0x400U), index * 4U, block);
    }
  }

  auto old_dependencies = caocao::native::sequence_storage_dependencies();
  caocao::native::sequence_storage_dependencies() = {&swap_retry,
                                                     &allocate_block,
                                                     &free_block};
  std::uint32_t returned = 0;
  if (vector.address == 0x0040FE1FU) {
    returned = caocao::native::replace_sequence_pointer_array_40fe1f(
        object.data(), nullptr, vector.values[0], vector.values.data() + 1);
  } else {
    returned = caocao::native::fill_sequence_pointer_blocks_40ff90(
        object.data(), nullptr, vector.values[0], vector.values.data() + 1);
  }
  caocao::native::sequence_storage_dependencies() = old_dependencies;

  std::ostringstream output;
  output << vector.case_name << '\t' << hex8(vector.address) << '\t'
         << hex8(returned) << "\treturn=" << hex8(returned)
         << ";retry=" << hex8(fake.retry)
         << ";count=" << hex8(load_u32(object.data(), 0x18))
         << ";array=" << offset_hex(load_u32(object.data(), 0x1c))
         << ";allocs=" << join_sizes()
         << ";frees=[";
  for (std::size_t index = 0; index < fake.freed_offsets.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(fake.freed_offsets[index]);
  }
  output << "];entries=[";
  const auto array = load_u32(object.data(), 0x1c);
  const auto count = load_u32(object.data(), 0x18);
  for (std::uint32_t index = 0; index < count && index < 3; ++index) {
    if (index != 0) output << ',';
    output << (array == 0U
                   ? "null"
                   : offset_hex(load_u32(
                         reinterpret_cast<const void*>(array), index * 4U)));
  }
  output << "];blocks=";
  if (vector.address == 0x0040FF90U) {
    output << '[';
    for (std::uint32_t index = 0; index < vector.object_count && index < 3;
         ++index) {
      if (index != 0) output << ',';
      const auto block = load_u32(reinterpret_cast<const void*>(base + 0x400U),
                                  index * 4U);
      if (block == 0U) {
        output << "null";
        continue;
      }
      output << '[';
      for (std::uint32_t byte = 0; byte < 8; ++byte) {
        if (byte != 0) output << ',';
        output << std::hex << std::setfill('0') << std::setw(2)
               << static_cast<unsigned>(*reinterpret_cast<const std::uint8_t*>(
                      block + byte));
      }
      output << ']';
    }
    output << ']';
  } else {
    output << "n/a";
  }
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << snapshot(vector) << '\n';
  }
  return 0;
}
