#include "support/koeicda_crt_message_box_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace koeicda_crt_message_box_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_crt_message_box.tsv");
  if (vectors.size() != 10U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 10;
  }

  const auto normal = run(vectors[0]);
  if (normal.find("proc=GetUserObjectInformationA;proc=GetProcessWindowStation;"
                  "station;info=00cc0000:00000001:0000000c;active;"
                  "popup=00aa0000;box=00bb0000:00110000:00120000:00002030:"
                  "ffffffff;") == std::string::npos) return 11;

  const auto information_missing = run(vectors[1]);
  if (information_missing.find("proc=GetUserObjectInformationA;active;") ==
      std::string::npos) return 12;

  const auto station_visible = run(vectors[2]);
  if (station_visible.find("station;info=00cc0000:00000001:0000000c;"
                           "active;popup=00aa0000;box=00bb0000:") ==
      std::string::npos) return 13;

  const auto station_invisible_old = run(vectors[3]);
  if (station_invisible_old.find("box=00000000:00170000:00180000:00042031:") ==
      std::string::npos) return 14;

  const auto station_invisible_new = run(vectors[4]);
  if (station_invisible_new.find("box=00000000:00190000:001a0000:00202096:") ==
      std::string::npos) return 15;

  const auto station_missing = run(vectors[5]);
  if (station_missing.find("active;popup=00aa0000;box=00bb0000:") ==
      std::string::npos) return 16;

  const auto library_missing = run(vectors[6]);
  if (library_missing.find("load=user32.dll;load=user32.dll;results="
                           "00000000:00000000;") == std::string::npos) return 17;

  const auto message_missing = run(vectors[7]);
  if (message_missing.find("load=user32.dll;proc=MessageBoxA;load=user32.dll;"
                           "proc=MessageBoxA;results=00000000:00000000;") ==
      std::string::npos) return 18;

  const auto cached = run(vectors[8]);
  if (cached.find("load=") != std::string::npos ||
      cached.find("active;popup=00aa0000;box=00bb0000:00210000:00220000:"
                  "00002037:fffffff7;") == std::string::npos) return 19;

  const auto preserve_other_type_bits = run(vectors[9]);
  if (preserve_other_type_bits.find(
          "box=00000000:00390000:003a0000:abedef05:") ==
      std::string::npos) return 20;
  return 0;
}
