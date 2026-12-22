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
            initialize_native_object_initialize_text_object(object.data())) ==
            reinterpret_cast<std::uintptr_t>(object.data()), 1U);
  check(global_object_count(), 0U);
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
  check(lookup_linked_list_value(&first, 0x1111, &output), 1U);
  check(output, 0xaaaa5555U);
  check(lookup_linked_list_value(&first, 0x2222, &output), 1U);
  check(output, 0x5555aaaaU);
  output = 0xdeadbeef;
  check(lookup_linked_list_value(&first, 0x3333, &output), 0U);
  check(output, 0xdeadbeefU);

  set_differential_native_object_value(0x004b68c8U, 7U);
  initialize_text_object(object.data());
  check(global_object_count(), 8U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486580U);

  set_differential_native_object_value(0x004b68c8U, 5U);
  initialize_native_subobject(object.data());
  check(global_object_count(), 6U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486f78U);

  set_differential_native_object_value(0x004b68c8U, 0xffffffffU);
  initialize_native_layout_object(object.data());
  check(global_object_count(), 1U);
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
  initialize_text_layout_object_initialize_text_layout(object.data());
  check(global_object_count(), 102U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486528U);
  std::memcpy(&word, object.data() + 0x2c, sizeof(word));
  check(word, 0x01000013U);
  std::memcpy(&word, object.data() + 0x34, sizeof(word));
  check(word, 0x0100001eU);

  initialize_text_base_object(object.data());
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004864d0U);
  check(global_object_count(), 104U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 10U);
  initialize_text_subobject(object.data());
  check(global_object_count(), 11U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004865e0U);
  for (const std::size_t offset : {0x04U, 0x08U, 0x0cU, 0x10U, 0x14U}) {
    std::memcpy(&word, object.data() + offset, sizeof(word));
    check(word, 0U);
  }
  check(object[0x18], 0x5aU);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 20U);
  initialize_text_composite_construct_text_layout_composite(object.data());
  check(global_object_count(), 21U);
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
  initialize_text_window_base(object.data());
  check(global_object_count(), 41U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486480U);
  std::memcpy(&word, object.data() + 0x0c, sizeof(word));
  check(word, 0x004865e0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 30U);
  initialize_text_window_object(object.data());
  check(global_object_count(), 33U);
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
  initialize_text_layout_object_construct_nested_window(object.data());
  check(global_object_count(), 102U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486f90U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 10U);
  initialize_layout_object_construct_layout_render_composite(object.data());
  check(global_object_count(), 12U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487090U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 20U);
  initialize_text_composite_default_construct_text(object.data());
  check(global_object_count(), 21U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487250U);
  std::memcpy(&word, object.data() + 0x0c, sizeof(word));
  check(word, 0x004865e0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 30U);
  initialize_text_layout_object_initialize(object.data());
  check(global_object_count(), 32U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487348U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 40U);
  initialize_vtable_object(object.data());
  check(global_object_count(), 40U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487410U);
  std::memcpy(&word, object.data() + 4, sizeof(word));
  check(word, 0U);
  std::memcpy(&word, object.data() + 8, sizeof(word));
  check(word, 1U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 50U);
  initialize_layout_object_main(object.data());
  check(global_object_count(), 52U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487580U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 52U);
  initialize_layout_object_construct_text_layout_pair_slot_1(object.data());
  check(global_object_count(), 54U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00487488U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 54U);
  initialize_layout_object_construct_text_layout_pair_slot_2(object.data());
  check(global_object_count(), 56U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004874e8U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 60U);
  initialize_text_layout_object_initialize_text_composite(object.data());
  check(global_object_count(), 62U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x00486738U);
  std::memcpy(&word, object.data() + 0x50, sizeof(word));
  check(word, 0U);

  object.fill(0x5aU);
  set_differential_native_object_value(0x004b68c8U, 70U);
  initialize_text_layout_object_default_initialize_text_layout(object.data());
  check(global_object_count(), 72U);
  std::memcpy(&word, object.data(), sizeof(word));
  check(word, 0x004872e8U);
  std::memcpy(&word, object.data() + 0x50, sizeof(word));
  check(word, 0U);
  return 0;
}
