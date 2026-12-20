#include <caocao/native/fixed_dialog.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/native_object.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {

void __cdecl show_fixed_dialog_474b78(
    void* parent, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  std::array<std::uint32_t, 6> receiver;
  (void)initialize_vtable_object_475600(receiver.data());
  (void)open_dialog_46f982(
      receiver.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(field_10)), parent,
      field_10, field_14, 0x0153U, field_0c);
}

}  // namespace caocao::native
