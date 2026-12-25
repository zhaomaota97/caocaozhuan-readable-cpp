#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_module_state.hpp>
#include <caocao/native/window_state.hpp>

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

std::intptr_t __stdcall system_create_dialog_param_a(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept {
  return reinterpret_cast<std::intptr_t>(::CreateDialogParamA(
      static_cast<HINSTANCE>(instance), template_name,
      static_cast<HWND>(parent), static_cast<DLGPROC>(dialog_procedure),
      static_cast<LPARAM>(parameter)));
}

DialogBoxParamAEntry current_entry = &system_dialog_box_param_a;
CreateDialogParamAEntry current_create_entry = &system_create_dialog_param_a;

void* dialog_instance_storage() noexcept {
  return reinterpret_cast<void*>(program_instance_handle());
}

void* dialog_parent_storage() noexcept {
  return reinterpret_cast<void*>(game_window_handle());
}

void store_pointer_field(void* object, std::size_t offset, void* value) noexcept {
  auto storage = static_cast<std::uint8_t*>(object) + offset;
  std::memcpy(storage, &value, sizeof(value));
}

void store_u32_field(void* object, std::size_t offset,
                     std::uint32_t value) noexcept {
  auto storage = static_cast<std::uint8_t*>(object) + offset;
  std::memcpy(storage, &value, sizeof(value));
}

void* load_pointer_field(void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  const auto storage = static_cast<const std::uint8_t*>(object) + offset;
  std::memcpy(&value, storage, sizeof(value));
  return value;
}

std::intptr_t invoke_dialog_entry(
    void* object, void* instance, void* parent, std::uint32_t resource,
    std::uint32_t dialog_procedure) noexcept {
  const auto entry = current_entry;
  if (entry == nullptr) return 0;
  return entry(
      instance,
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(resource)),
      parent,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(dialog_procedure)),
      reinterpret_cast<std::intptr_t>(object));
}

std::intptr_t invoke_dynamic_dialog_entry(
    DialogBoxParamAEntry entry, void* object, std::uint32_t resource,
    void* parent, std::uint32_t dialog_procedure) noexcept {
  if (entry == nullptr) return 0;
  return entry(
      dialog_instance_storage(),
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(
          resource & 0xffffU)),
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

void set_create_dialog_param_a_entry(
    CreateDialogParamAEntry entry) noexcept {
  current_create_entry = entry;
}

CreateDialogParamAEntry create_dialog_param_a_entry() noexcept {
  return current_create_entry;
}

void set_dialog_instance(void* instance) noexcept {
  set_program_instance_handle(
      reinterpret_cast<std::uintptr_t>(instance));
}

void* dialog_instance() noexcept {
  return dialog_instance_storage();
}

void set_dialog_parent(void* parent) noexcept {
  set_game_window_handle(reinterpret_cast<std::uintptr_t>(parent));
}

void* dialog_parent() noexcept {
  return dialog_parent_storage();
}

std::intptr_t __cdecl open_kankyou_dialog() noexcept {
  if (current_entry == nullptr) return 0;
  return current_entry(
      dialog_instance_storage(),
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048b600U)),
      dialog_parent_storage(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x0041baddU)), 0);
}

std::intptr_t __fastcall open_dynamic_dialog(
    void* object, void*, std::uint32_t resource, void* parent) noexcept {
  return invoke_dynamic_dialog_entry(
      current_entry, object, resource, parent, 0x0046d0f8U);
}

std::intptr_t __fastcall open_dialog_default_open_dialog_11a(
    void* object, void*, void* parent) noexcept {
  return open_dynamic_dialog(object, nullptr, 0x011aU, parent);
}

std::intptr_t __fastcall open_dialog_default_open_dialog_f2(
    void* object, void*, void* parent) noexcept {
  return open_dynamic_dialog(object, nullptr, 0x00f2U, parent);
}

std::intptr_t __fastcall open_dialog_main_slot_1(void* object, void*) noexcept {
  return open_dynamic_dialog(
      object, nullptr, 0x014fU, dialog_parent_storage());
}

std::intptr_t __fastcall open_dialog_main_slot_2(void* object, void*) noexcept {
  return open_dynamic_dialog(
      object, nullptr, 0x0117U, dialog_parent_storage());
}

std::intptr_t __fastcall open_dialog_default_create(
    void* object, void*, void* parent, void* field_24) noexcept {
  store_pointer_field(object, 0x24U, field_24);
  return create_dynamic_dialog(
      object, nullptr, 0x0159U, parent);
}

