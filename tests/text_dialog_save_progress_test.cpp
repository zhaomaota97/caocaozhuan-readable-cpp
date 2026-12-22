#include <text_dialog_save_progress_fixture.hpp>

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
  using namespace text_dialog_save_progress_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_dialog_save_progress.tsv");
  if (vectors.size() != 6U) return 1;

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (!contains(output, "selected=" + fixed(vector.index) + ":marker=00000000:"))
      return 20;
  }

  const auto cancelled = run(vectors[0]);
  if (!contains(cancelled, "confirm;release;result=00000000:") ||
      count(cancelled, "encode-unit") != 0U ||
      count(cancelled, "write:") != 0U) return 10;

  const auto regular = run(vectors[1]);
  if (!contains(regular, "branch:regular;string:action;string:notification;"
                         "encode-unit;encode-config;") ||
      !contains(regular, "stage:index=00000001:kind=00000000;open:mode=00000002;"
                         "write:bytes=000054dc:") ||
      !contains(regular, "close;cursor=0000000e;stage:index=00000001:kind=00000001;"
                         "save-scene;stage:index=00000001:kind=00000002;"
                         "open:mode=00000001;editor;scene-title;"
                         "write-at:offset=00000005:bytes=0000001e:") ||
      !contains(regular, "close;cursor=00000000;"
                         "fixed-dialog:00000000:00000001;release;result=00000001:")) {
    return 11;
  }
  if (!contains(regular, ":status-count=00000080:action-count=00000200:"
                        "payload-bytes=000054dc:")) return 12;

  const auto editor_branch = run(vectors[2]);
  if (!contains(editor_branch, "branch:editor;") ||
      !contains(editor_branch, "open:mode=00000001;editor;write-state;close;")) {
    return 13;
  }

  const auto editor_save = run(vectors[3]);
  if (!contains(editor_save, "open:mode=00000001;editor;write-state;close;")) {
    return 14;
  }

  const auto fallback = run(vectors[4]);
  if (!contains(fallback, "open:mode=00000001;current-path;create;editor;"
                          "write-state;")) return 15;

  const auto wrapped = run(vectors[5]);
  if (!contains(wrapped, "format:index=00000000;confirm;") ||
      !contains(wrapped, "selected=ffffffff:")) return 16;
  return 0;
}
