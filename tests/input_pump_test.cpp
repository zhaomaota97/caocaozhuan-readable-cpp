#include "support/input_pump_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace input_pump_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/input_pump.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto empty = find("pump-empty-no-input");
    if (empty == vectors.end() || !has(run(*empty),
        "result=0 value=00000000 source=00000000 count=00000000") ||
        !has(run(*empty), "events=p00000000/"))
      return 10;

    const auto ready = find("pump-message-input-ready");
    if (ready == vectors.end() || !has(run(*ready), "result=1") ||
        !has(run(*ready), "events=p00000100/"))
      return 11;

    const auto wrap = find("wait-existing-wrap");
    if (wrap == vectors.end() || !has(run(*wrap), "count=00000000") ||
        !has(run(*wrap), "read=00000000"))
      return 12;

    const auto injected = find("wait-inject-after-empty");
    if (injected == vectors.end() ||
        !has(run(*injected), "value=0000beef") ||
        !has(run(*injected), "count=00000000") ||
        !has(run(*injected), "read=00000004") ||
        !has(run(*injected), "events=p00000000/"))
      return 13;

    const auto mouse = find("mouse-button-transitions");
    if (mouse == vectors.end() ||
        !has(run(*mouse), "state=fffffffe") ||
        !has(run(*mouse),
             "events=p00000201/t00000000/d00000000/"
             "p00000205/t00000000/d00000000/"
             "p00000202/t00000000/d00000000/"
             "p00000204/t00000000/d00000000/p00000000/"))
      return 14;

    const auto opaque = find("dispatch-unrecognized-message");
    if (opaque == vectors.end() || !has(run(*opaque), "state=aaaaaaaa") ||
        !has(run(*opaque),
             "events=p00000100/t00000100/d00000100/p00000000/"))
      return 15;

    const auto no_op = find("no-op-operation");
    if (no_op == vectors.end() ||
        !has(run(*no_op), "count=00000003 write=00000009 read=00000001") ||
        !has(run(*no_op), "state=55555555") ||
        has(run(*no_op), "events=p"))
      return 16;
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
