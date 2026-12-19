#include <caocao/native/native_object.hpp>

#include <array>
#include <cstdio>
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
  if (actual != expected) {
    std::fprintf(stderr, "native-object mismatch: actual=%08x expected=%08x\n",
                 actual, expected);
    std::abort();
  }
}
}  // namespace

int main() {
  using namespace caocao::native;
  std::array<std::uint8_t, 0x800> object{};
  object.fill(0x5aU);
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

  set_differential_native_object_value(0x004b68c8U, 5U);
  initialize_native_subobject_472820(object.data());
  check(global_object_count_4b68c8(), 6U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486f78U);

  set_differential_native_object_value(0x004b68c8U, 0xffffffffU);
  initialize_native_layout_object_463bad(object.data());
  check(global_object_count_4b68c8(), 1U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486f20U);
  check(object[0x14], 0U);
  check(object[0x15], 0x5aU);
  check(object[0x16], 0x5aU);
  check(object[0x17], 0x5aU);
  std::memcpy(&word, object.data() + 0x28, sizeof(word));
  check(word, 0x01000013U);
  std::memcpy(&word, object.data() + 0x30, sizeof(word));
  check(word, 0x0100001eU);
  std::memcpy(&word, object.data() + 0x38, sizeof(word));
  check(word, 0x010000aaU);
  std::memcpy(&word, object.data() + 0x40, sizeof(word));
  check(word, 0x00486f78U);
  std::memcpy(&word, object.data() + 0x44, sizeof(word));
  check(word, 0U);

  set_differential_native_object_value(0x004b68c8U, 100U);
  initialize_text_layout_object_40e250(object.data());
  check(global_object_count_4b68c8(), 102U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486528U);
  std::memcpy(&word, object.data() + 0x2c, sizeof(word));
  check(word, 0x01000013U);
  std::memcpy(&word, object.data() + 0x34, sizeof(word));
  check(word, 0x0100001eU);

  initialize_text_base_object_40e210(object.data());
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004864d0U);
  check(global_object_count_4b68c8(), 104U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 10U);
  initialize_text_subobject_40e410(object.data());
  check(global_object_count_4b68c8(), 11U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004865e0U);
  for (const std::size_t offset : {0x04U, 0x08U, 0x0cU, 0x10U, 0x14U}) {
    std::memcpy(&word, object.data() + offset, sizeof(word));
    check(word, 0U);
  }
  check(object[0x18], 0x5aU);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 20U);
  initialize_text_composite_40e3e0(object.data());
  check(global_object_count_4b68c8(), 21U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004865b8U);
  std::memcpy(&word, object.data() + 4, sizeof(word));
  check(word, 0U);
  std::memcpy(&word, object.data() + 8, sizeof(word));
  check(word, 1U);
  std::memcpy(&word, object.data() + 0x0c, sizeof(word));
  check(word, 0x004865e0U);
  for (const std::size_t offset :
       {0x10U, 0x14U, 0x18U, 0x1cU, 0x20U}) {
    std::memcpy(&word, object.data() + offset, sizeof(word));
    check(word, 0U);
  }
  check(object[0x24], 0x5aU);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 40U);
  initialize_text_window_base_40df70(object.data());
  check(global_object_count_4b68c8(), 41U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486480U);
  std::memcpy(&word, object.data() + 0x0c, sizeof(word));
  check(word, 0x004865e0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 30U);
  initialize_text_window_object_40e0b0(object.data());
  check(global_object_count_4b68c8(), 33U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004864a8U);
  std::memcpy(&word, object.data() + 4, sizeof(word));
  check(word, 0U);
  std::memcpy(&word, object.data() + 8, sizeof(word));
  check(word, 1U);
  check(object[0x0c], 0x5aU);
  std::memcpy(&word, object.data() + 0x14, sizeof(word));
  check(word, 0x004864d0U);
  std::memcpy(&word, object.data() + 0x6a8, sizeof(word));
  check(word, 0x00486580U);
  std::memcpy(&word, object.data() + 0x6ac, sizeof(word));
  check(word, 0U);
  check(object[0x6b0], 0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 100U);
  initialize_text_layout_object_472940(object.data());
  check(global_object_count_4b68c8(), 102U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486f90U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 10U);
  initialize_layout_object_472b40(object.data());
  check(global_object_count_4b68c8(), 12U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487090U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 20U);
  initialize_text_composite_472ed0(object.data());
  check(global_object_count_4b68c8(), 21U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487250U);
  std::memcpy(&word, object.data() + 0x0c, sizeof(word));
  check(word, 0x004865e0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 30U);
  initialize_text_layout_object_473060(object.data());
  check(global_object_count_4b68c8(), 32U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487348U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 40U);
  initialize_vtable_object_475600(object.data());
  check(global_object_count_4b68c8(), 40U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487410U);
  std::memcpy(&word, object.data() + 4, sizeof(word));
  check(word, 0U);
  std::memcpy(&word, object.data() + 8, sizeof(word));
  check(word, 1U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 50U);
  initialize_layout_object_475810(object.data());
  check(global_object_count_4b68c8(), 52U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487580U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 52U);
  initialize_layout_object_475750(object.data());
  check(global_object_count_4b68c8(), 54U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487488U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 54U);
  initialize_layout_object_475770(object.data());
  check(global_object_count_4b68c8(), 56U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004874e8U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 60U);
  initialize_text_layout_object_43e410(object.data());
  check(global_object_count_4b68c8(), 62U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486738U);
  std::memcpy(&word, object.data() + 0x50, sizeof(word));
  check(word, 0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 70U);
  initialize_text_layout_object_473030(object.data());
  check(global_object_count_4b68c8(), 72U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004872e8U);
  std::memcpy(&word, object.data() + 0x50, sizeof(word));
  check(word, 0U);
  return 0;
}
