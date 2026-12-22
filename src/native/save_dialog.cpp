#include <caocao/native/save_dialog.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSaveBusyObject4b6930 = 0x004B6930U;
constexpr std::uint32_t kSaveDialogVtable486640 = 0x00486640U;

std::uint32_t __fastcall default_busy(
    const void* object, void*) noexcept {
  return byte_nonzero_default_busy(object);
}

void __fastcall default_construct(void* object) noexcept {
  (void)initialize_save_dialog_object(object, nullptr);
}

std::intptr_t __fastcall default_open(
    void* object, void*, std::uint32_t mode) noexcept {
  return open_dialog_default_open(object, nullptr, mode);
}

void __fastcall default_destroy(void* object) noexcept {
  destroy_window_control_subobject(object);
}

constexpr SaveDialogDependencies kDefaultDependencies = {
    &default_busy,
    &default_construct,
    &default_open,
    &default_destroy,
};

SaveDialogDependencies dependencies = kDefaultDependencies;

}  // namespace

SaveDialogDependencies& save_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_save_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall initialize_save_dialog_object(
    void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
  (void)initialize_native_layout(
      static_cast<std::uint8_t*>(object) + 0x0CU, nullptr);
  const auto vtable = kSaveDialogVtable486640;
  std::memcpy(object, &vtable, sizeof(vtable));
  return object;
}

namespace {

std::uint32_t run_state_dialog(std::uint32_t mode) noexcept {
  auto& access = save_dialog_dependencies();
  const auto* const busy_object =
      reinterpret_cast<const void*>(kSaveBusyObject4b6930);
  if (access.busy(busy_object, nullptr) != 0U) return 0U;

  std::array<std::uint8_t, 0x280> object{};
  access.construct_save_dialog_dependencies(object.data());
  const auto result = access.open_save_dialog_dependencies(object.data(), nullptr, mode);
  std::uint32_t saved = 0U;
  if (result >= 0 && result < 10) saved = 1U;
  access.destroy_save_dialog_dependencies(object.data());
  return saved;
}

}  // namespace

std::uint32_t __cdecl save_state_dialog() noexcept {
  return run_state_dialog(1U);
}

std::uint32_t __cdecl load_state_dialog() noexcept {
  return run_state_dialog(0U);
}

}  // namespace caocao::native
