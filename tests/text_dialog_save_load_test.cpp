#include <text_dialog_save_load_fixture.hpp>

#include <string>

namespace {

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t total = 0;
  std::size_t offset = 0;
  while ((offset = text.find(part, offset)) != std::string::npos) {
    ++total;
    offset += part.size();
  }
  return total;
}

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace text_dialog_save_load_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_dialog_save_load.tsv");
  if (vectors.size() != 9U) return 1;

  if (run(vectors[0]) !=
      "result=00000000:status-count=00000000:action-count=00000000:"
      "scene=00000000:dialog-status=00000000:transition=00000004:"
      "flag=00000007:map=00000009:config=00000000,00000000:"
      "menu=00000000,00000000,00000000:data=4089450b") {
    return 10;
  }
  const auto rejected = run(vectors[2]);
  if (!contains(rejected, "confirm;release;") ||
      count(rejected, "read:") != 0U) return 11;
  const auto open_failed = run(vectors[3]);
  if (!contains(open_failed, "open:mode=00000000;release;") ||
      count(open_failed, "read:") != 0U) return 12;
  const auto empty_header = run(vectors[4]);
  if (!contains(empty_header, "read:bytes=00000023;close;release;result=") ||
      contains(empty_header, "reset-status")) return 13;
  const auto invalid_header = run(vectors[5]);
  if (!contains(invalid_header, "error-dialog;release;") ||
      contains(invalid_header, "reset-status")) return 14;

  const auto normal = run(vectors[6]);
  if (!contains(normal, "status-count=00000080:action-count=00000200:") ||
      !contains(normal, "destroy-window;mode-byte;forward-mode=0000002a;"
                        "render-text;release;result=00000001:") ||
      !contains(normal, "scene=00000001:dialog-status=00000001:"
                        "transition=0000000c:flag=00000000:map=000000ff:")) {
    return 15;
  }
  const auto editor = run(vectors[7]);
  if (!contains(editor, "open:mode=00000002;read-state;close;release;") ||
      !contains(editor, "flag=00000001:map=000000ff:")) return 16;
  const auto fallback = run(vectors[8]);
  if (!contains(fallback, "open:mode=00000002;current-path;create;read-state;") ||
      !contains(fallback, "result=00000001:")) return 17;
  return 0;
}
