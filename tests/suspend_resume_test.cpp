#include <support/suspend_resume_fixture.hpp>

#include <string>

int main() {
  auto source_path = std::string(__FILE__);
  for (auto& character : source_path) {
    if (character == static_cast<char>(92)) character = '/';
  }
  const auto marker = suspend_resume_test_support::ascii(
      {47, 116, 101, 115, 116, 115, 47});
  const auto marker_position = source_path.find(marker);
  if (marker_position == std::string::npos) return 6;
  const auto path = source_path.substr(0, marker_position) +
                    suspend_resume_test_support::ascii(
                        {47, 116, 101, 115, 116, 115, 47, 118, 101, 99, 116,
                         111, 114, 115, 47, 115, 117, 115, 112, 101, 110, 100,
                         95, 114, 101, 115, 117, 109, 101, 46, 116, 115, 118});
  const auto vectors = suspend_resume_test_support::load_vectors(path);
  if (vectors.size() != 4U) return 4;
  for (const auto& vector : vectors) {
    const auto output = suspend_resume_test_support::run(vector);
    if (output.find(vector.name) == std::string::npos ||
        output.find(suspend_resume_test_support::ascii(
            {32, 116, 114, 97, 99, 101, 61})) == std::string::npos ||
        output.find(suspend_resume_test_support::ascii(
            {32, 114, 101, 115, 117, 108, 116, 61, 48})) ==
            std::string::npos) {
      return 5;
    }
  }
  return 0;
}
