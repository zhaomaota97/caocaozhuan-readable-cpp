#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaMessageBoxLoadLibraryEntry =
    std::uintptr_t(__stdcall*)(const char*) noexcept;
using KoeicdaMessageBoxGetProcAddressEntry =
    std::uintptr_t(__stdcall*)(std::uintptr_t, const char*) noexcept;
using KoeicdaMessageBoxGetActiveWindowDispatch =
    std::uintptr_t(__stdcall*)(std::uintptr_t) noexcept;
using KoeicdaMessageBoxGetLastActivePopupDispatch =
    std::uintptr_t(__stdcall*)(std::uintptr_t, std::uintptr_t) noexcept;
using KoeicdaMessageBoxGetWindowStationDispatch =
    std::uintptr_t(__stdcall*)(std::uintptr_t) noexcept;
using KoeicdaMessageBoxGetUserObjectInformationDispatch =
    int(__stdcall*)(std::uintptr_t, std::uintptr_t, int, void*,
                    std::uint32_t, std::uint32_t*) noexcept;
using KoeicdaMessageBoxDispatch = std::int32_t(__stdcall*)(
    std::uintptr_t, std::uintptr_t, const char*, const char*,
    std::uint32_t) noexcept;

struct KoeicdaMessageBoxDependencies {
  KoeicdaMessageBoxLoadLibraryEntry load_library;
  KoeicdaMessageBoxGetProcAddressEntry get_proc_address;
  KoeicdaMessageBoxGetActiveWindowDispatch get_active_window;
  KoeicdaMessageBoxGetLastActivePopupDispatch get_last_active_popup;
  KoeicdaMessageBoxGetWindowStationDispatch get_process_window_station;
  KoeicdaMessageBoxGetUserObjectInformationDispatch
      get_user_object_information;
  KoeicdaMessageBoxDispatch message_box;
  std::uintptr_t* cached_message_box;
  std::uintptr_t* cached_get_active_window;
  std::uintptr_t* cached_get_last_active_popup;
  std::uintptr_t* cached_get_process_window_station;
  std::uintptr_t* cached_get_user_object_information;
};

KoeicdaMessageBoxDependencies& koeicda_message_box_dependencies() noexcept;
void reset_koeicda_message_box_dependencies() noexcept;

// Native entry 0x10004497. Lazily resolve the user32 message-box procedures,
// inspect the process window station when the native heap-mode marker is two,
// add the native service-notification flag for invisible stations while
// preserving the caller's other message-box bits, and otherwise select the
// active popup owner.
std::int32_t __cdecl show_koeicda_crt_message_box(
    const char* text, const char* caption, std::uint32_t type,
    std::uint32_t heap_type, std::uint32_t version) noexcept;

}  // namespace caocao::native
