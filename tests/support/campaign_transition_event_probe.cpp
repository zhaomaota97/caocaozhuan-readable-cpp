#include <caocao/native/campaign_transition_event.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::size_t kImageBytes = 0x20000U;

struct Vector {
  std::string name;
  std::uint32_t action = 0U;
  std::uint32_t event = 0U;
  std::uint32_t start = 0U;
  std::uint32_t finish = 0U;
  std::int32_t camera_x = 0;
  std::int32_t camera_y = 0;
  std::uint8_t score = 0U;
  std::uint8_t variant = 0U;
  std::uint8_t state = 0U;
  std::array<std::uint8_t, 2> coordinates{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x20> record{};
  std::array<std::uint8_t, kImageBytes> image{};
  bool found = false;
  std::string trace;
};

Fixture fixture;

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex;
  stream.width(8);
  stream.fill('0');
  stream << value;
  return stream.str();
}

void event(const std::string& value) {
  fixture.trace += value + ';';
}

caocao::native::CampaignTransitionUnit __cdecl find_unit(
    std::uint32_t identity) noexcept {
  if (identity != fixture.vector.action) return {};
  fixture.found = true;
  event("find=" + hex32(identity));
  return {0x00U, fixture.record.data()};
}

void __cdecl initialize_resource(void* resource) noexcept {
  *static_cast<std::uint32_t*>(resource) = 0U;
  event("init");
}

void __fastcall destroy_resource(void* resource, void*) noexcept {
  *static_cast<std::uint32_t*>(resource) = 0U;
  event("destroy");
}

void __cdecl load_sprite(
    void*, const char* archive, std::int32_t index,
    std::uint8_t* pixels) noexcept {
  event("open=" + std::string(archive) + ':' + std::to_string(index) + ':' +
        hex32(static_cast<std::uint32_t>(pixels - fixture.image.data())));
}

std::uintptr_t __fastcall coordinates(const void*, void*) noexcept {
  return reinterpret_cast<std::uintptr_t>(fixture.vector.coordinates.data());
}

std::uint8_t* __cdecl copy_coordinates(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("coords=" + std::to_string(source[0]) + ',' +
        std::to_string(source[1]));
  return destination;
}

void __fastcall set_origin(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  event("origin=" + std::to_string(x) + ',' + std::to_string(y));
}

std::int32_t __fastcall camera_x(const void*, void*) noexcept {
  return fixture.vector.camera_x;
}

std::int32_t __fastcall camera_y(const void*, void*) noexcept {
  return fixture.vector.camera_y;
}

std::uint8_t __fastcall score(const void*, void*) noexcept {
  return fixture.vector.score;
}

std::uint8_t __fastcall variant(const void*, void*) noexcept {
  return fixture.vector.variant;
}

std::uint8_t* __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  return fixture.image.data() + offset;
}

std::uint32_t pointer_tag(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(pointer) - fixture.image.data());
}

void __cdecl copy(
    void* destination, const void* source, std::uint32_t bytes) noexcept {
  std::memcpy(destination, source, bytes);
  event("copy=" + hex32(pointer_tag(source)) + '>' +
        hex32(pointer_tag(destination)) + ':' + hex32(bytes));
}

void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  event("reverse=" + std::to_string(width) + ',' +
        std::to_string(rows) + ':' +
        hex32(static_cast<std::uint32_t>(
            source - reinterpret_cast<std::uintptr_t>(fixture.image.data()))) +
        '>' +
        hex32(static_cast<std::uint32_t>(
            destination -
            reinterpret_cast<std::uintptr_t>(fixture.image.data()))));
}

void __fastcall play_sound(
    void*, void*, std::int32_t sound, std::int32_t restart) noexcept {
  event("sound=" + std::to_string(sound) + ',' + std::to_string(restart));
}

void __cdecl retain_frame() noexcept {
  event("retain");
}

void __cdecl release_frame() noexcept {
  event("release");
}

void __fastcall set_deadline(void*, void*, std::uint32_t ticks) noexcept {
  event("deadline=" + std::to_string(ticks));
}

