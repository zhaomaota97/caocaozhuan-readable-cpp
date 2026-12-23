#include <caocao/native/session_detail_background.hpp>

#include <array>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace native = caocao::native;
namespace {

struct Vector {
  std::string name;
  std::int32_t control_id;
  native::SessionDetailRectangle rectangle;
  std::uintptr_t device_context;
};

constexpr std::array<char, 2> text_a = {'a', 0};
constexpr std::array<char, 2> text_b = {'b', 0};
constexpr std::array<char, 2> text_c = {'c', 0};
constexpr std::array<char, 2> text_d = {'d', 0};
constexpr std::array<char, 2> text_e = {'e', 0};
constexpr std::array<char, 2> text_f = {'f', 0};
constexpr std::array<char, 2> text_g = {'g', 0};
constexpr std::array<char, 2> text_h = {'h', 0};
std::array<const char*, 8> control_texts = {{
    text_a.data(), text_b.data(), text_c.data(), text_d.data(),
    text_e.data(), text_f.data(), text_g.data(), text_h.data()}};
std::string events;

native::SessionDetailRectangle current_rectangle{};
std::int32_t current_control_id = 0;

std::int32_t __stdcall client_rectangle(
    void*, native::SessionDetailRectangle* rectangle) noexcept {
  *rectangle = current_rectangle;
  return 1;
}

std::int32_t __stdcall control_identifier(void*) noexcept {
  return current_control_id;
}

std::string hex(std::uintptr_t value) {
  std::ostringstream output;
  output << std::hex << std::setw(8) << std::setfill('0')
         << static_cast<std::uint32_t>(value);
  return output.str();
}

void __fastcall render(
    void* render_block, void*, void* device_context,
    native::SessionDetailRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  int text_index = -1;
  for (std::size_t index = 0; index < control_texts.size(); ++index) {
    if (text == control_texts[index]) text_index = static_cast<int>(index);
  }
  std::ostringstream output;
  output << 'r' << hex(reinterpret_cast<std::uintptr_t>(render_block))
         << ':' << hex(reinterpret_cast<std::uintptr_t>(device_context))
         << ':' << rectangle->left << ',' << rectangle->top << ','
         << rectangle->right << ',' << rectangle->bottom << ':' << 'T'
         << text_index << ':' << hex(mode);
  events = output.str();
}

std::uint32_t parse_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string header;
  std::getline(input, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::replace(line.begin(), line.end(), '\t', ' ');
    std::istringstream row(line);
    Vector vector{};
    std::string left, top, right, bottom, dc;
    row >> vector.name >> std::hex >> vector.control_id >> left >> top >>
        right >> bottom >> dc;
    vector.rectangle = {static_cast<std::int32_t>(parse_u32(left)),
                        static_cast<std::int32_t>(parse_u32(top)),
                        static_cast<std::int32_t>(parse_u32(right)),
                        static_cast<std::int32_t>(parse_u32(bottom))};
    vector.device_context = parse_u32(dc);
    vectors.push_back(vector);
  }
  return vectors;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  native::session_detail_background_dependencies() = {
      &client_rectangle, &control_identifier, &render, control_texts.data()};
  std::array<std::uint8_t, 0x214> object{};
  const auto base = reinterpret_cast<std::uintptr_t>(object.data());
  for (const auto& vector : load_vectors(argv[1])) {
    current_rectangle = vector.rectangle;
    current_control_id = vector.control_id;
    events = 'z';
    native::paint_session_detail_background(
        object.data(), nullptr,
        reinterpret_cast<void*>(vector.device_context),
        reinterpret_cast<void*>(0x11110000U));
    if (events.size() > 1 && events[0] == 'r' && events[1] != 'z') {
      const auto colon = events.find(':', 1);
      const auto block = std::stoul(events.substr(1, colon - 1), nullptr, 16);
      events = events.substr(1, colon - 1) == hex(base + 0x114U)
          ? events
          : events;
      for (const auto offset : {0x114U, 0x134U, 0x154U, 0x174U,
                                0x194U, 0x1b4U, 0x1d4U, 0x1f4U}) {
        if (block == base + offset) {
          events = 'o' + std::to_string(offset) + events.substr(colon);
          break;
        }
      }
    }
    std::cout << vector.name << '|' << events << '\n';
  }
  native::reset_session_detail_background_dependencies();
  return 0;
}
