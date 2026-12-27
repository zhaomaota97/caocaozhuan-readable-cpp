#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

int main() {
  std::array<std::uint8_t, sizeof(void*)> object{};
  std::array<std::uint8_t, sizeof(void*)> vtable{};
  const auto method = reinterpret_cast<std::uintptr_t>(
      &caocao::native::finalize_dialog_message_vtable);
  std::memcpy(vtable.data(), &method, sizeof(method));
  const auto table = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &table, sizeof(table));

  const auto result = caocao::native::dispatch_vtable_u32x3_return_at(
      object.data(), 0U, 0x01020304U, 0x05060708U, 0x090a0b0cU);
  return result == 0U ? 0 : 1;
}
