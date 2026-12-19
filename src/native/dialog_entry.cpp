#include <caocao/native/dialog_entry.hpp>

#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

std::intptr_t __stdcall system_dialog_box_param_a(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept {
  return ::DialogBoxParamA(
      static_cast<HINSTANCE>(instance), template_name,
      static_cast<HWND>(parent), static_cast<DLGPROC>(dialog_procedure),
      static_cast<LPARAM>(parameter));
}

DialogBoxParamAEntry current_entry = &system_dialog_box_param_a;

void store_pointer_field(void* object, std::size_t offset, void* value) noexcept {
  auto storage = static_cast<std::uint8_t*>(object) + offset;
  std::memcpy(storage, &value, sizeof(value));
}

void invoke_dialog_entry(
    void* object, void* instance, void* parent, std::uint32_t resource,
    std::uint32_t dialog_procedure) noexcept {
  const auto entry = current_entry;
  if (entry == nullptr) return;
  (void)entry(
      instance,
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(resource)),
      parent,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(dialog_procedure)),
      reinterpret_cast<std::intptr_t>(object));
}

}  // namespace

void set_dialog_box_param_a_entry(DialogBoxParamAEntry entry) noexcept {
  current_entry = entry;
}

DialogBoxParamAEntry dialog_box_param_a_entry() noexcept {
  return current_entry;
}

void open_configuration_dialog_4680b2(
    void* object, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x54U, parent);
  invoke_dialog_entry(object, instance, parent, 0x145U, 0x0046d00bU);
}

void open_alternative_dialog_46a9cd(
    void* object, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x04U, parent);
  invoke_dialog_entry(object, instance, parent, 0x147U, 0x0046ce1cU);
}

}  // namespace caocao::native
