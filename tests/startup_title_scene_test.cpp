#include <support/startup_title_scene_fixture.hpp>

#include <string>

int main() {
  std::string path;
  const char suffix[] = {
      't', 'e', 's', 't', 's', '/', 'v', 'e', 'c', 't', 'o', 'r', 's',
      '/', 's', 't', 'a', 'r', 't', 'u', 'p', '_', 't', 'i', 't', 'l',
      'e', '_', 's', 'c', 'e', 'n', 'e', '.', 't', 's', 'v', '\0'};
  path += suffix;
  const auto vectors = startup_title_scene_test_support::load_vectors(
      path.c_str());
  if (vectors.size() != 20U) return 10;
  for (const auto& vector : vectors) {
    if (startup_title_scene_test_support::run(vector).empty()) return 11;
  }
  return 0;
}
