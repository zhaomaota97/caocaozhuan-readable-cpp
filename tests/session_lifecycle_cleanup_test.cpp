#include "support/session_lifecycle_cleanup_fixture.hpp"

#include <exception>
#include <iostream>
#include <string>

int main() {
  try {
    using namespace session_lifecycle_cleanup_test_support;
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/session_lifecycle_cleanup.tsv");
    if (vectors.size() != 9U) return 10;

    for (const auto& vector : vectors) {
      const auto actual = run(vector);
      if (actual.rfind(vector.name + '|', 0U) != 0U) return 11;
    }

    const auto one_drain = run(vectors[0]);
    if (one_drain.find("reset=self;overlay=self;map-window=self;") ==
            std::string::npos ||
        one_drain.find("query=00000000:00000001:00492f90;"
                       "sequence=00492f90:00000000;pump;") ==
            std::string::npos ||
        one_drain.find("query=00000001:00000000:00492f90;") ==
            std::string::npos) {
      return 12;
    }

    const auto initialized_nonzero = run(vectors[2]);
    if (initialized_nonzero.find("query=") != std::string::npos) return 13;

    const auto resumed = run(vectors[3]);
    if (resumed.find("resume=self;overlay=self;map-window=self;") ==
            std::string::npos ||
        resumed.find("finish=00000001;") == std::string::npos) {
      return 14;
    }

    const auto camera = run(vectors[4]);
    if (camera.find(
            "status=004b0770;render=self;"
            "show=004b5fdc:00000008;viewport=self;finish=00000000;") ==
            std::string::npos ||
        camera.find("51c=00000000") == std::string::npos) {
      return 15;
    }

    const auto no_camera = run(vectors[5]);
    if (no_camera.find("render=self;") != std::string::npos ||
        no_camera.find("51c=efbeadde") == std::string::npos) {
      return 16;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
