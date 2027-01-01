#include <caocao/native/koeicda_cd_audio.hpp>

#include <caocao/native/audio_output.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr char kServiceApplication[] = "Mp3SERV.DAT";
constexpr char kServiceClassMixedCase[] = "TTWinampPlayerForm";
constexpr char kServiceClassAlternateCase[] = "TTWinAmpPlayerForm";
constexpr char kServiceTitle[] = "MP3Serv";
constexpr std::uint32_t kPauseTrackMessage = 0x1982U;
constexpr std::uint32_t kPlayTrackMessage = 0x1979U;
constexpr std::uint32_t kResumeTrackMessage = 0x1983U;
constexpr std::uint32_t kStopTrackMessage = 0x1980U;
constexpr DWORD kInfiniteInputIdleWait = 0xffffffffU;
constexpr std::uintptr_t kNativeHelperWindow = 0x10008904U;
constexpr std::uintptr_t kNativeHelperLaunchEnabled = 0x10008030U;

HWND helper_window = nullptr;
BOOL helper_launch_enabled = TRUE;

bool koeicda_image_is_mapped() noexcept {
  return native_image_is_mapped() &&
         ::GetModuleHandleA("Koeicda.dll") != nullptr;
}

HWND& helper_window_storage() noexcept {
  if (koeicda_image_is_mapped()) {
    return *reinterpret_cast<HWND*>(
        koeicda_native_address(kNativeHelperWindow));
  }
  return helper_window;
}

BOOL& helper_launch_enabled_storage() noexcept {
  if (koeicda_image_is_mapped()) {
    return *reinterpret_cast<BOOL*>(
        koeicda_native_address(kNativeHelperLaunchEnabled));
  }
  return helper_launch_enabled;
}

void __stdcall system_get_startup_information(
    STARTUPINFOA* information) noexcept {
  ::GetStartupInfoA(information);
}

BOOL __stdcall system_create_process(
    LPCSTR application_name, LPSTR command_line,
    LPSECURITY_ATTRIBUTES process_attributes,
    LPSECURITY_ATTRIBUTES thread_attributes, BOOL inherit_handles,
    DWORD creation_flags, LPVOID environment,
    LPCSTR current_directory, STARTUPINFOA* startup_information,
    PROCESS_INFORMATION* process_information) noexcept {
  return ::CreateProcessA(
      application_name, command_line, process_attributes, thread_attributes,
      inherit_handles, creation_flags, environment, current_directory,
      startup_information, process_information);
}

DWORD __stdcall system_wait_for_input_idle(
    HANDLE process, DWORD timeout) noexcept {
  return ::WaitForInputIdle(process, timeout);
}

BOOL __stdcall system_close_handle(HANDLE object) noexcept {
  return ::CloseHandle(object);
}

HWND __stdcall system_find_window(
    LPCSTR class_name, LPCSTR window_name) noexcept {
  return ::FindWindowA(class_name, window_name);
}

BOOL __stdcall system_post_message(
    HWND window, UINT message, WPARAM word_parameter,
    LPARAM long_parameter) noexcept {
  return ::PostMessageA(window, message, word_parameter, long_parameter);
}

const KoeicdaCdAudioDependencies kDefaultDependencies = {
    &system_get_startup_information,
    &system_create_process,
    &system_wait_for_input_idle,
    &system_close_handle,
    &system_find_window,
    &system_post_message,
};

KoeicdaCdAudioDependencies dependencies = kDefaultDependencies;

bool post_helper_command(
    std::uint32_t message, std::uint32_t word_parameter) noexcept {
  const HWND window = find_mp3_service_window();
  if (window != nullptr) {
    (void)dependencies.post_message(
        window, message, static_cast<WPARAM>(word_parameter), 0);
  }
  return true;
}

}  // namespace

KoeicdaCdAudioDependencies& koeicda_cd_audio_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_cd_audio() noexcept {
  dependencies = kDefaultDependencies;
  if (!koeicda_image_is_mapped()) {
    helper_window = nullptr;
    helper_launch_enabled = TRUE;
  }
}

KoeicdaCdAudioSnapshot koeicda_cd_audio_snapshot() noexcept {
  return {helper_window_storage(), helper_launch_enabled_storage()};
}

void set_koeicda_cd_audio_state(
    HWND window, BOOL launch_enabled) noexcept {
  helper_window_storage() = window;
  helper_launch_enabled_storage() = launch_enabled;
}

