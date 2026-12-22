#pragma once

#include <cstdint>

namespace caocao::native {

using DialogBoxParamAEntry = std::intptr_t (__stdcall*)(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept;
using CreateDialogParamAEntry = std::intptr_t (__stdcall*)(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept;

void set_dialog_box_param_a_entry(DialogBoxParamAEntry entry) noexcept;
DialogBoxParamAEntry dialog_box_param_a_entry() noexcept;
void set_create_dialog_param_a_entry(CreateDialogParamAEntry entry) noexcept;
CreateDialogParamAEntry create_dialog_param_a_entry() noexcept;
void set_dialog_instance(void* instance) noexcept;
void* dialog_instance() noexcept;
void set_dialog_parent(void* parent) noexcept;
void* dialog_parent() noexcept;
std::intptr_t __cdecl open_kankyou_dialog() noexcept;
std::intptr_t __fastcall open_dynamic_dialog(
    void* object, void*, std::uint32_t resource, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_default_open_dialog_11a(
    void* object, void*, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_default_open_dialog_f2(
    void* object, void*, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_main_slot_1(void* object, void*) noexcept;
std::intptr_t __fastcall open_dialog_main_slot_2(void* object, void*) noexcept;
std::intptr_t __fastcall open_dialog_default_create(
    void* object, void*, void* parent, void* field_24) noexcept;
std::intptr_t __fastcall open_dialog_default_open(
    void* object, void*, std::uint32_t mode) noexcept;
std::intptr_t __fastcall open_dialog_show_fixed_dialog(
    void* object, void*, void* parent, std::uint32_t field_10,
    std::uint32_t field_14, std::uint32_t resource,
    std::uint32_t field_0c) noexcept;
std::intptr_t __fastcall open_dialog_main_slot_3(void* object, void*) noexcept;
std::intptr_t __fastcall open_dialog_main_slot_4(
    void* object, void*, void* parent, std::uint32_t selector) noexcept;
std::intptr_t __fastcall open_dialog_default_open_dialog(
    void* object, void*, void* parent, std::uint32_t index,
    std::uint32_t value_28, std::uint32_t value_29) noexcept;
std::intptr_t __fastcall open_dialog_system_open_item(
    void* object, void*, std::uint32_t field_0c, std::uint32_t field_10,
    void* parent) noexcept;
std::intptr_t __fastcall create_dynamic_dialog(
    void* object, void*, std::uint32_t resource, void* parent) noexcept;
std::intptr_t __fastcall open_configuration_dialog(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_alternative_dialog(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_default_open_dialog_panel(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_default_open_high_mode_dialog(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_default_open_primary_dialog(
    void* object, void*, void* instance, void* parent) noexcept;

}  // namespace caocao::native
