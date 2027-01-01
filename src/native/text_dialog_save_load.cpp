#include <caocao/native/text_dialog_save_load.hpp>

#include <caocao/native/action_record_stream.hpp>
#include <caocao/native/dialog_flow.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_persistence.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/stage_resource_name.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_window_text.hpp>
#include <caocao/native/state_stream_persistence.hpp>
#include <caocao/native/unit_status_transfer.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kHeaderBytes = 0x23U;
constexpr std::size_t kStateBytes = 0x56DCU;
constexpr std::size_t kSaveSourceBytes = 0x5000U;
constexpr std::size_t kStatusCount = 0x80U;
constexpr std::size_t kActionCount = 0x200U;
constexpr std::uintptr_t kSaveSource = 0x004AF490U;
constexpr std::uintptr_t kStatusObjects = 0x0049CF68U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kActionState = 0x004B0770U;
constexpr std::uintptr_t kWindowState = 0x004B69B8U;
constexpr std::uintptr_t kSceneState = 0x00492F90U;
constexpr std::uintptr_t kConditionState = 0x004B3D08U;
constexpr std::uintptr_t kActionText = 0x004A1128U;
constexpr std::uintptr_t kNotificationText = 0x004B0758U;
constexpr std::uintptr_t kNativeDataBufferPointer = 0x00496F60U;

constexpr char kReadPrompt[] =
    "\xbd\xf8\xb6\xc8No.%2d: %s\xa3\xac\n"
    "\xbf\xc9\xd2\xd4\xb6\xc1\xc8\xa1\xc2\xf0\xa3\xbf";
constexpr char kReadLabel[] = "\xb6\xc1\xc8\xa1";
constexpr char kInvalidProgress[] =
    "\xb2\xbb\xc4\xdc\xca\xb9\xd3\xc3\xd5\xe2\xb8\xf6"
    "\xbd\xf8\xb6\xc8\xa1\xa3";
constexpr char kSavePrompt[] =
    "\xbd\xf8\xb6\xc8No.%2d: %s\xa3\xac\n"
    "\xbf\xc9\xd2\xd4\xb1\xa3\xb4\xe6\xc2\xf0\xa3\xbf";
constexpr char kSaveLabel[] = "\xb1\xa3\xb4\xe6";
constexpr char kSavedNotice[] =
    "\xb1\xa3\xb4\xe6\xcd\xea\xb1\xcf\xa1\xa3";

alignas(8) std::array<std::uint8_t, kStateBytes> data_buffer{};

std::uint8_t* data_buffer_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t**>(kNativeDataBufferPointer);
  }
  return data_buffer.data();
}

void* pointer(std::uintptr_t value) noexcept {
  return reinterpret_cast<void*>(value);
}

template <typename T>
T read_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void __fastcall default_init_handle(void* handle, void*) noexcept {
  (void)clear_first_u32_default_init_holder(handle);
}

int __cdecl default_format_dialog(
    char* output, const char* format, int index,
    const char* text) noexcept {
  return ::wsprintfA(output, format, index, text);
}

std::uint32_t __cdecl default_confirm_dialog(
    void* window, const char* text, const char* prompt,
    std::uint32_t flag) noexcept {
  return confirm_fixed_dialog(
             window, static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(text)),
             static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(prompt)),
             flag)
             ? 1U
             : 0U;
}

void __cdecl default_show_error_dialog(
    void* window, const char* text, std::uint32_t first,
    std::uint32_t second) noexcept {
  show_fixed_dialog(
      window, static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(text)),
      first, second);
}

std::uint32_t __cdecl default_open_file(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  return static_cast<NativeFileHandle*>(handle)
      ->open_file_with_retry(path, mode);
}

std::uint32_t __fastcall default_read_file(
    void* handle, void*, void* buffer, std::uint32_t bytes) noexcept {
  return forward_default_read_file(
      handle, nullptr, static_cast<std::uint32_t>(
                           reinterpret_cast<std::uintptr_t>(buffer)),
      bytes);
}

