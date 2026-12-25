#include "support/window_state_fixture.hpp"

#include <algorithm>
#include <array>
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
    static_assert(sizeof(caocao::native::CursorTrackerSnapshot::bytes) == 0x40);
    caocao::native::CursorTrackerSnapshot expected{};
    for (std::size_t index = 0; index < expected.bytes.size(); ++index) {
      expected.bytes[index] = static_cast<std::uint8_t>(index ^ 0xA5U);
    }
    caocao::native::set_cursor_tracker_state(expected);
    const auto actual = caocao::native::cursor_tracker_snapshot();
    if (actual.bytes != expected.bytes) return 9;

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
        "aux1=11111111 popup=22222222 secondary=33333333") ||
        !has(run(*hidden),
             "visible:11111111:00000000/visible:22222222:00000000/"
             "visible:33333333:00000000/"))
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

    const auto repaint_other = find("repaint-other-target");
    if (repaint_other == vectors.end() || !has(run(*repaint_other),
        "inv:11111111:00000000:00000001:00000001/"
        "upd:11111111:80000000/") ||
        has(run(*repaint_other), "inv:55555555:"))
      return 16;

    const auto repaint_game = find("repaint-game-target");
    if (repaint_game == vectors.end() || !has(run(*repaint_game),
        "inv:44444444:00000000:00000001:00000001/"
        "upd:44444444:00000001/"
        "inv:55555555:00000000:00000001:00000001/"
        "upd:55555555:00000001/"
        "inv:66666666:00000000:00000001:00000001/"
        "upd:66666666:00000001/"
        "inv:77777777:00000000:00000001:00000001/"
        "upd:77777777:00000001/"))
      return 17;

    const auto repaint_null = find("repaint-game-null-associates");
    if (repaint_null == vectors.end() || !has(run(*repaint_null),
        "inv:44444444:00000000:00000001:00000000/"
        "upd:44444444:00000001/"
        "inv:00000000:00000000:00000001:00000000/"
        "upd:00000000:00000001/"
        "inv:00000000:00000000:00000001:00000000/"
        "upd:00000000:00000001/"
        "inv:00000000:00000000:00000001:00000000/"
        "upd:00000000:00000001/"))
      return 18;

    const auto reparent = find("reparent-distinct-child");
    if (reparent == vectors.end() || !has(run(*reparent),
        "parent:55555555:77777777/surface:00000015/mode:00000007/"
        "pixel:00000000:00000000/parent:55555555:44444444/"
        "surface:00000000/"))
      return 19;

    const auto reparent_null = find("reparent-null-child");
    if (reparent_null == vectors.end() || !has(run(*reparent_null),
        "parent:00000000:77777777/surface:00000015/mode:00000007/"
        "pixel:00000000:00000000/parent:00000000:44444444/"
        "surface:00000000/"))
      return 20;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
