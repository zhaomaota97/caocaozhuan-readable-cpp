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
std::intptr_t __cdecl open_kankyou_dialog_41bf43() noexcept;
std::intptr_t __fastcall open_dynamic_dialog_46d098(
    void* object, void*, std::uint32_t resource, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46eafc(
    void* object, void*, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46eba9(
    void* object, void*, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46ee76(void* object, void*) noexcept;
std::intptr_t __fastcall open_dialog_45bc05(void* object, void*) noexcept;
std::intptr_t __fastcall open_dialog_46d3d2(
    void* object, void*, void* parent, void* field_24) noexcept;
std::intptr_t __fastcall open_dialog_46efdc(
    void* object, void*, std::uint32_t mode) noexcept;
std::intptr_t __fastcall open_dialog_46f982(
    void* object, void*, void* parent, std::uint32_t field_10,
    std::uint32_t field_14, std::uint32_t resource,
    std::uint32_t field_0c) noexcept;
std::intptr_t __fastcall open_dialog_471080(void* object, void*) noexcept;
std::intptr_t __fastcall open_dialog_47008d(
    void* object, void*, void* parent, std::uint32_t selector) noexcept;
std::intptr_t __fastcall open_dialog_4700c4(
    void* object, void*, void* parent, std::uint32_t index,
    std::uint32_t value_28, std::uint32_t value_29) noexcept;
std::intptr_t __fastcall open_dialog_4701fb(
    void* object, void*, std::uint32_t field_0c, std::uint32_t field_10,
    void* parent) noexcept;
std::intptr_t __fastcall create_dynamic_dialog_46d0c8(
    void* object, void*, std::uint32_t resource, void* parent) noexcept;
std::intptr_t __fastcall open_configuration_dialog_4680b2(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_alternative_dialog_46a9cd(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_479f5f(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46b799(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46c030(
    void* object, void*, void* instance, void* parent) noexcept;

}  // namespace caocao::native
