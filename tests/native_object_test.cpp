#include <caocao/native/native_object.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {
struct Node {
  std::uintptr_t next;
  std::uint32_t key;
  std::uint32_t value;
};
void check(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::abort();
}
}  // namespace

int main() {
  using namespace caocao::native;
  std::array<std::uint8_t, 16> object{};
  set_differential_native_object_value(0x004b68c8U, 0xffffffffU);
  check(reinterpret_cast<std::uintptr_t>(
            initialize_native_object_462765(object.data())) ==
            reinterpret_cast<std::uintptr_t>(object.data()), 1U);
  check(global_object_count_4b68c8(), 0U);
  std::uint32_t word = 0;
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486f00U);
  std::memcpy(&word, object.data() + 4, sizeof(word));
  check(word, 0U);
  std::memcpy(&word, object.data() + 8, sizeof(word));
  check(word, 0U);

  Node second{};
  second.key = 0x2222;
  second.value = 0x5555aaaa;
  Node first{reinterpret_cast<std::uintptr_t>(&second), 0x1111, 0xaaaa5555};
  std::uint32_t output = 0xdeadbeef;
  check(lookup_linked_list_value_462650(&first, 0x1111, &output), 1U);
  check(output, 0xaaaa5555U);
  check(lookup_linked_list_value_462650(&first, 0x2222, &output), 1U);
  check(output, 0x5555aaaaU);
  output = 0xdeadbeef;
  check(lookup_linked_list_value_462650(&first, 0x3333, &output), 0U);
  check(output, 0xdeadbeefU);

  set_differential_native_object_value(0x004b68c8U, 7U);
  initialize_text_object_40e290(object.data());
  check(global_object_count_4b68c8(), 8U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486580U);
  return 0;
}
