#define _CRT_SECURE_NO_WARNINGS 1

#include <caocao/native/audio_output.hpp>

#include <caocao/native/readable_runtime_wiring.hpp>

#include <array>
#include <charconv>
#include <cstdio>
#include <cstdlib>

namespace caocao::native {
// audio request recorder
namespace {

const char* kind_name(AudioRequestKind kind) noexcept {
  switch (kind) {
    case AudioRequestKind::sound:
      return "sound";
    case AudioRequestKind::cd_audio:
      return "cd-audio";
    case AudioRequestKind::music_helper:
      return "music-helper";
    case AudioRequestKind::mci:
      return "mci";
    case AudioRequestKind::avi:
      return "avi";
  }
  return "unknown";
}

const char* action_name(AudioRequestAction action) noexcept {
  switch (action) {
    case AudioRequestAction::play:
      return "play";
    case AudioRequestAction::stop:
      return "stop";
    case AudioRequestAction::pause:
      return "pause";
    case AudioRequestAction::resume:
      return "resume";
    case AudioRequestAction::initialize:
      return "initialize";
    case AudioRequestAction::query:
      return "query";
    case AudioRequestAction::open:
      return "open";
    case AudioRequestAction::close:
      return "close";
    case AudioRequestAction::seek:
      return "seek";
    case AudioRequestAction::launch:
      return "launch";
    case AudioRequestAction::unsupported:
      return "unsupported";
    case AudioRequestAction::other:
      return "other";
  }
  return "unknown";
}

template <typename Integer>
void write_number(Integer value, int base = 10) noexcept {
  std::array<char, 32> buffer{};
  const auto result = std::to_chars(
      buffer.data(), buffer.data() + buffer.size(), value, base);
  if (result.ec == std::errc{}) {
    (void)std::fwrite(buffer.data(), 1U,
                      static_cast<std::size_t>(result.ptr - buffer.data()),
                      stderr);
  }
}

}  // namespace

void record_audio_request(const AudioRequest& request) noexcept {
  if (std::getenv("CAOCAO_DISABLE_AUDIO_REQUEST_TRACE") != nullptr) return;
  if (!readable_runtime_trace_enabled()) return;
  std::fputs("audio-request kind=", stderr);
  std::fputs(kind_name(request.kind), stderr);
  std::fputs(" action=", stderr);
  std::fputs(action_name(request.action), stderr);
  std::fputs(" target=", stderr);
  std::fputs(request.target != nullptr ? request.target : "(none)", stderr);
  std::fputs(" value=", stderr);
  write_number(request.value);
  std::fputs(" detail=", stderr);
  write_number(request.detail);
  std::fputs(" flags=0x", stderr);
  write_number(request.flags, 16);
  std::fputs(" muted=", stderr);
  write_number(is_audio_output_muted() ? 1U : 0U);
  std::fputc('\n', stderr);
  std::fflush(stderr);
}

}  // namespace caocao::native