std::uint32_t __fastcall default_release_file(void* handle, void*) noexcept {
  return release_owned_handle(
      static_cast<std::uint32_t*>(handle));
}

std::uint32_t __fastcall default_close_file(void* handle, void*) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(handle));
}

void __cdecl default_reset_status() noexcept {
  reset_game_status();
}

void* __fastcall default_get_save_source(void*, void*) noexcept {
  return pointer(static_cast<std::uintptr_t>(container_extent_pointer(
      pointer(kSaveSource), 0, 0, 4)));
}

void __cdecl default_copy_bytes(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  copy_bytes(source, destination, bytes);
}

std::uint8_t* __fastcall default_decode_action_state(
    void* record, void*, const std::uint8_t* source) noexcept {
  return decode_serialized_unit_record(
      static_cast<std::uint8_t*>(record), source);
}

std::uint8_t* __fastcall default_decode_config(
    void* config, void*, std::uint8_t* source) noexcept {
  return copy_two_bytes_to_object(config, source);
}

std::uint16_t* __fastcall default_unpack_status(
    void* status, void*, const std::uint16_t* source) noexcept {
  return unpack_unit_status(status, nullptr, source);
}

std::uint8_t* __fastcall default_deserialize_action(
    void* record, void*, const std::uint8_t* source) noexcept {
  return deserialize_action_record(record, nullptr, source);
}

void __cdecl default_update_cursor(std::int32_t cursor) noexcept {
  update_game_window_cursor(cursor);
}

std::uint32_t __fastcall default_load_scene(
    void* scene, void*, const char* path) noexcept {
  return load_scene_persistence(scene, nullptr, path);
}

std::uint32_t __cdecl default_editor_mode() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_destroy_window_state(
    void* object, void*) noexcept {
  return destroy_system_close_audio(object, nullptr);
}

std::uint8_t __fastcall default_read_mode_byte(
    const void* object, void*) noexcept {
  return field_u8_default_unit_is_friendly(object);
}

std::uint32_t __fastcall default_forward_window_mode(
    void* object, void*, std::uint32_t value) noexcept {
  return forward_default_forward_audio(object, nullptr, value);
}

char* __cdecl default_current_directory_path(const char* filename) noexcept {
  return build_current_directory_path(filename);
}

std::uint32_t __cdecl default_create_file(
    void* handle, const char* path) noexcept {
  return static_cast<NativeFileHandle*>(handle)
      ->open_or_create_file(path);
}

void __fastcall default_read_state_stream(
    void* state, void*, void* file) noexcept {
  read_state_stream(state, nullptr, file);
}

std::uint8_t __fastcall default_read_record_byte(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_read_config_first_byte(
    const void* object, void*) noexcept {
  return first_byte(static_cast<const std::uint8_t*>(object));
}

std::uint32_t __fastcall default_read_action_state_value(
    void* object, void*) noexcept {
  return unsigned_byte_half(object);
}

std::uint8_t __fastcall default_read_editor_value(
    const void* object, void*) noexcept {
  return field_u8_default_read_editor_value(object);
}

std::uint8_t __fastcall default_read_regular_value(
    const void* object, void*) noexcept {
  return field_u8_default_class_table_byte(object);
}

std::uint8_t* __fastcall default_encode_unit_record(
    void* record, void*, std::uint8_t* output) noexcept {
  return encode_serialized_unit_record(
      static_cast<const std::uint8_t*>(record), output);
}

std::uint8_t* __fastcall default_encode_config(
    void* config, void*, std::uint8_t* output) noexcept {
  return copy_two_object_bytes(config, output);
}

std::uint16_t* __fastcall default_pack_status(
    const void* status, void*, std::uint16_t* output) noexcept {
  return pack_unit_status(status, nullptr, output);
}

std::uint8_t* __fastcall default_serialize_action(
    const void* record, void*, std::uint8_t* output) noexcept {
  return serialize_action_record(record, nullptr, output);
}

std::uint32_t __fastcall default_save_scene(
    void* scene, void*, const char* path) noexcept {
  return save_scene_persistence(scene, nullptr, path);
}

void __fastcall default_write_state_stream(
    void* state, void*, void* file) noexcept {
  write_state_stream(state, nullptr, file);
}

std::uint32_t __fastcall default_write_file(
    void* file, void*, const void* buffer, std::uint32_t bytes) noexcept {
  return forward_default_write_file(
      file, nullptr,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(buffer)),
      bytes);
}

