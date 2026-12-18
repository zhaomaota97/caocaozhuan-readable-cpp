#include <caocao/native/text_layout_cursor.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using caocao::native::TextLayoutCursor;

struct Vector {
  std::string name;
  std::string operation;
  TextLayoutCursor cursor;
  std::uint32_t argument_x{0};
  std::uint32_t argument_y{0};
};

void write_u32(std::uint8_t* bytes, std::size_t offset,
               std::uint32_t value) {
  for (unsigned i = 0; i < 4; ++i) {
    bytes[offset + i] = static_cast<std::uint8_t>(value >> (i * 8));
  }
}

void print_snapshot(const Vector& vector, std::uint32_t decimal_result = 0,
                    const std::uint8_t* decimal_output = nullptr,
                    std::uint32_t decimal_offset = 0) {
  std::uint8_t bytes[0x40]{};
  write_u32(bytes, 0x04, vector.cursor.cursor_x);
  write_u32(bytes, 0x08, vector.cursor.cursor_y);
  write_u32(bytes, 0x0C, vector.cursor.left);
  write_u32(bytes, 0x10, vector.cursor.right);
  write_u32(bytes, 0x14, vector.cursor.top);
  write_u32(bytes, 0x18, vector.cursor.bottom);
  write_u32(bytes, 0x1C, vector.cursor.line_start_x);
  write_u32(bytes, 0x20, vector.cursor.shadow_index);
  bytes[0x24] = vector.cursor.line_height;
  write_u32(bytes, 0x34, vector.cursor.shadow_enabled);
  write_u32(bytes, 0x38, vector.cursor.render_mode);

  std::cout << std::dec << std::setfill(' ')
            << vector.name << '\t' << vector.operation << '\t'
            << vector.cursor.cursor_x << '\t' << vector.cursor.cursor_y << '\t'
            << vector.cursor.line_start_x << '\t';
  std::cout << std::hex << std::setfill('0');
  for (std::uint8_t byte : bytes) {
    std::cout << std::setw(2) << static_cast<unsigned>(byte);
  }
  if (decimal_output != nullptr) {
    std::cout << std::dec << '\t' << decimal_result << '\t'
              << decimal_offset;
    for (std::size_t index = 0; index < 64; ++index) {
      std::cout << std::hex << std::setw(2)
                << static_cast<unsigned>(decimal_output[index]);
    }
    std::cout << std::dec;
  }
  std::cout << '\n';
}

}  // namespace

int main(int argc, char* argv[]) {
  if (argc != 2) return 2;
  std::ifstream input(argv[1]);
  if (!input) return 2;
  std::string header;
  std::getline(input, header);
  std::string line;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    Vector vector;
    std::istringstream fields(line);
    fields >> vector.name >> vector.operation;
    fields >> vector.cursor.cursor_x >> vector.cursor.cursor_y;
    fields >> vector.cursor.left >> vector.cursor.right;
    fields >> vector.cursor.top >> vector.cursor.bottom;
    fields >> vector.cursor.line_start_x;
    unsigned line_height = 0;
    fields >> line_height >> vector.argument_x >> vector.argument_y;
    if (!fields) return 2;
    vector.cursor.line_height = static_cast<std::uint8_t>(line_height);
    const bool is_decimal = vector.operation.size() >= 9 &&
        vector.operation[0] == 'd' && vector.operation[1] == 'e' &&
        vector.operation[2] == 'c' && vector.operation[3] == 'i' &&
        vector.operation[4] == 'm' && vector.operation[5] == 'a' &&
        vector.operation[6] == 'l' && vector.operation[7] == '_';
    const bool is_signed_decimal =
        is_decimal && vector.operation[8] == 's';
    if (is_decimal) {
      std::array<std::uint8_t, 64> output{};
      output.fill(0xCC);
      std::uint8_t* cursor = output.data();
      std::uint32_t result = 0;
      if (is_signed_decimal) {
        result = caocao::native::write_signed_decimal_digits_40e499(
            &cursor, static_cast<std::int32_t>(vector.argument_x));
      } else {
        result = caocao::native::write_unsigned_decimal_digits_40e501(
            &cursor, vector.argument_x);
      }
      print_snapshot(vector, result, output.data(),
                     static_cast<std::uint32_t>(cursor - output.data()));
      continue;
    }
    if (vector.operation[0] == 'm' && vector.operation[5] == 'x') {
      caocao::native::move_text_x(vector.cursor, vector.argument_x);
    } else if (vector.operation[0] == 'm' && vector.operation[5] == 'y') {
      caocao::native::move_text_y(vector.cursor, vector.argument_y);
    } else if (vector.operation[0] == 'm' && vector.operation[5] == 't') {
      caocao::native::move_text_to(vector.cursor, vector.argument_x,
                                   vector.argument_y);
    } else if (vector.operation[0] == 'l') {
      caocao::native::move_text_line_start_x(vector.cursor,
                                             vector.argument_x);
    } else if (vector.operation[0] == 'a') {
      caocao::native::advance_text_line(vector.cursor);
    } else if (vector.operation[0] == 'r') {
      caocao::native::reset_text_right_limit(vector.cursor);
    } else if (vector.operation[4] == 'l') {
      caocao::native::set_text_line_height(vector.cursor,
                                           vector.argument_x);
    } else if (vector.operation[4] == 'r' &&
               vector.operation[5] == 'i') {
      caocao::native::set_text_right_limit(vector.cursor,
                                           vector.argument_x);
    } else if (vector.operation[4] == 'r') {
      caocao::native::set_text_render_mode(vector.cursor,
                                           vector.argument_x);
    } else if (vector.operation[11] == 'i') {
      caocao::native::set_text_shadow_index(vector.cursor,
                                            vector.argument_x);
    } else if (vector.operation[11] == 'e') {
      caocao::native::set_text_shadow_enabled(vector.cursor,
                                              vector.argument_x);
    } else {
      return 2;
    }
    print_snapshot(vector);
  }
  return 0;
}
