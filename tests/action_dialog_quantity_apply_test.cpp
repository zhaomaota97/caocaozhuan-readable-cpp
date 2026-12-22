#include <action_dialog_quantity_apply_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0;
  for (std::size_t offset = 0;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

bool contains(
    const action_dialog_quantity_apply_test_support::Output& output,
    const std::string& part) {
  return contains(output.events, part);
}

std::size_t count(
    const action_dialog_quantity_apply_test_support::Output& output,
    const std::string& part) {
  return count(output.events, part);
}

}  // namespace

int main() {
  using namespace action_dialog_quantity_apply_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_quantity_apply.tsv");
  if (vectors.size() != 10U) return 1;

  const auto redraw = run(vectors[0]);
  if (!contains(redraw, "calculate:11111111:05:07:00000000:00000003") ||
      !contains(redraw, "binding-write:05:00000004") ||
      !contains(redraw, "redraw:05") || contains(redraw, "delete:")) return 2;
  if (!contains(redraw, "add:0000012c") ||
      !contains(redraw, "dialog:11111111:00000475:0000023c:00000000")) {
    return 3;
  }

  const auto equal = run(vectors[1]);
  if (!contains(equal, "binding-write:06:00000000") ||
      !contains(equal, "update-begin") || !contains(equal, "delete:06") ||
      !contains(equal, "layout") || !contains(equal, "update-end") ||
      contains(equal, "redraw:")) return 4;

  const auto wrapped = run(vectors[2]);
  if (!contains(wrapped, "binding-write:07:fffffffe") ||
      !contains(wrapped, "delete:07")) return 5;

  for (std::size_t index : {3U, 4U, 7U}) {
    const auto failure = run(vectors[index]);
    if (contains(failure, "binding-write") || contains(failure, "add:") ||
        contains(failure, "dialog:") || contains(failure, "redraw:") ||
        contains(failure, "delete:")) return 6;
  }

  const auto changed = run(vectors[5]);
  if (!contains(changed, "binding-read:0a:09") ||
      !contains(changed, "binding-write:0a:00000008") ||
      !contains(changed, "redraw:0a")) return 7;

  const auto cost_wrap = run(vectors[6]);
  if (!contains(cost_wrap, "add:fffffffe")) return 8;

  for (const auto& output : {redraw, equal, changed, cost_wrap}) {
    if (count(output, "object-new") != 1U ||
        count(output, "object-destroy") != 1U ||
        count(output, ";begin;") != 1U || count(output, ";end;") != 1U) {
      return 9;
    }
  }
  return 0;
}
