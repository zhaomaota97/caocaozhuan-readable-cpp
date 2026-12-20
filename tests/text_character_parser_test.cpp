#include "support/text_character_parser_fixture.hpp"

#include <caocao/native/game_globals.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>

namespace {

using caocao::native::TextLayoutCursor;
using caocao::native::process_text_character_40edc0;
using caocao::native::reset_text_character_parser_dependencies;
using caocao::native::set_differential_global_value;
using caocao::native::text_character_parser_dependencies;

struct Capture {
  void* receiver = nullptr;
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t character = 0;
  std::uint32_t mode = 0;
  std::uint32_t result = 0;
  std::uint32_t notice = 0;
  std::uint32_t render_count = 0;
  std::uint32_t notice_count = 0;
};

Capture capture;

std::uint32_t __fastcall capture_render(
    void* receiver, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t character, std::uint32_t mode) noexcept {
  capture.receiver = receiver;
  capture.x = x;
  capture.y = y;
  capture.character = character;
  capture.mode = mode;
  ++capture.render_count;
  return capture.result;
}

void __cdecl capture_notice(std::uint32_t value) noexcept {
  capture.notice = value;
  ++capture.notice_count;
}

void check_impl(bool value, int line) {
  if (!value) {
    std::cerr << "check failed at line " << line << '\n';
    std::exit(1);
  }
}

#define check(value) check_impl((value), __LINE__)

TextLayoutCursor make_cursor() {
  TextLayoutCursor cursor{};
  cursor.surface.color = 0x12;
  cursor.cursor_x = 4;
  cursor.cursor_y = 20;
  cursor.left = 0;
  cursor.right = 159;
  cursor.bottom = 1000;
  cursor.line_start_x = 0;
  cursor.line_height = 18;
  capture = {};
  capture.result = 0x12345678U;
  text_character_parser_dependencies() = {
      &capture_render, &capture_notice};
  return cursor;
}

std::uint32_t parse(TextLayoutCursor& cursor, std::uint8_t character,
                    std::uint32_t mode = 0) {
  return process_text_character_40edc0(cursor, character, mode);
}

}  // namespace

int main() {
  const auto vectors = text_character_parser_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_character_parser.tsv");
  check(vectors.size() == 43U);
  for (const auto& vector : vectors) {
    const auto row = text_character_parser_test_support::run(vector);
    if (row.empty() || row.find("name=" + vector.name) == std::string::npos) {
      std::cerr << "invalid parser row: " << vector.name << '\n';
      return 11;
    }
  }

  {
    auto cursor = make_cursor();
    check(parse(cursor, 'A') == 0x12345678U);
    check(capture.receiver == &cursor && capture.render_count == 1U);
    check(capture.x == 4U && capture.y == 20U);
    check(capture.character == 'A' && capture.mode == 0U);
    check(cursor.cursor_x == 5U && cursor.parser_state == 0U);
    check(cursor.pending_character == 0U);
  }
  {
    auto cursor = make_cursor();
    check(parse(cursor, 0xA1U) == 0U);
    check(capture.render_count == 0U && cursor.cursor_x == 4U);
    check(cursor.pending_character == 0xA1U);
    check(parse(cursor, 0xB0U) == 0x12345678U);
    check(capture.render_count == 1U && capture.character == 0xA1B0U);
    check(cursor.pending_character == 0U && cursor.cursor_x == 6U);
  }
  {
    auto cursor = make_cursor();
    cursor.surface.surface_state = 0x40U;
    check(parse(cursor, 'A') == 0x12345678U);
    check(cursor.cursor_x == 6U);
  }
  {
    auto cursor = make_cursor();
    check(parse(cursor, 'A', 1U) == 0x12345678U);
    check(capture.mode == 1U && cursor.cursor_x == 8U);
  }
  {
    auto cursor = make_cursor();
    cursor.surface.surface_state = 0x20U;
    check(parse(cursor, 'A') == 0x12345678U);
    check(cursor.cursor_x == 4U && cursor.cursor_y == 38U);
  }
  {
    auto cursor = make_cursor();
    cursor.surface.surface_state = 0xE0U;
    check(parse(cursor, 'A') == 0x12345678U);
    check(cursor.cursor_y == 54U);
  }
  {
    auto cursor = make_cursor();
    cursor.right = 12U;
    cursor.cursor_x = 13U;
    cursor.line_start_x = 4U;
    check(parse(cursor, 'A') == 0x12345678U);
    check(capture.x == 4U && capture.y == 38U);
    check(cursor.cursor_x == 5U && cursor.cursor_y == 38U);
  }
  {
    auto cursor = make_cursor();
    cursor.right = 12U;
    cursor.cursor_x = 13U;
    cursor.line_start_x = 4U;
    cursor.pending_character = 0x21U;
    check(parse(cursor, 0x22U) == 0x12345678U);
    check(capture.x == 13U && capture.y == 20U);
    check(cursor.cursor_x == 15U && cursor.cursor_y == 20U);
  }
  {
    auto cursor = make_cursor();
    cursor.line_start_x = 5U;
    check(parse(cursor, '\n') == 0U);
    check(cursor.cursor_x == 5U && cursor.cursor_y == 38U);
    check(capture.render_count == 0U);
  }
  {
    auto cursor = make_cursor();
    check(parse(cursor, '\r') == 0U);
    check(cursor.cursor_x == 0U && cursor.cursor_y == 20U);
    check(capture.render_count == 0U);
  }
  {
    constexpr std::array<std::pair<std::uint8_t, std::uint32_t>, 9> commands{{
        {'=', 2U}, {'B', 8U}, {'C', 4U}, {'F', 9U}, {'G', 10U},
        {'M', 6U}, {'R', 5U}, {'W', 0U}, {'Z', 1U}}};
    for (const auto& [character, expected] : commands) {
      auto cursor = make_cursor();
      cursor.parser_state = 1U;
      capture = {};
      text_character_parser_dependencies() = {
          &capture_render, &capture_notice};
      check(parse(cursor, character) == 0U);
      check(cursor.parser_state == expected);
      check(capture.notice_count == (character == 'W' ? 1U : 0U));
      if (character == 'W') check(capture.notice == 1U);
    }
  }
  {
    auto cursor = make_cursor();
    cursor.surface.surface_state = 0xAAU;
    cursor.parser_state = 4U;
    set_differential_global_value(0x004B88B8U, 0U);
    set_differential_global_value(0x004B75C0U, 0U);
    set_differential_global_value(0x004B80E8U, 0U);
    set_differential_global_value(0x004B8408U, 0U);
    check(parse(cursor, 'A') == 0U);
    check(cursor.surface.color == 0x0AU);
    check(caocao::native::renderer_global_state_snapshot().
              secondary_color_4b80e8 == 0x1AU);
    check(cursor.parser_state == 0U);
  }

  reset_text_character_parser_dependencies();
  return 0;
}