void __cdecl wait() noexcept {
  event("wait");
}

void __cdecl draw_tile(std::int32_t x, std::int32_t y) noexcept {
  event("tile=" + std::to_string(x) + ',' + std::to_string(y));
}

void __cdecl render_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  event("render=" + std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(width) + ',' + std::to_string(height) + ',' +
        std::to_string(unit_index) + '@' + hex32(pointer_tag(pixels)));
}

void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept {
  event("bitmap=" + std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(width) + ',' + std::to_string(height) + '@' +
        hex32(pointer_tag(pixels)) + ':' +
        std::to_string(surface_state));
}

void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  event("capture=" + std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(width) + ',' + std::to_string(height) + '@' +
        hex32(pointer_tag(pixels)));
}

void __cdecl draw_map_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  event("map-unit=" + std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(unit_index));
}

void __fastcall render_map(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  event("map=" + std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(width) + ',' + std::to_string(height));
}

void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh");
}

void install() noexcept {
  auto& dependencies =
      caocao::native::campaign_transition_event_dependencies();
  dependencies.map = reinterpret_cast<void*>(0x10000000U);
  dependencies.container = reinterpret_cast<void*>(0x20000000U);
  dependencies.sound_state = reinterpret_cast<void*>(0x30000000U);
  dependencies.timing_state = reinterpret_cast<void*>(0x40000000U);
  dependencies.find_unit = &find_unit;
  dependencies.initialize_resource = &initialize_resource;
  dependencies.destroy_resource = &destroy_resource;
  dependencies.load_sprite = &load_sprite;
  dependencies.coordinates = &coordinates;
  dependencies.copy_coordinates = &copy_coordinates;
  dependencies.set_origin = &set_origin;
  dependencies.camera_x = &camera_x;
  dependencies.camera_y = &camera_y;
  dependencies.score = &score;
  dependencies.variant = &variant;
  dependencies.lookup = &lookup;
  dependencies.copy = &copy;
  dependencies.reverse_rows = &reverse_rows;
  dependencies.play_sound = &play_sound;
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait = &wait;
  dependencies.draw_tile = &draw_tile;
  dependencies.render_unit = &render_unit;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.capture = &capture;
  dependencies.draw_map_unit = &draw_map_unit;
  dependencies.render_map = &render_map;
  dependencies.refresh_map = &refresh_map;
}

std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 12> columns{};
    for (auto& column : columns) {
      std::getline(fields, column, '\t');
    }
    Vector vector;
    vector.name = columns[0];
    vector.action = parse_hex(columns[1]);
    vector.event = parse_hex(columns[2]);
    vector.start = parse_hex(columns[3]);
    vector.finish = parse_hex(columns[4]);
    vector.camera_x = static_cast<std::int32_t>(parse_hex(columns[5]));
    vector.camera_y = static_cast<std::int32_t>(parse_hex(columns[6]));
    vector.score = static_cast<std::uint8_t>(parse_hex(columns[7]));
    vector.variant = static_cast<std::uint8_t>(parse_hex(columns[8]));
    vector.state = static_cast<std::uint8_t>(parse_hex(columns[9]));
    const auto coordinate = parse_hex(columns[10]);
    vector.coordinates = {
        static_cast<std::uint8_t>(coordinate),
        static_cast<std::uint8_t>(coordinate >> 8U)};
    vectors.push_back(vector);
  }
  return vectors;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "usage: campaign_transition_event_probe vectors.tsv\n";
    return 2;
  }
  install();
  for (const auto& vector : load_vectors(argv[1])) {
    fixture.vector = vector;
    fixture.record.fill(0U);
    fixture.record[0x0C] = vector.state;
    fixture.image.fill(0U);
    fixture.found = false;
    fixture.trace.clear();
    caocao::native::play_campaign_transition_action_event(
        vector.action, vector.event, vector.start, vector.finish);
    std::cout << "name=" << vector.name << " trace=" << fixture.trace
              << '\n';
  }
  return 0;
}
