#pragma once

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

struct KoeicdaCdAudioDependencies {
  void (__stdcall* get_startup_information)(STARTUPINFOA*) noexcept;
  BOOL (__stdcall* create_process)(
      LPCSTR application_name, LPSTR command_line,
      LPSECURITY_ATTRIBUTES process_attributes,
      LPSECURITY_ATTRIBUTES thread_attributes, BOOL inherit_handles,
      DWORD creation_flags, LPVOID environment,
      LPCSTR current_directory, STARTUPINFOA* startup_information,
      PROCESS_INFORMATION* process_information) noexcept;
  DWORD (__stdcall* wait_for_input_idle)(
      HANDLE process, DWORD timeout) noexcept;
  BOOL (__stdcall* close_handle)(HANDLE object) noexcept;
  HWND (__stdcall* find_window)(
      LPCSTR class_name, LPCSTR window_name) noexcept;
  BOOL (__stdcall* post_message)(
      HWND window, UINT message, WPARAM word_parameter,
      LPARAM long_parameter) noexcept;
};

struct KoeicdaCdAudioSnapshot {
  HWND helper_window = nullptr;
  BOOL helper_launch_enabled = TRUE;
};

KoeicdaCdAudioDependencies& koeicda_cd_audio_dependencies() noexcept;
void reset_koeicda_cd_audio() noexcept;
KoeicdaCdAudioSnapshot koeicda_cd_audio_snapshot() noexcept;
void set_koeicda_cd_audio_state(
    HWND helper_window, BOOL helper_launch_enabled) noexcept;

std::uint32_t __stdcall run_koeicda_dll_main(
    void* instance, std::uint32_t reason, void* reserved) noexcept;
std::uint32_t __cdecl start_mp3_service(
    LPCSTR application_name, LPSTR command_line) noexcept;
HWND __cdecl find_mp3_service_window() noexcept;

// These exports are cdecl. Arguments are accepted exactly as the shipped DLL
// accepts them even where the helper ignores a value.
std::uint32_t __cdecl cdaudio_pause(std::uint32_t unused) noexcept;
std::uint32_t __cdecl cdaudio_play_track(
    std::uint32_t unused_first, std::uint32_t track_number,
    std::uint32_t unused_third) noexcept;
std::uint32_t __cdecl cdaudio_resume(std::uint32_t unused) noexcept;
std::uint32_t __cdecl cdaudio_stop(
    std::uint32_t unused_first, std::uint32_t unused_second) noexcept;
std::uint32_t __cdecl cdaudio_unsupported_export() noexcept;

}  // namespace caocao::native