std::uint32_t __fastcall default_write_file_at(
    void* file, void*, std::int32_t offset, const void* buffer,
    std::uint32_t bytes) noexcept {
  return write_file_at(file, nullptr, offset, buffer, bytes);
}

void* __fastcall default_get_scene_title(void*, void*) noexcept {
  return reinterpret_cast<void*>(pointer_offset_default_get_scene_title(pointer(kSceneState)));
}

std::uint8_t* __cdecl default_data_buffer() noexcept {
  return data_buffer_storage();
}

constexpr TextDialogSaveLoadDependencies kDefaultDependencies = {
    &default_init_handle,
    &default_format_dialog,
    &default_confirm_dialog,
    &default_show_error_dialog,
    &format_stage_resource_name,
    &default_open_file,
    &default_read_file,
    &default_release_file,
    &default_close_file,
    &default_reset_status,
    &default_get_save_source,
    &default_copy_bytes,
    &string_copy,
    &default_decode_action_state,
    &default_decode_config,
    &default_unpack_status,
    &default_deserialize_action,
    &default_update_cursor,
    &default_load_scene,
    &default_editor_mode,
    &default_destroy_window_state,
    &default_read_mode_byte,
    &default_forward_window_mode,
    &render_action_window_text,
    &default_current_directory_path,
    &default_create_file,
    &default_read_state_stream,
    &default_data_buffer,
    &default_read_record_byte,
    &default_read_config_first_byte,
    &default_read_action_state_value,
    &default_read_editor_value,
    &default_read_regular_value,
    &default_encode_unit_record,
    &default_encode_config,
    &default_pack_status,
    &default_serialize_action,
    &default_save_scene,
    &default_write_state_stream,
    &default_write_file_at,
    &default_write_file,
    &default_get_scene_title,
};

TextDialogSaveLoadDependencies dependencies = kDefaultDependencies;

}  // namespace

TextDialogSaveLoadDependencies&
text_dialog_save_load_dependencies() noexcept {
  return dependencies;
}

void reset_text_dialog_save_load_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* text_dialog_save_load_data_buffer() noexcept {
  return data_buffer_storage();
}

void reset_text_dialog_save_load_state() noexcept {
  if (auto* const data = data_buffer_storage(); data != nullptr) {
    std::memset(data, 0, kStateBytes);
  }
  if (!native_image_is_mapped()) dialog_flow_state() = {};
  else {
    dialog_flow_status() = 0;
    dialog_flow_selected_option() = 0;
    dialog_flow_save_marker() = 0;
    dialog_flow_end_marker() = 0;
    dialog_flow_container_result() = 0;
  }
  set_state_flag(0U);
  set_map_resource_selection(0U);
  set_scene_status_mode(0U);
  attract_transition_state() = 0U;
  write_global_byte_set_startup_mode_slot_1(0U);
  write_global_byte_set_startup_mode_slot_2(0U);
  set_menu_reset_values(0U, 0U, 0U);
}

