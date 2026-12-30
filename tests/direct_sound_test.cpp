#include "support/direct_sound_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

std::size_t count_text(const std::string& row, const char* fragment) {
  std::size_t count = 0;
  std::size_t position = 0;
  while ((position = row.find(fragment, position)) != std::string::npos) {
    ++count;
    position += std::char_traits<char>::length(fragment);
  }
  return count;
}

}  // namespace

int main() {
  using namespace direct_sound_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/direct_sound.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto stop = find("stop");
    if (stop == vectors.end() || !has(run(*stop), "result=void") ||
        !has(run(*stop), "state=ffffffff:00000000") ||
        !has(run(*stop), "events=S=0:00000000/")) {
      return 10;
    }

    const auto reset = find("wrapper-open-reset");
    const auto reset_output =
        reset == vectors.end() ? std::string() : run(*reset);
    if (reset == vectors.end() ||
        !has(reset_output, "events=D=00000104:CWD/S=0:00000000/"
                           "S=CWD\\SE00.WAV:00000003/") ||
        !has(reset_output, "state=00000000:00000000") ||
        !retained_path_pointer_was_preserved()) {
      return 11;
    }

    const auto conditional = find("wrapper-conditional");
    if (conditional == vectors.end() ||
        !has(run(*conditional), "events=D=00000104:CWD/"
                                "S=CWD\\SE00.WAV:00000013/") ||
        has(run(*conditional), "S=0:00000000/")) {
      return 12;
    }

    const auto disabled = find("disabled");
    if (disabled == vectors.end() ||
        !has(run(*disabled), "result=00000000") ||
        !has(run(*disabled), "events=") ||
        has(run(*disabled), "S=") || has(run(*disabled), "D=")) {
      return 13;
    }

    const auto busy = find("auxiliary-busy");
    if (busy == vectors.end() || !has(run(*busy), "result=00000000") ||
        !has(run(*busy), "events=") || has(run(*busy), "S=") ||
        has(run(*busy), "D=")) {
      return 14;
    }

    const auto se42 = find("se42-reset");
    const auto sem36 = find("se-m36");
    const auto see08 = find("se-e08");
    if (se42 == vectors.end() || sem36 == vectors.end() ||
        see08 == vectors.end() ||
        !has(run(*se42), "S=CWD\\SE42.WAV:00000003/") ||
        !has(run(*sem36), "S=CWD\\SE_M_36.WAV:00000003/") ||
        !has(run(*see08), "S=CWD\\SE_E_08.WAV:00000003/")) {
      return 15;
    }

    const auto invalid = find("invalid-se43");
    if (invalid == vectors.end() || !has(run(*invalid), "result=00000000") ||
        has(run(*invalid), "D=")) {
      return 16;
    }

    const auto forced = find("forced-same");
    if (forced == vectors.end() ||
        !has(run(*forced), "S=CWD\\SE42.WAV:00000013/") ||
        has(run(*forced), "S=0:00000000/")) {
      return 17;
    }

    const auto loop = find("loop");
    if (loop == vectors.end() ||
        !has(run(*loop), "S=CWD\\SE42.WAV:0000000b/") ||
        !has(run(*loop), "state=0000002a:00000000")) {
      return 18;
    }

    const auto repeat = find("repeat-three");
    const auto repeated = run(*repeat);
    if (repeat == vectors.end() ||
        !has(repeated, "state=ffffffff:00000000") ||
        count_text(repeated, "S=") != 4 || count_text(repeated, "W=") != 3) {
      return 19;
    }

    const auto failure = find("play-failure");
    if (failure == vectors.end() ||
        !has(run(*failure), "result=00000000") ||
        !has(run(*failure), "state=0000002a:00000000")) {
      return 20;
    }

    const auto negative = find("negative-index");
    if (negative == vectors.end() ||
        !has(run(*negative), "S=CWD\\SE0/.WAV:00000003/")) {
      return 21;
    }

    const auto wrapper_mid = find("wrapper-mid-reset");
    if (wrapper_mid == vectors.end() ||
        !has(run(*wrapper_mid), "S=CWD\\SE_M_23.WAV:00000003/") ||
        !has(run(*wrapper_mid), "state=0000007b:00000000")) {
      return 22;
    }

    const auto wrapper_stop = find("wrapper-stop");
    if (wrapper_stop == vectors.end() ||
        !has(run(*wrapper_stop), "events=S=0:00000000/") ||
        !has(run(*wrapper_stop), "state=ffffffff:00000000")) {
      return 23;
    }

    const auto forced_wrapper = find("forced-wrapper");
    if (forced_wrapper == vectors.end() ||
        !has(run(*forced_wrapper), "S=CWD\\SE07.WAV:00000013/") ||
        has(run(*forced_wrapper), "S=0:00000000/")) {
      return 24;
    }

    const auto start_loop = find("start-loop");
    if (start_loop == vectors.end() ||
        !has(run(*start_loop), "S=CWD\\SE10.WAV:0000000b/") ||
        !has(run(*start_loop), "state=0000000a:00000001")) {
      return 25;
    }

    const auto stop_active = find("stop-active");
    const auto stop_inactive = find("stop-inactive");
    if (stop_active == vectors.end() || stop_inactive == vectors.end() ||
        !has(run(*stop_active), "events=S=0:00000000/") ||
        has(run(*stop_inactive), "events=S=") ||
        !has(run(*stop_active), "state=00000005:00000001")) {
      return 26;
    }

    const auto resume_active = find("resume-active");
    if (resume_active == vectors.end() ||
        !has(run(*resume_active), "S=CWD\\SE07.WAV:0000000b/") ||
        !has(run(*resume_active), "state=00000007:00000001")) {
      return 27;
    }

    const auto selector_stop_only = find("selector-stop-only");
    const auto selector_explicit = find("selector-explicit-three");
    if (selector_stop_only == vectors.end() || selector_explicit == vectors.end() ||
        !has(run(*selector_stop_only), "events=S=0:00000000/") ||
        !has(run(*selector_stop_only), "state=ffffffff:00000000") ||
        count_text(run(*selector_explicit), "S=CWD\\SE10.WAV:00000013/") != 3) {
      return 28;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
