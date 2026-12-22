#pragma once

#include <cstdint>

namespace caocao::native {

using TextDialogSaveLoadMethodEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using TextDialogSaveLoadMethodValueEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using TextDialogSaveLoadNoArgEntry = void (__cdecl*)() noexcept;
using TextDialogSaveLoadInitHandleEntry = void (__fastcall*)(
    void* handle, void* unused_edx) noexcept;
using TextDialogSaveLoadFormatEntry = int (__cdecl*)(
    char* output, const char* format, int index, const char* text) noexcept;
using TextDialogSaveLoadConfirmEntry = std::uint32_t (__cdecl*)(
    void* window, const char* text, const char* prompt,
    std::uint32_t flag) noexcept;
using TextDialogSaveLoadErrorEntry = void (__cdecl*)(
    void* window, const char* text, std::uint32_t first,
    std::uint32_t second) noexcept;
using TextDialogSaveLoadStageNameEntry = void (__cdecl*)(
    char* output, std::uint32_t stage, std::int32_t kind) noexcept;
using TextDialogSaveLoadOpenEntry = std::uint32_t (__cdecl*)(
    void* handle, const char* path, std::uint16_t mode) noexcept;
using TextDialogSaveLoadReadEntry = std::uint32_t (__fastcall*)(
    void* handle, void* unused_edx, void* buffer,
    std::uint32_t bytes) noexcept;
using TextDialogSaveLoadWriteEntry = std::uint32_t (__fastcall*)(
    void* handle, void* unused_edx, const void* buffer,
    std::uint32_t bytes) noexcept;
using TextDialogSaveLoadCloseEntry = std::uint32_t (__fastcall*)(
    void* handle, void* unused_edx) noexcept;
using TextDialogSaveLoadSourceEntry = void* (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using TextDialogSaveLoadCopyEntry = void (__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using TextDialogSaveLoadStringCopyEntry = char* (__cdecl*)(
    char* destination, const char* source) noexcept;
using TextDialogSaveLoadDecodeActionEntry = std::uint8_t* (__fastcall*)(
    void* record, void* unused_edx, const std::uint8_t* source) noexcept;
using TextDialogSaveLoadDecodeConfigEntry = std::uint8_t* (__fastcall*)(
    void* config, void* unused_edx, std::uint8_t* source) noexcept;
using TextDialogSaveLoadUnpackEntry = std::uint16_t* (__fastcall*)(
    void* status, void* unused_edx, const std::uint16_t* source) noexcept;
using TextDialogSaveLoadDeserializeEntry = std::uint8_t* (__fastcall*)(
    void* record, void* unused_edx, const std::uint8_t* source) noexcept;
using TextDialogSaveLoadCursorEntry = void (__cdecl*)(
    std::int32_t cursor) noexcept;
using TextDialogSaveLoadSceneEntry = std::uint32_t (__fastcall*)(
    void* scene, void* unused_edx, const char* path) noexcept;
using TextDialogSaveLoadEditorEntry = std::uint32_t (__cdecl*)() noexcept;
using TextDialogSaveLoadByteEntry = std::uint8_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using TextDialogSaveLoadTextEntry = void (__cdecl*)(char* text) noexcept;
using TextDialogSaveLoadPathEntry = char* (__cdecl*)(
    const char* filename) noexcept;
using TextDialogSaveLoadCreateEntry = std::uint32_t (__cdecl*)(
    void* handle, const char* path) noexcept;
using TextDialogSaveLoadStateStreamEntry = void (__fastcall*)(
    void* state, void* unused_edx, void* file) noexcept;
using TextDialogSaveLoadEncodeUnitEntry = std::uint8_t* (__fastcall*)(
    void* record, void* unused_edx, std::uint8_t* output) noexcept;
using TextDialogSaveLoadEncodeConfigEntry = std::uint8_t* (__fastcall*)(
    void* config, void* unused_edx, std::uint8_t* output) noexcept;
using TextDialogSaveLoadPackStatusEntry = std::uint16_t* (__fastcall*)(
    const void* status, void* unused_edx, std::uint16_t* output) noexcept;
using TextDialogSaveLoadSerializeActionEntry = std::uint8_t* (__fastcall*)(
    const void* record, void* unused_edx, std::uint8_t* output) noexcept;
using TextDialogSaveLoadSceneSaveEntry = std::uint32_t (__fastcall*)(
    void* scene, void* unused_edx, const char* path) noexcept;
using TextDialogSaveLoadSeekWriteEntry = std::uint32_t (__fastcall*)(
    void* file, void* unused_edx, std::int32_t offset,
    const void* buffer, std::uint32_t bytes) noexcept;
using TextDialogSaveLoadDataBufferEntry = std::uint8_t* (__cdecl*)() noexcept;

struct TextDialogSaveLoadDependencies {
  TextDialogSaveLoadInitHandleEntry init_handle;
  TextDialogSaveLoadFormatEntry format_dialog;
  TextDialogSaveLoadConfirmEntry confirm_dialog;
  TextDialogSaveLoadErrorEntry show_error_dialog;
  TextDialogSaveLoadStageNameEntry format_stage_name;
  TextDialogSaveLoadOpenEntry open_file;
  TextDialogSaveLoadReadEntry read_file;
  TextDialogSaveLoadCloseEntry release_file;
  TextDialogSaveLoadCloseEntry close_file;
  TextDialogSaveLoadNoArgEntry reset_status;
  TextDialogSaveLoadSourceEntry get_save_source;
  TextDialogSaveLoadCopyEntry copy_bytes;
  TextDialogSaveLoadStringCopyEntry copy_string;
  TextDialogSaveLoadDecodeActionEntry decode_action_state;
  TextDialogSaveLoadDecodeConfigEntry decode_config;
  TextDialogSaveLoadUnpackEntry unpack_status;
  TextDialogSaveLoadDeserializeEntry deserialize_action;
  TextDialogSaveLoadCursorEntry update_cursor;
  TextDialogSaveLoadSceneEntry load_scene;
  TextDialogSaveLoadEditorEntry editor_mode;
  TextDialogSaveLoadMethodEntry destroy_window_state;
  TextDialogSaveLoadByteEntry read_mode_byte;
  TextDialogSaveLoadMethodValueEntry forward_window_mode;
  TextDialogSaveLoadTextEntry render_action_text;
  TextDialogSaveLoadPathEntry current_directory_path;
  TextDialogSaveLoadCreateEntry create_file;
  TextDialogSaveLoadStateStreamEntry read_state_stream;
  TextDialogSaveLoadDataBufferEntry data_buffer;
  TextDialogSaveLoadByteEntry read_record_byte;
  TextDialogSaveLoadByteEntry read_config_first_byte;
  TextDialogSaveLoadMethodEntry read_action_state_value;
  TextDialogSaveLoadByteEntry read_editor_value;
  TextDialogSaveLoadByteEntry read_regular_value;
  TextDialogSaveLoadEncodeUnitEntry encode_unit_record;
  TextDialogSaveLoadEncodeConfigEntry encode_config;
  TextDialogSaveLoadPackStatusEntry pack_status;
  TextDialogSaveLoadSerializeActionEntry serialize_action;
  TextDialogSaveLoadSceneSaveEntry save_scene;
  TextDialogSaveLoadStateStreamEntry write_state_stream;
  TextDialogSaveLoadSeekWriteEntry write_file_at;
  TextDialogSaveLoadWriteEntry write_file;
  TextDialogSaveLoadSourceEntry get_scene_title;
};

TextDialogSaveLoadDependencies&
text_dialog_save_load_dependencies() noexcept;
void reset_text_dialog_save_load_dependencies() noexcept;
std::uint8_t* text_dialog_save_load_data_buffer_496f60() noexcept;
void reset_text_dialog_save_load_state() noexcept;

// Native function 0x0041AD06. Validate a zero-based slot in 0..9, ask whether
// to load it, read the 0x23-byte header, then reload 0x56DC bytes of native
// state. Restore action text, mode, configuration, 0x80 status records, 0x200
// action records, scene data and editor/startup state in the exact native order.
std::uint32_t __fastcall load_text_dialog_progress_41ad06(
    void* object, void* unused_edx, std::uint32_t index) noexcept;

// Native function 0x0041B16A. Ask to overwrite the supplied zero-based slot,
// serialize the exact 0x54DC-byte progress payload, write the scene and either
// the editor stream or the 30-byte scene trailer, then present the native
// completion notice. The shipped save path accepts any 32-bit slot value.
std::uint32_t __fastcall save_text_dialog_progress_41b16a(
    void* object, void* unused_edx, std::uint32_t index) noexcept;

}  // namespace caocao::native