std::intptr_t __fastcall open_dialog_default_open(
    void* object, void*, std::uint32_t mode) noexcept {
  store_u32_field(object, 0x278U, mode);
  if (mode == 0U) {
    return open_dynamic_dialog(
        object, nullptr, 0x0151U, dialog_parent_storage());
  }
  store_u32_field(object, 0x44U, 0x0100000dU);
  return open_dynamic_dialog(
      object, nullptr, 0x0152U, dialog_parent_storage());
}

std::intptr_t __fastcall open_dialog_show_fixed_dialog(
    void* object, void*, void* parent, std::uint32_t field_10,
    std::uint32_t field_14, std::uint32_t resource,
    std::uint32_t field_0c) noexcept {
  store_u32_field(object, 0x0cU, field_0c);
  store_u32_field(object, 0x10U, field_10);
  store_u32_field(object, 0x14U, field_14);
  return open_dynamic_dialog(object, nullptr, resource, parent);
}

std::intptr_t __fastcall open_dialog_main_slot_3(void* object, void*) noexcept {
  return open_dynamic_dialog(
      object, nullptr, 0x014dU, dialog_parent_storage());
}

std::intptr_t __fastcall open_dialog_main_slot_4(
    void* object, void*, void* parent, std::uint32_t selector) noexcept {
  const auto low = selector & 0xffU;
  if (low < 0x44U) {
    static_cast<std::uint8_t*>(object)[0x2024U] =
        static_cast<std::uint8_t>(low);
    return open_dynamic_dialog(
        object, nullptr, 0x011dU, parent);
  }
  return static_cast<std::intptr_t>(static_cast<std::int32_t>(low));
}

std::intptr_t __fastcall open_dialog_default_open_dialog(
    void* object, void*, void* parent, std::uint32_t index,
    std::uint32_t value_28, std::uint32_t value_29) noexcept {
  if (index < 0x68U) {
    store_u32_field(object, 0x24U, index);
    static_cast<std::uint8_t*>(object)[0x28U] =
        static_cast<std::uint8_t>(value_28);
    static_cast<std::uint8_t*>(object)[0x29U] =
        static_cast<std::uint8_t>(value_29);
    return open_dynamic_dialog(
        object, nullptr, 0x00a7U, parent);
  }
  return 0;
}

std::intptr_t __fastcall open_dialog_system_open_item(
    void* object, void*, std::uint32_t field_0c, std::uint32_t field_10,
    void* parent) noexcept {
  store_u32_field(object, 0x0cU, field_0c);
  store_u32_field(object, 0x10U, field_10);
  store_u32_field(object, 0x14U, 0U);
  store_u32_open_dialog(object, 0U);
  const auto created = create_dynamic_dialog(
      object, nullptr, 0x014eU, parent);
  store_pointer_field(
      object, 0x04U,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(created)));
  return created;
}

std::intptr_t __fastcall create_dynamic_dialog(
    void* object, void*, std::uint32_t resource, void* parent) noexcept {
  if (current_create_entry == nullptr) return 0;
  return current_create_entry(
      dialog_instance_storage(),
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(
          resource & 0xffffU)),
      parent,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x0046d0f8U)),
      reinterpret_cast<std::intptr_t>(object));
}

std::intptr_t __fastcall open_configuration_dialog(
    void* object, void*, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x54U, parent);
  return invoke_dialog_entry(
      object, instance, load_pointer_field(object, 0x54U), 0x145U,
      0x0046d00bU);
}

std::intptr_t __fastcall open_alternative_dialog(
    void* object, void*, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x04U, parent);
  return invoke_dialog_entry(
      object, instance, load_pointer_field(object, 0x04U), 0x147U,
      0x0046ce1cU);
}

std::intptr_t __fastcall open_dialog_default_open_dialog_panel(
    void* object, void*, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x50U, parent);
  return invoke_dialog_entry(
      object, instance, load_pointer_field(object, 0x50U), 0x0baU,
      0x0047ae9cU);
}

std::intptr_t __fastcall open_dialog_default_open_high_mode_dialog(
    void* object, void*, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x04U, parent);
  return invoke_dialog_entry(
      object, instance, load_pointer_field(object, 0x04U), 0x149U,
      0x0046cea9U);
}

std::intptr_t __fastcall open_dialog_default_open_primary_dialog(
    void* object, void*, void* instance, void* parent) noexcept {
  store_pointer_field(object, 0x04U, parent);
  return invoke_dialog_entry(
      object, instance, load_pointer_field(object, 0x04U), 0x148U,
      0x0046cf36U);
}

}  // namespace caocao::native
