#include "support/mci_audio_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace mci_audio_test_support;
  try {
    const auto vectors = load_vectors(CAOCAO_SOURCE_DIR "/tests/vectors/mci_audio.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };
    const auto no_device = find("state-no-device");
    if (no_device == vectors.end() ||
        !has(run(*no_device),
             "result=00000001 device=0000ffff object14=00000000 events=")) {
      return 10;
    }
    const auto stopped = find("state-stopped");
    const auto paused = find("state-paused");
    const auto other = find("state-other");
    if (stopped == vectors.end() || paused == vectors.end() ||
        other == vectors.end() || !has(run(*stopped), "result=00000000") ||
        !has(run(*paused), "result=00000000") ||
        !has(run(*other), "result=00000001") ||
        !has(run(*stopped), "mci:00001234:00000814:00000100:00000004/")) {
      return 11;
    }
    const auto removed = find("play-device-removed");
    if (removed == vectors.end() ||
        !has(run(*removed), "result=00000001") ||
        !has(run(*removed), "mci:00001234:00000806:00000001:0000abcd/") ||
        has(run(*removed), "mci:0000ffff:")) {
      return 12;
    }
    const auto resume = find("wrapper-resume-removed");
    if (resume == vectors.end() ||
        !has(run(*resume), "result=00000001") ||
        !has(run(*resume), "mci:00001234:00000806:00000001:00000000/") ||
        has(run(*resume), "mci:0000ffff:")) {
      return 13;
    }
    const auto open = find("avi-open-success");
    const auto open_failure = find("avi-open-failure");
    if (open == vectors.end() || open_failure == vectors.end() ||
        !has(run(*open), "result=00000001") ||
        !has(run(*open), "mci:00000000:00000803:00002000:open=avivideo/") ||
        !has(run(*open_failure), "result=00000000")) {
      return 14;
    }
    const auto init = find("avi-initialize-wrapper");
    const auto init_alt = find("avi-initialize-alt-wrapper");
    if (init == vectors.end() || init_alt == vectors.end() ||
        !has(run(*init), "result=00000001") ||
        !has(run(*init_alt), "result=00000001")) {
      return 15;
    }
    const auto paused_query = find("paused-query-paused");
    const auto not_paused = find("paused-query-stopped");
    if (paused_query == vectors.end() || not_paused == vectors.end() ||
        !has(run(*paused_query), "result=00000001") ||
        !has(run(*not_paused), "result=00000000")) {
      return 16;
    }
    const auto seek_play = find("avi-seek-and-play");
    if (seek_play == vectors.end() || !has(run(*seek_play), "result=00000001") ||
        !has(run(*seek_play), "object14=00000001") ||
        !has(run(*seek_play), "mci:00001234:00000807:00000100:null/") ||
        !has(run(*seek_play), "mci:00001234:00000806:00000001:0000abcd/")) {
      return 17;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
