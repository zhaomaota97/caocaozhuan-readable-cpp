#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t global_object_count() noexcept;
void set_native_object_count(std::uint32_t value) noexcept;
void decrement_native_object_count() noexcept;

void* initialize_native_object_initialize_text_object(void* object) noexcept;
std::uint32_t lookup_linked_list_value(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept;
void* initialize_text_object(void* object) noexcept;
void* initialize_native_subobject(void* object) noexcept;
void* initialize_native_layout_object(void* object) noexcept;
void* initialize_window_image_object(void* object) noexcept;
void* initialize_text_layout_object_initialize_text_layout(void* object) noexcept;
void* initialize_text_base_object(void* object) noexcept;
void* initialize_text_subobject(void* object) noexcept;
void* initialize_text_composite_construct_text_layout_composite(void* object) noexcept;
void* initialize_control_window(void* object) noexcept;
void* initialize_text_window_base(void* object) noexcept;
void* initialize_text_window_object(void* object) noexcept;
void* initialize_text_layout_object_construct_nested_window(void* object) noexcept;
void* initialize_layout_object_construct_layout_render_composite(void* object) noexcept;
void* initialize_text_composite_default_construct_text(void* object) noexcept;
void* initialize_text_layout_object_initialize(void* object) noexcept;
void* initialize_vtable_object(void* object) noexcept;
void* initialize_layout_object_construct_text_layout_pair_slot_1(void* object) noexcept;
void* initialize_layout_object_construct_text_layout_pair_slot_2(void* object) noexcept;
void* initialize_layout_object_main(void* object) noexcept;
void* initialize_text_layout_object_initialize_text_composite(void* object) noexcept;
void* initialize_text_composite_default_construct_composite(void* object) noexcept;
void* initialize_text_composite_run(void* object) noexcept;
void __fastcall destroy_text_composite(void* object) noexcept;
void* initialize_text_layout_object_default_initialize_text_layout(void* object) noexcept;

void set_differential_native_object_value(std::uint32_t address,
                                          std::uint32_t value) noexcept;

}  // namespace caocao::native
