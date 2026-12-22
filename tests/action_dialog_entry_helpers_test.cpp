#include <action_dialog_entry_helpers_fixture.hpp>

#include <cstdint>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_dialog_entry_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_entry_helpers.tsv");
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.name == "modified-negative-one" &&
        (!has(output, " result=00000000 ") ||
         !has(output, "events=select=ffffffff;"))) return 10;
    if (vector.name == "modified-negative-two" &&
        (!has(output, " result=00000000 ") ||
         !has(output, "events=select=fffffffe;"))) return 11;
    if (vector.name == "modified-zero-valid" &&
        (!has(output, " result=00000001 ") ||
         !has(output, "events=select=00000000;condition=00000000:00000000;"))) return 12;
    if (vector.name == "modified-index-seven" &&
        (!has(output, " result=00000001 ") ||
         !has(output, "events=select=00000007;condition=00000005:0000007f;"))) return 13;
    if (vector.name == "modified-high-command" &&
        (!has(output, " result=00000001 ") ||
         !has(output, "events=select=000000ff;condition=000000ff:00000001;"))) return 14;
    if (vector.name == "modified-sentinel" &&
        (!has(output, " result=00000000 ") ||
         !has(output, "events=select=00000001;condition=00000001:00000000;"))) return 15;
    if (vector.name == "plain-negative" &&
        (!has(output, " result=00000000 ") ||
         !has(output, "events=select=ffffffff;"))) return 16;
    if (vector.name == "plain-index-nine" &&
        (!has(output, " result=00000001 ") ||
         !has(output, "events=select=00000009;condition=00000007:00000000;"))) return 17;
    if (vector.name == "plain-sentinel" &&
        (!has(output, " result=00000000 ") ||
         !has(output, "events=select=00000002;condition=00000002:00000000;"))) return 18;
    if (vector.name == "register-first" &&
        (!has(output, "events=dispatch=5700000001000000;") ||
         !has(output, "slot=5700000001000000"))) return 19;
    if (vector.name == "register-offset-nine" &&
        (!has(output, "events=dispatch=6009000001000000;") ||
         !has(output, "slot=6009000001000000"))) return 20;
    if (vector.name == "register-low-byte" &&
        (!has(output, "events=dispatch=5801000001000000;") ||
         !has(output, "slot=5801000001000000"))) return 21;
    if (vector.name == "register-before-base" &&
        (!has(output, "events=dispatch=56ff000001000000;") ||
         !has(output, "slot=56ff000001000000"))) return 22;
    if (vector.name == "register-max-byte" &&
        (!has(output, "events=dispatch=ffa8000001000000;") ||
         !has(output, "slot=ffa8000001000000"))) return 23;
    if (vector.name == "register-zero" &&
        (!has(output, "events=dispatch=00a9000001000000;") ||
         !has(output, "slot=00a9000001000000"))) return 24;
  }
  return 0;
}
