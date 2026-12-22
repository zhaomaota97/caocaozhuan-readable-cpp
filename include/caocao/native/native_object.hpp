#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t global_object_count() noexcept;
void set_native_object_count(std::uint32_t value) noexcept;
void decrement_native_object_count() noexcept;

void* initialize_native_object_462765(void* object) noexcept;
std::uint32_t lookup_linked_list_value(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept;
void* initialize_text_object_40e290(void* object) noexcept;
void* initialize_native_subobject(void* object) noexcept;
void* initialize_native_layout_object(void* object) noexcept;
void* initialize_window_image_object(void* object) noexcept;
void* initialize_text_layout_object_40e250(void* object) noexcept;
void* initialize_text_base_object(void* object) noexcept;
void* initialize_text_subobject(void* object) noexcept;
void* initialize_text_composite_40e3e0(void* object) noexcept;
void* initialize_control_window(void* object) noexcept;
void* initialize_text_window_base(void* object) noexcept;
void* initialize_text_window_object(void* object) noexcept;
void* initialize_text_layout_object_472940(void* object) noexcept;
void* initialize_layout_object_472b40(void* object) noexcept;
void* initialize_text_composite_472ed0(void* object) noexcept;
void* initialize_text_layout_object_473060(void* object) noexcept;
void* initialize_vtable_object(void* object) noexcept;
void* initialize_layout_object_475750(void* object) noexcept;
void* initialize_layout_object_475770(void* object) noexcept;
void* initialize_layout_object_475810(void* object) noexcept;
void* initialize_text_layout_object_43e410(void* object) noexcept;
void* initialize_text_composite_43e340(void* object) noexcept;
void* initialize_text_composite_5f6b0(void* object) noexcept;
void __fastcall destroy_text_composite(void* object) noexcept;
void* initialize_text_layout_object_473030(void* object) noexcept;

void set_differential_native_object_value(std::uint32_t address,
                                          std::uint32_t value) noexcept;

}  // namespace caocao::native