std::uint32_t __fastcall load_text_dialog_progress(
    void* object, void*, std::uint32_t index) noexcept {
  const auto signed_index = static_cast<std::int32_t>(index);
  if (signed_index < 0 || signed_index >= 10) return 0U;

  auto& hooks = dependencies;
  std::array<std::uint8_t, 4> handle{};
  std::array<char, 0x104> path{};
  auto* const data = hooks.data_buffer();
  void* const window = read_value<void*>(object, 0x0CU);
  const auto* const slot_text = static_cast<const char*>(object) + 0x78U +
      static_cast<std::ptrdiff_t>(index) * 0x32U;

  hooks.init_handle(handle.data(), nullptr);
  (void)hooks.format_dialog(
      path.data(), kReadPrompt, signed_index + 1, slot_text);
  if (hooks.confirm_dialog(window, path.data(), kReadLabel, 1U) == 0U) {
    (void)hooks.release_file(handle.data(), nullptr);
    return 0U;
  }

  hooks.format_stage_name(path.data(), index, 0);
  if (hooks.open_file(handle.data(), path.data(), 0U) == 0U) {
    (void)hooks.release_file(handle.data(), nullptr);
    return 0U;
  }
  (void)hooks.read_file(handle.data(), nullptr, data, kHeaderBytes);
  (void)hooks.close_file(handle.data(), nullptr);
  if (data[0] == 0U) {
    (void)hooks.release_file(handle.data(), nullptr);
    return 0U;
  }
  if (data[0] != 5U) {
    hooks.show_error_dialog(window, kInvalidProgress, 0U, 1U);
    (void)hooks.release_file(handle.data(), nullptr);
    return 0U;
  }

  hooks.reset_status();
  (void)hooks.open_file(handle.data(), path.data(), 0U);
  (void)hooks.read_file(handle.data(), nullptr, data, kStateBytes);
  (void)hooks.close_file(handle.data(), nullptr);

  void* const save_source = hooks.get_save_source(pointer(kSaveSource),
                                                   nullptr);
  hooks.copy_bytes(data, save_source, kSaveSourceBytes);
  (void)hooks.copy_string(
      static_cast<char*>(pointer(kActionText)),
      reinterpret_cast<const char*>(data + 5));
  (void)hooks.copy_string(
      static_cast<char*>(pointer(0x004B0758U)),
      reinterpret_cast<const char*>(data + 0x1B));
  (void)hooks.decode_action_state(
      pointer(kActionState), nullptr, data + 0x32);

  auto menu_values = menu_reset_values();
  set_menu_reset_values(menu_values[0], 0xFFFFU, menu_values[2]);
  const std::uint8_t* cursor = data + 0x2DAU;
  cursor = hooks.decode_config(
      pointer(0x004AC63CU), nullptr, const_cast<std::uint8_t*>(cursor));

  auto* status_record = pointer(kStatusObjects);
  for (std::size_t status = 0; status < kStatusCount; ++status) {
    cursor = reinterpret_cast<const std::uint8_t*>(hooks.unpack_status(
        status_record, nullptr,
        reinterpret_cast<const std::uint16_t*>(cursor)));
    status_record = static_cast<std::uint8_t*>(status_record) + 0x40U;
  }

  cursor = data + 0x14DCU;
  for (std::size_t action = 0; action < kActionCount; ++action) {
    cursor = hooks.deserialize_action(
        static_cast<std::uint8_t*>(pointer(kActionRecords)) +
            action * 0x48U,
        nullptr, cursor);
  }

  hooks.update_cursor(0x0E);
  hooks.format_stage_name(path.data(), index, 1);
  (void)hooks.load_scene(pointer(kSceneState), nullptr, path.data());
  set_scene_status_mode(1U);
  dialog_flow_status() = 1;
  attract_transition_state() |= 8U;
  set_state_flag(0U);

  if (hooks.editor_mode() != 0U) {
    hooks.format_stage_name(path.data(), index, 2);
    if (hooks.open_file(handle.data(), path.data(), 2U) == 0U) {
      char* const absolute_path = hooks.current_directory_path(path.data());
      (void)hooks.create_file(handle.data(), absolute_path);
    }
    hooks.read_state_stream(
        fixed_condition_state(), nullptr, handle.data());
    (void)hooks.close_file(handle.data(), nullptr);
    set_state_flag(1U);
    set_map_resource_selection(0xFFU);
  } else {
    (void)hooks.destroy_window_state(pointer(kWindowState), nullptr);
    const auto mode = hooks.read_mode_byte(pointer(kActionState), nullptr);
    (void)hooks.forward_window_mode(
        pointer(kWindowState), nullptr, mode);
    set_map_resource_selection(0xFFU);
    hooks.render_action_text(static_cast<char*>(pointer(kActionText)));
  }

  (void)hooks.release_file(handle.data(), nullptr);
  return 1U;
}

