#include "support/window_state_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_state_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_state.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto hidden = find("all-hidden");
    if (hidden == vectors.end() || !has(run(*hidden),
        "aux1=11111111 popup=22222222 secondary=33333333 events="))
      return 10;

    const auto auxiliary = find("auxiliary-only");
    if (auxiliary == vectors.end() || !has(run(*auxiliary),
        "visible:11111111:00000001/show:11111111:00000000/"))
      return 11;

    const auto popup = find("popup-only");
    if (popup == vectors.end() || !has(run(*popup),
        "send:22222222:00000111:00009cbd:00000000/") ||
        has(run(*popup), "show:22222222:"))
      return 12;

    const auto secondary = find("secondary-only");
    if (secondary == vectors.end() || !has(run(*secondary),
        "visible:33333333:00000001/show:33333333:00000000/"))
      return 13;

    const auto all = find("all-visible");
    if (all == vectors.end() || !has(run(*all),
        "visible:11111111:00000001/show:11111111:00000000/"
        "visible:22222222:00000001/"
        "send:22222222:00000111:00009cbd:00000000/"
        "visible:33333333:00000001/show:33333333:00000000/"))
      return 14;

    const auto nonzero = find("second-and-third");
    if (nonzero == vectors.end() || !has(run(*nonzero),
        "visible:41414141:00000000/visible:52525252:ffffffff/"
        "send:52525252:00000111:00009cbd:00000000/"
        "visible:63636363:80000000/show:63636363:00000000/"))
      return 15;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
