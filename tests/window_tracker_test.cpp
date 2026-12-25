#include "support/window_tracker_fixture.hpp"

#include <algorithm>

int main() {
  using namespace window_tracker_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_tracker.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };
  const auto map = find("map-init-clears");
  if (map == vectors.end() || run(*map).find("map=null") == std::string::npos) {
    return 10;
  }
  const auto node = find("node-init");
  if (node == vectors.end() ||
      run(*node).find("head=null:12345678:9abcdef0") == std::string::npos) {
    return 11;
  }
  const auto empty = find("register-empty-success");
  if (empty == vectors.end()) return 12;
  const auto empty_output = run(*empty);
  if (empty_output.find("result=00000001") == std::string::npos ||
      empty_output.find("map=alloc12") == std::string::npos ||
      empty_output.find("alloc:0000000c/") == std::string::npos) {
    return 13;
  }
  const auto duplicate = find("register-duplicate-head");
  if (duplicate == vectors.end() ||
      run(*duplicate).find("result=00000000") == std::string::npos) {
    return 14;
  }
  const auto append = find("register-append-tail");
  if (append == vectors.end() ||
      run(*append).find("events=alloc:0000000c/") == std::string::npos) {
    return 15;
  }
  const auto install = find("install-new-global");
  if (install == vectors.end()) return 16;
  const auto install_output = run(*install);
  const auto expected_callback =
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &route_tracked_window_message)));
  if (install_output.find("alloc:00000004/") == std::string::npos ||
      install_output.find("setlong:11111111:fffffffc:00462934/") ==
          std::string::npos &&
          install_output.find("setlong:11111111:fffffffc:" +
                              expected_callback + "/") ==
              std::string::npos ||
      install_output.find("alloc:0000000c/") == std::string::npos ||
      install_output.find("global=alloc4") == std::string::npos) {
    return 17;
  }
  return 0;
}
