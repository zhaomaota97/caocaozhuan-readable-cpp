#include <text_dialog_dispatch_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t position(const std::string& text, const std::string& part) {
  return text.find(part);
}

}  // namespace

int main() {
  using namespace text_dialog_dispatch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_dialog_dispatch.tsv");
  if (vectors.size() != 15U) return 1;

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto output = run(vector);
    const bool quantity = vector.editor_mode == 0U && vector.fixed_zero == 0U;
    const bool ordinary = !quantity;

    if (!contains(output.events, "editor=" + fixed(vector.editor_mode) + ";")) {
      return 10 + static_cast<int>(index);
    }
    if (vector.editor_mode == 0U &&
        !contains(output.events, "fixed:object=00496f38;")) {
      return 20 + static_cast<int>(index);
    }
    if (vector.editor_mode != 0U && contains(output.events, "fixed:")) {
      return 30 + static_cast<int>(index);
    }

    std::uint32_t expected = 0U;
    if (ordinary && vector.mode != 0) {
      expected = vector.confirm_result;
      if (!contains(output.events, "confirm:window=" + fixed(vector.window) +
                       ":text=" + fixed(vector.text) + ":alternate=") ||
          !contains(output.events, ":field0c=00000001;")) {
        return 40 + static_cast<int>(index);
      }
      const auto alternate = vector.mode == 1
          ? std::string("00486e78")
          : std::string("00486e80");
      if (vector.mode >= 1 && vector.mode <= 2 &&
          !contains(output.events, ":alternate=" + alternate + ":")) {
        return 50 + static_cast<int>(index);
      }
    } else if (ordinary) {
      if (!contains(output.events, "plain:window=" + fixed(vector.window) +
                       ":text=" + fixed(vector.text) +
                       ":field14=00000000:field0c=00000001;")) {
        return 60 + static_cast<int>(index);
      }
    } else if (vector.mode == 0) {
      if (!contains(output.events, "construct-text:object=51000040;") ||
          !contains(output.events, "getrect:window=" + fixed(vector.window) +
                       ";") ||
          !contains(output.events, "create:object=51000040:parent=" +
                       fixed(vector.window) + ":field=" +
                       fixed(vector.field_2) + ";") ||
          !contains(output.events, "render:text=" + fixed(vector.text) + ";") ||
          !contains(output.events, "pump:object=51000040;") ||
          !contains(output.events, "destroy-child:object=51000040;") ||
          !contains(output.events, "destroy-base:object=51000040;")) {
        return 70 + static_cast<int>(index);
      }
      const auto construct = position(output.events, "construct-text:");
      const auto rectangle = position(output.events, "getrect:");
      const auto create = position(output.events, "create:");
      const auto render = position(output.events, "render:");
      const auto pump = position(output.events, "pump:");
      const auto child = position(output.events, "destroy-child:");
      const auto base = position(output.events, "destroy-base:");
      if (!(construct < rectangle && rectangle < create && create < render &&
            render < pump && pump < child && child < base)) {
        return 80 + static_cast<int>(index);
      }
    } else {
      expected = (vector.mode == 1 || vector.mode == 2)
          ? static_cast<std::uint32_t>(vector.quantity_result)
          : 0U;
      if (!contains(output.events, "construct-composite:object=51000000;") ||
          !contains(output.events, "destroy-members:object=51000000;")) {
        return 90 + static_cast<int>(index);
      }
      const bool initialized = vector.mode == 1 || vector.mode == 2;
      if (initialized != contains(output.events, "quantity:object=51000000:") ||
          initialized != contains(output.events, ":resource=0000015a:")) {
        return 100 + static_cast<int>(index);
      }
      if (initialized) {
        const auto flag = vector.mode == 1 ? "00000001" : "00000000";
        if (!contains(output.events, ":window=" + fixed(vector.window) +
                         ":text=" + fixed(vector.text) + ":flag=" + flag +
                         ";")) {
          return 110 + static_cast<int>(index);
        }
      }
    }
    if (output.result != expected) return 120 + static_cast<int>(index);
  }
  return 0;
}
