#include "support/cd_audio_state_fixture.hpp"

#include <caocao/native/audio_output.hpp>

#include <algorithm>
#include <array>

int main() {
  using namespace cd_audio_state_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/cd_audio_state.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };
  const auto stop = find("stop-success");
  if (stop == vectors.end() ||
      run(*stop).find(
          "result=00000001 object=a0a1a2a344332211a8a9aaab00000000b0b1b2b3"
          "b4b5b6b7b8b9babb11223344 "
          "events=stop=device=11223344:parameter=00000000;") ==
          std::string::npos) {
    return 10;
  }
  const auto playing = find("position-success");
  if (playing == vectors.end() ||
      run(*playing).find(
          "result=000000dd object=a0a1a2a388776655a8a9aaab09000000b0b1b2b3"
          "b4b5b6b7b8b9babbddccbbaa "
          "events=getpos=device=55667788:offset=0000001c;") ==
          std::string::npos) {
    return 11;
  }
  const auto failure = find("position-failure");
  if (failure == vectors.end() ||
      run(*failure).find(
          "result=ffffffff object=a0a1a2a3ccbbaa99a8a9aaab0b000000b0b1b2b3"
          "b4b5b6b7b8b9babb78563412 "
          "events=getpos=device=99aabbcc:offset=0000001c;") ==
          std::string::npos) {
    return 12;
  }

  caocao::native::set_audio_output_muted(true);
  std::array<std::uint8_t, 0x20> muted_state{};
  if (caocao::native::initialize_cd_audio(muted_state.data()) != 1U ||
      muted_state[0] != 1U || muted_state[4] != 0U) {
    caocao::native::set_audio_output_muted(false);
    return 13;
  }
  if (caocao::native::play_cd_track(
          muted_state.data(), nullptr, 7U, 0U) != 1U ||
      muted_state[0x0C] != 7U) {
    caocao::native::set_audio_output_muted(false);
    return 14;
  }
  caocao::native::set_audio_output_muted(false);
  return 0;
}