std::uint32_t __stdcall run_koeicda_dll_main(
    void*, std::uint32_t, void*) noexcept {
  return 1U;
}

std::uint32_t __cdecl start_mp3_service(
    LPCSTR application_name, LPSTR command_line) noexcept {
  record_audio_request({AudioRequestKind::music_helper,
                        AudioRequestAction::launch, application_name, 0, 0,
                        0});
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "mp3-service-start application=%s muted=%d\n",
                 application_name != nullptr ? application_name : "(null)",
                 is_audio_output_muted() ? 1 : 0);
    std::fflush(stderr);
  }
  if (is_audio_output_muted()) return 0U;

  STARTUPINFOA startup_information{};
  PROCESS_INFORMATION process_information{};
  dependencies.get_startup_information(&startup_information);
  startup_information.wShowWindow = 0;

  if (dependencies.create_process(
          application_name, command_line, nullptr, nullptr, FALSE, 0U,
          nullptr, nullptr, &startup_information,
          &process_information) == FALSE) {
    return 0U;
  }

  (void)dependencies.wait_for_input_idle(
      process_information.hProcess, kInfiniteInputIdleWait);
  (void)dependencies.close_handle(process_information.hThread);
  (void)dependencies.close_handle(process_information.hProcess);
  return 1U;
}

HWND __cdecl find_mp3_service_window() noexcept {
  record_audio_request({AudioRequestKind::music_helper,
                        AudioRequestAction::query, kServiceTitle, 0, 0, 0});
  auto& cached_window = helper_window_storage();
  auto& launch_enabled = helper_launch_enabled_storage();
  if (cached_window != nullptr) return cached_window;

  cached_window = dependencies.find_window(
      kServiceClassMixedCase, kServiceTitle);
  if (cached_window != nullptr) return cached_window;

  // Muted background runs must not start the original music helper. It is a
  // separate process, so suppressing this host's WAV playback is not enough.
  if (is_audio_output_muted()) return nullptr;

  if (launch_enabled != FALSE &&
      start_mp3_service(kServiceApplication, nullptr) != 0U) {
    launch_enabled = FALSE;
    cached_window = dependencies.find_window(
        kServiceClassAlternateCase, kServiceTitle);
    return cached_window;
  }

  launch_enabled = FALSE;
  return nullptr;
}

std::uint32_t __cdecl cdaudio_pause(std::uint32_t) noexcept {
  record_audio_request({AudioRequestKind::music_helper,
                        AudioRequestAction::pause, kServiceTitle,
                        static_cast<std::int32_t>(kPauseTrackMessage), 0, 0});
  (void)post_helper_command(kPauseTrackMessage, 0U);
  return 1U;
}

std::uint32_t __cdecl cdaudio_play_track(
    std::uint32_t, std::uint32_t track_number, std::uint32_t) noexcept {
  record_audio_request({AudioRequestKind::music_helper,
                        AudioRequestAction::play, kServiceTitle,
                        static_cast<std::int32_t>(track_number),
                        kPlayTrackMessage, 0});
  if (is_audio_output_muted()) {
    // Stop a helper left behind by an earlier run, but never post a play
    // command or launch a new helper while muted.
    (void)post_helper_command(kStopTrackMessage, 0U);
    return 1U;
  }
  (void)post_helper_command(kPlayTrackMessage, track_number);
  return 1U;
}

std::uint32_t __cdecl cdaudio_resume(std::uint32_t) noexcept {
  record_audio_request({AudioRequestKind::music_helper,
                        AudioRequestAction::resume, kServiceTitle,
                        static_cast<std::int32_t>(kResumeTrackMessage), 0, 0});
  if (is_audio_output_muted()) {
    (void)post_helper_command(kStopTrackMessage, 0U);
    return 1U;
  }
  (void)post_helper_command(kResumeTrackMessage, 0U);
  return 1U;
}

std::uint32_t __cdecl cdaudio_stop(std::uint32_t, std::uint32_t) noexcept {
  record_audio_request({AudioRequestKind::music_helper,
                        AudioRequestAction::stop, kServiceTitle,
                        static_cast<std::int32_t>(kStopTrackMessage), 0, 0});
  (void)post_helper_command(kStopTrackMessage, 0U);
  return 1U;
}

std::uint32_t __cdecl cdaudio_unsupported_export() noexcept {
  return 1U;
}

}  // namespace caocao::native
