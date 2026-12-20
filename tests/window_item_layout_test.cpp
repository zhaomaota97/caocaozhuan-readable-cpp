#include "support/window_item_layout_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace window_item_layout_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_item_layout.tsv");
  if (vectors.size() != 41U) return 10;
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(),
                        [name](const auto& vector) {
                          return vector.name == name;
                        });
  };
  const auto move = find("move-negative");
  if (move == vectors.end() ||
      run(*move).find("state=fffffff6:7fffffff") == std::string::npos) {
    return 11;
  }
  const auto invalid = find("measure-invalid");
  if (invalid == vectors.end() ||
      run(*invalid).find("size=00000000:00000000") == std::string::npos) {
    return 12;
  }
  const auto low_byte = find("resource-low-byte");
  if (low_byte == vectors.end() ||
      run(*low_byte).find("result=00000078") == std::string::npos) {
    return 13;
  }
  const auto align = find("align-mode-5");
  if (align == vectors.end() ||
      run(*align).find("rect=00000000:00000000:00000050:00000064") ==
          std::string::npos) {
    return 14;
  }
  const auto zero_quotient = find("align-zero-quotient");
  if (zero_quotient == vectors.end() ||
      run(*zero_quotient).find("rect=ffffffd8:00000000:0000000a:00000064") ==
          std::string::npos) {
    return 15;
  }
  const auto activation = find("activation-visible");
  if (activation == vectors.end() ||
      run(*activation).find("state=deadbeef") == std::string::npos) {
    return 16;
  }
  const auto activation_hidden = find("activation-hidden");
  if (activation_hidden == vectors.end() ||
      run(*activation_hidden).find("state=a5a5a5a5") == std::string::npos) {
    return 17;
  }
  const auto populate = find("populate-basic");
  if (populate == vectors.end() ||
      run(*populate).find(
          "dlg_item=00000415:11111111;install_tracker=22222222;"
          "record_byte=004a1172:00000078;"
          "global_u32=00492e14:89abcdef;"
          "move_image=89abcdef:00000078;"
          "populate=004a1172:11111111:00000002:0000005a:0000009f;") ==
          std::string::npos) {
    return 18;
  }
  const auto negative_index = find("populate-negative-index");
  if (negative_index == vectors.end() ||
      run(*negative_index).find("populate=004a1127:33333333:ffffffff:"
                                "00000000:000000ff;") == std::string::npos) {
    return 19;
  }
  const auto wrap_index = find("populate-wrap-index");
  if (wrap_index == vectors.end() ||
      run(*wrap_index).find("record_byte=804a1140:000000a5;") ==
          std::string::npos ||
      run(*wrap_index).find("populate=804a1140:55555555:80000000:"
                            "00000011:00000022;") == std::string::npos) {
    return 20;
  }
  const auto paint_match = find("paint-item-match");
  if (paint_match == vectors.end() ||
      run(*paint_match).find(
          "draw_state=33333333:22222222;dlg_item=00000565:11111111;"
          "init_block=0000007e:00000064:00000064:00000026;"
          "get_client_rect=22222222:00000000:00000000:00000280:000001e0;"
          "render_styled=000000400000004100000042") == std::string::npos ||
      run(*paint_match).find(
          "0000005f:33333333:00000000:00000000:00000280:000001e0:"
          "00000000:00000005;") == std::string::npos) {
    return 21;
  }
  const auto paint_mismatch = find("paint-item-mismatch");
  if (paint_mismatch == vectors.end() ||
      run(*paint_mismatch).find(
          "events=draw_state=44444444:66666666;"
          "dlg_item=00000565:33333333;") == std::string::npos) {
    return 22;
  }
  const auto mouse_move = find("mouse-move-inside");
  if (mouse_move == vectors.end() ||
      run(*mouse_move).find(
          "result=aabbccdd state=00000001 events=get_capture=11111111;"
          "client_to_screen=11111111:00000020:00000010;"
          "get_window_rect=11111111:00000000:00000000:00000032:00000032;"
          "point_in_rect=00000000:00000000:00000032:00000032:"
          "0000002a:00000024;activate=00000001;resource=0000007a;"
          "base_dispatch=1:00000200:00000000:00100020;") ==
          std::string::npos) {
    return 23;
  }
  const auto mouse_down = find("mouse-down-left");
  if (mouse_down == vectors.end() ||
      run(*mouse_down).find(
          "result=11223344 state=00000001 events=get_capture=33333333;"
          "set_capture=22222222;activate=00000001;resource=00000045;"
          "base_dispatch=1:00000201:00000000:00000000;") ==
          std::string::npos) {
    return 24;
  }
  const auto mouse_up = find("mouse-up-left-armed");
  if (mouse_up == vectors.end() ||
      run(*mouse_up).find(
          "result=33445566 state=00000000 events=get_capture=55555555;"
          "read_state=00000001;activate=00000000;resource=00000067;"
          "notify=55555555:00000064:00000001:00000000;"
          "release_capture;base_dispatch=1:00000202:00000000:00000000;") ==
          std::string::npos) {
    return 25;
  }
  const auto parent_change = find("parent-notify-different");
  if (parent_change == vectors.end() ||
      run(*parent_change).find(
          "result=66778899 state=00000000 events=activate=00000000;"
          "resource=00000003;base_dispatch=1:00000215:00000000:00005555;") ==
          std::string::npos) {
    return 26;
  }
  const auto details_visible = find("item-details-visible");
  if (details_visible == vectors.end() ||
      run(*details_visible).find(
          "events=dlg_item=00000415:11111111;install_tracker=22222222;"
          "resource=00000008;format=0048e79c:0000002a:004a11bd;"
          "dlg_text=000003f8:11111111:F0048e79c:0000002a:004a11bd;"
          "item_name=00000005;dlg_text=000005af:11111111:N:00000005;"
          "record_byte=004a11bd:0000007b;"
          "global_u32=00492e14:00abcdef;"
          "move_image=00abcdef:0000007b;") == std::string::npos) {
    return 27;
  }
  const auto details_hidden = find("item-details-hidden");
  if (details_hidden == vectors.end() ||
      run(*details_hidden).find(
          "events=dlg_item=00000415:11111111;install_tracker=22222222;"
          "resource=00000008;format=0048e7a8:0000002a:00486ee8;"
          "dlg_text=000003f8:11111111:F0048e7a8:0000002a:00486ee8;"
          "dlg_item=000003f8:11111111;enable=22222222:00000000;"
          "global_u32=00492e14:00445566;"
          "move_image=00445566:00000068;") == std::string::npos) {
    return 28;
  }
  return 0;
}