std::uint32_t __fastcall save_text_dialog_progress(
    void* object, void*, std::uint32_t index) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, 4> handle{};
  std::array<char, 0x104> path{};
  auto* const data = hooks.data_buffer();
  void* const window = read_value<void*>(object, 0x0CU);
  const auto slot_offset = 0x78U + index * 0x32U;
  const auto* const slot_text =
      static_cast<const char*>(object) + slot_offset;

  hooks.init_handle(handle.data(), nullptr);
  dialog_flow_selected_option() = index;
  dialog_flow_save_marker() = 0U;
  (void)hooks.format_dialog(
      path.data(), kSavePrompt,
      static_cast<int>(index + 1U), slot_text);
  if (hooks.confirm_dialog(window, path.data(), kSaveLabel, 1U) == 0U) {
    (void)hooks.release_file(handle.data(), nullptr);
    return 0U;
  }

  hooks.update_cursor(0x0E);
  data[0] = 5U;
  data[1] = hooks.read_record_byte(pointer(kActionRecords), nullptr);
  data[2] = hooks.read_config_first_byte(pointer(0x004AC63CU), nullptr);
  data[3] = static_cast<std::uint8_t>(
      hooks.read_action_state_value(pointer(kActionState), nullptr));
  data[4] = data[2] == 3U
      ? hooks.read_editor_value(pointer(kActionState), nullptr)
      : hooks.read_regular_value(pointer(0x004AC63CU), nullptr);

  (void)hooks.copy_string(
      reinterpret_cast<char*>(data + 5U),
      static_cast<const char*>(pointer(kActionText)));
  (void)hooks.copy_string(
      reinterpret_cast<char*>(data + 0x1BU),
      static_cast<const char*>(pointer(kNotificationText)));

  auto* cursor = hooks.encode_unit_record(
      pointer(kActionState), nullptr, data + 0x32U);
  cursor = hooks.encode_config(
      pointer(0x004AC63CU), nullptr, data + 0x2DAU);

  auto* status_record = pointer(kStatusObjects);
  for (std::size_t status = 0; status < kStatusCount; ++status) {
    cursor = reinterpret_cast<std::uint8_t*>(hooks.pack_status(
        status_record, nullptr, reinterpret_cast<std::uint16_t*>(cursor)));
    status_record = static_cast<std::uint8_t*>(status_record) + 0x40U;
  }

  cursor = data + 0x14DCU;
  for (std::size_t action = 0; action < kActionCount; ++action) {
    cursor = hooks.serialize_action(
        static_cast<std::uint8_t*>(pointer(kActionRecords)) +
            action * 0x48U,
        nullptr, cursor);
  }

  hooks.format_stage_name(path.data(), index, 0);
  (void)hooks.open_file(handle.data(), path.data(), 2U);
  const auto payload_bytes = static_cast<std::uint32_t>(cursor - data);
  (void)hooks.write_file(handle.data(), nullptr, data, payload_bytes);
  (void)hooks.close_file(handle.data(), nullptr);

  hooks.update_cursor(0x0E);
  hooks.format_stage_name(path.data(), index, 1);
  (void)hooks.save_scene(
      pointer(kSceneState), nullptr, path.data());

  hooks.format_stage_name(path.data(), index, 2);
  if (hooks.open_file(handle.data(), path.data(), 1U) == 0U) {
    char* const absolute_path = hooks.current_directory_path(path.data());
    (void)hooks.create_file(handle.data(), absolute_path);
  }

  if (hooks.editor_mode() != 0U) {
    hooks.write_state_stream(
        pointer(kConditionState), nullptr, handle.data());
  } else {
    void* const title = hooks.get_scene_title(
        pointer(kSceneState), nullptr);
    (void)hooks.write_file_at(handle.data(), nullptr, 5, title, 0x1EU);
  }

  (void)hooks.close_file(handle.data(), nullptr);
  hooks.update_cursor(0);
  hooks.show_error_dialog(window, kSavedNotice, 0U, 1U);
  (void)hooks.release_file(handle.data(), nullptr);
  return 1U;
}

}  // namespace caocao::native
