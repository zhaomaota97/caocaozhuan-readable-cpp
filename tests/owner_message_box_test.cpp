#include "support/owner_message_box_fixture.hpp"

#include <iostream>

int main() {
  using namespace owner_message_box_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/owner_message_box.tsv");
  if (vectors.size() != 10U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 10;
  }

  const auto normal = run(vectors[0]);
  if (normal.find("load=user32.dll;proc=MessageBoxA;proc=GetActiveWindow;"
                  "proc=GetLastActivePopup;active;popup=00aa0000;"
                  "box=00bb0000:00110000:00120000:00002030:ffffffff;active;"
                  "popup=00aa0000;box=00bb0000:00110000:00120000:00002030:"
                  "ffffffff;results=ffffffff:ffffffff;") == std::string::npos) {
    return 11;
  }

  const auto empty_active = run(vectors[1]);
  if (empty_active.find("active;box=00000000:") == std::string::npos ||
      empty_active.find("popup=") != std::string::npos) return 12;

  const auto empty_popup = run(vectors[2]);
  if (empty_popup.find("popup=00aa0000;box=00000000:") ==
      std::string::npos) return 13;

  const auto no_popup_proc = run(vectors[3]);
  if (no_popup_proc.find("proc=GetLastActivePopup;active;box=00aa0000:") ==
      std::string::npos || no_popup_proc.find("popup=") != std::string::npos) {
    return 14;
  }

  const auto no_active_proc = run(vectors[4]);
  if (no_active_proc.find("proc=GetActiveWindow;proc=GetLastActivePopup;"
                          "box=00000000:") == std::string::npos ||
      no_active_proc.find("active;") != std::string::npos) return 15;

  const auto missing_box = run(vectors[5]);
  if (missing_box.find("load=user32.dll;proc=MessageBoxA;load=user32.dll;"
                       "proc=MessageBoxA;results=00000000:00000000;") ==
      std::string::npos) return 16;

  const auto missing_library = run(vectors[6]);
  if (missing_library.find("load=user32.dll;load=user32.dll;results="
                           "00000000:00000000;") == std::string::npos ||
      missing_library.find("proc=") != std::string::npos) return 17;

  const auto cached = run(vectors[7]);
  if (cached.find("load=") != std::string::npos ||
      cached.find("proc=") != std::string::npos ||
      cached.find("active;popup=00aa0000;box=00bb0000:") ==
          std::string::npos) return 18;

  const auto cached_ownerless = run(vectors[8]);
  if (cached_ownerless.find("load=") != std::string::npos ||
      cached_ownerless.find("active;box=00000000:") == std::string::npos ||
      cached_ownerless.find("popup=") != std::string::npos) return 19;

  const auto overflow = run(vectors[9]);
  if (overflow.find("box=ffffffff:ffffffff:ffffffff:ffffffff:7fffffff;") ==
          std::string::npos ||
      overflow.find("results=7fffffff:7fffffff;") == std::string::npos) {
    return 20;
  }
  return 0;
}
