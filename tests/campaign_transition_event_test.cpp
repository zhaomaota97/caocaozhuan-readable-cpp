#include <caocao/native/campaign_transition_event.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

namespace {

constexpr std::size_t kImageBytes = 0x10000U;

struct Fixture {
  std::array<std::uint8_t, 0x20> record{};
  std::array<std::uint8_t, 2> coordinates{5U, 4U};
  std::array<std::uint8_t, kImageBytes> image{};
  std::int32_t camera_x{0};
  std::int32_t camera_y{0};
  std::uint8_t score{7U};
  std::uint8_t variant{0U};
  std::string trace;
};

Fixture fixture;

caocao::native::CampaignTransitionUnit __cdecl find_unit(
    std::uint32_t identity) noexcept {
  fixture.trace += "find=" + std::to_string(identity) + ";";
  if (identity != 0x9DU) return {};
  return {0x00U, fixture.record.data()};
}

void __cdecl initialize_resource(void* resource) noexcept {
  fixture.trace += "init;";
  *static_cast<std::uint32_t*>(resource) = 0U;
}

void __fastcall destroy_resource(void* resource, void*) noexcept {
  (void)resource;
  fixture.trace += "destroy;";
}

void __cdecl load_sprite(
    void* resource, const char* archive, std::int32_t index,
    std::uint8_t* pixels) noexcept {
  (void)resource;
  fixture.trace += "open=" + std::string(archive) + ":" +
                   std::to_string(index) + ":" +
                   std::to_string(pixels - fixture.image.data()) + ";";
}

std::uintptr_t __fastcall coordinates(const void*, void*) noexcept {
  return reinterpret_cast<std::uintptr_t>(fixture.coordinates.data());
}

std::uint8_t* __cdecl copy_coordinates(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  fixture.trace += "coordinates=" + std::to_string(source[0]) + "," +
                   std::to_string(source[1]) + ";";
  return destination;
}

void __fastcall set_origin(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  fixture.trace += "origin=" + std::to_string(x) + "," +
                   std::to_string(y) + ";";
}

std::int32_t __fastcall camera_x(const void*, void*) noexcept {
  return fixture.camera_x;
}

std::int32_t __fastcall camera_y(const void*, void*) noexcept {
  return fixture.camera_y;
}

std::uint8_t __fastcall score(const void*, void*) noexcept {
  return fixture.score;
}

std::uint8_t __fastcall variant(const void*, void*) noexcept {
  return fixture.variant;
}

std::uint8_t* __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  return fixture.image.data() + offset;
}

void __cdecl copy(
    void* destination, const void* source, std::uint32_t bytes) noexcept {
  const auto destination_offset =
      static_cast<std::uint8_t*>(destination) - fixture.image.data();
  const auto source_offset =
      static_cast<const std::uint8_t*>(source) - fixture.image.data();
  std::memcpy(destination, source, bytes);
  fixture.trace += "copy=" + std::to_string(source_offset) + ">" +
                   std::to_string(destination_offset) + ":" +
                   std::to_string(bytes) + ";";
}

void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  fixture.trace += "reverse=" + std::to_string(width) + "," +
                   std::to_string(rows) + ":" +
                   std::to_string(source - reinterpret_cast<std::uintptr_t>(
                                                fixture.image.data())) +
                   ">" +
                   std::to_string(destination -
                       reinterpret_cast<std::uintptr_t>(
                           fixture.image.data())) +
                   ";";
}

void __fastcall play_sound(
    void*, void*, std::int32_t sound, std::int32_t restart) noexcept {
  fixture.trace += "sound=" + std::to_string(sound) + "," +
                   std::to_string(restart) + ";";
}

void __cdecl retain_frame() noexcept {
  fixture.trace += "retain;";
}

void __cdecl release_frame() noexcept {
  fixture.trace += "release;";
}

void __fastcall set_deadline(void*, void*, std::uint32_t ticks) noexcept {
  fixture.trace += "deadline=" + std::to_string(ticks) + ";";
}

void __cdecl wait() noexcept {
  fixture.trace += "wait;";
}

void __cdecl draw_tile(std::int32_t x, std::int32_t y) noexcept {
  fixture.trace += "tile=" + std::to_string(x) + "," +
                   std::to_string(y) + ";";
}

void __cdecl render_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  fixture.trace += "render=" + std::to_string(x) + "," +
                   std::to_string(y) + "," + std::to_string(width) + "," +
                   std::to_string(height) + "," +
                   std::to_string(unit_index) + "@" +
                   std::to_string(pixels - fixture.image.data()) + ";";
}

void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept {
  fixture.trace += "bitmap=" + std::to_string(x) + "," +
                   std::to_string(y) + "," + std::to_string(width) + "," +
                   std::to_string(height) + "," +
                   std::to_string(pixels - fixture.image.data()) + "," +
                   std::to_string(surface_state) + ";";
}

void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  fixture.trace += "capture=" + std::to_string(x) + "," +
                   std::to_string(y) + "," + std::to_string(width) + "," +
                   std::to_string(height) + "," +
                   std::to_string(pixels - fixture.image.data()) + ";";
}

void __cdecl draw_map_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  fixture.trace += "map-unit=" + std::to_string(x) + "," +
                   std::to_string(y) + "," +
                   std::to_string(unit_index) + ";";
}

void __fastcall render_map(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  fixture.trace += "map=" + std::to_string(x) + "," +
                   std::to_string(y) + "," + std::to_string(width) + "," +
                   std::to_string(height) + ";";
}

void __fastcall refresh_map(void*, void*) noexcept {
  fixture.trace += "refresh;";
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

void reset() noexcept {
  fixture.record.fill(0U);
  fixture.record[0x0C] = 2U;
  fixture.coordinates = {5U, 4U};
  fixture.image.fill(0U);
  fixture.camera_x = 0U;
  fixture.camera_y = 0U;
  fixture.score = 7U;
  fixture.variant = 0U;
  fixture.trace.clear();
  install();
}

bool check(bool condition, const char* message) {
  if (!condition) std::cerr << message << '\n';
  return condition;
}

std::size_t count(const std::string& needle) noexcept {
  std::size_t total = 0U;
  for (std::size_t position = 0U;
       (position = fixture.trace.find(needle, position)) !=
           std::string::npos;
       position += needle.size()) {
    ++total;
  }
  return total;
}

void play(std::uint32_t event, std::uint32_t start = 1U,
          std::uint32_t finish = 1U) noexcept {
  caocao::native::play_campaign_transition_action_event(
      0x9DU, event, start, finish);
}

bool test_rejected_actions() {
  reset();
  caocao::native::play_campaign_transition_action_event(
      0x200U, 1U, 1U, 1U);
  if (!check(fixture.trace == "init;destroy;",
             "large action should only initialize and destroy")) return false;

  reset();
  caocao::native::play_campaign_transition_action_event(
      0xAAU, 1U, 1U, 1U);
  return check(fixture.trace == "init;find=170;destroy;",
               "missing unit should not invoke animation");
}

bool test_map_event() {
  reset();
  play(0U, 1U, 1U);
  return check(fixture.trace.find(
                   "origin=5,4;map=4,3,3,3;destroy;") !=
                   std::string::npos,
               "map event should refresh the native three-by-three region") &&
         check(fixture.trace.find("wait;") == std::string::npos,
               "map event must not run animation waits");
}

bool test_signed_camera_coordinates() {
  reset();
  fixture.camera_x = -0x30;
  fixture.camera_y = -0x60;
  play(1U, 0U, 0U);
  return check(
             fixture.trace.find("render=288,344,48,48,0@16384;") !=
                 std::string::npos,
             "camera pixels must use signed truncating division");
}

bool test_remaining_sprite_events() {
  reset();
  play(3U);
  if (!check(fixture.trace.find("open=UNIT_SPC.E5:7:26880;") !=
                 std::string::npos,
             "event three special archive missing") ||
      !check(fixture.trace.find("copy=33792>16384:2304;") !=
                 std::string::npos,
             "event three terrain frame copy mismatch") ||
      !check(fixture.trace.find("render=240,248,48,48,0@16384;") !=
                 std::string::npos,
             "event three sprite rectangle mismatch")) {
    return false;
  }

  reset();
  play(4U);
  if (!check(fixture.trace.find("open=UNIT_MOV.E5:7:26880;") !=
                 std::string::npos,
             "event four movement archive missing") ||
      !check(fixture.trace.find("copy=47616>16384:2304;") !=
                 std::string::npos,
             "event four terrain frame copy mismatch") ||
      !check(fixture.trace.find("render=240,248,48,48,0@16384;") !=
                 std::string::npos,
             "event four sprite rectangle mismatch")) {
    return false;
  }

  reset();
  play(10U);
  return check(fixture.trace.find("map-unit=240,248,0;") !=
                   std::string::npos,
               "special event first map-unit draw missing") &&
         check(fixture.trace.find(
                   "map-unit=240,248,0;release;deadline=2;wait;"
                   "retain;tile=5,4;render=240,244,48,48,0@16384;") !=
                   std::string::npos,
               "special event lifted sprite mismatch") &&
         check(fixture.trace.find(
                   "map=4,3,3,3;map-unit=240,248,0;") !=
                   std::string::npos,
               "special event final map refresh mismatch");
}

bool test_special_event() {
  reset();
  play(1U);
  return check(fixture.trace.find("open=UNIT_SPC.E5:7:26880;") !=
                   std::string::npos,
               "event one must load the score-selected special sprite") &&
         check(fixture.trace.find("copy=36096>16384:2304;") !=
                   std::string::npos,
               "event one terrain frame copy mismatch") &&
         check(fixture.trace.find("sound=8,1;retain;tile=5,4;") !=
                   std::string::npos,
               "event one sound or tile placement mismatch") &&
         check(fixture.trace.find("render=240,248,48,48,0@16384;") !=
                   std::string::npos,
               "event one sprite rectangle mismatch") &&
         check(count("deadline=8;wait;") == 2U,
               "event one start and finish delays mismatch");
}

bool test_space_variant_reverse() {
  reset();
  fixture.variant = 1U;
  play(2U);
  return check(fixture.trace.find("reverse=48,48:31488>16384;") !=
                   std::string::npos,
               "space variant one must reverse the 48x48 source");
}

bool test_attack_effect() {
  reset();
  fixture.variant = 1U;
  play(5U);
  return check(fixture.trace.find("reverse=64,64:59648>0;") !=
                   std::string::npos,
               "attack variant one row reversal mismatch") &&
         check(fixture.trace.find("render=232,240,64,64,0@0;") !=
                   std::string::npos,
               "attack effect rectangle mismatch");
}

bool test_single_attack_event() {
  reset();
  play(6U);
  return check(fixture.trace.find("open=UNIT_ATK.E5:7:26880;") !=
                   std::string::npos,
               "event six attack archive missing") &&
         check(fixture.trace.find("copy=43264>0:16384;") !=
                   std::string::npos,
               "event six attack frame copy mismatch") &&
         check(count("capture=") == 1U,
               "event six should capture the backdrop once") &&
         check(count("render=232,240,64,64,0@") == 4U,
               "event six should render four attack frames") &&
         check(count("deadline=1;wait;") == 4U,
               "event six per-frame timing mismatch") &&
         check(count("deadline=8;wait;") == 2U,
               "event six start and finish delays mismatch");
}

bool test_attack_rounds_and_refresh() {
  reset();
  play(7U);
  return check(count("capture=") == 1U,
               "event seven should capture the backdrop once") &&
         check(count("render=232,240,64,64,0@") == 8U,
               "event seven should render eight attack frames") &&
         check(fixture.trace.find("bitmap=232,240,64,64,18688,0;refresh;") !=
                   std::string::npos,
               "event seven should reuse the captured backdrop and refresh") &&
         check(count("deadline=8;wait;") == 2U,
               "event seven start and finish delays mismatch");
}

bool test_movement_and_charge() {
  reset();
  play(8U);
  const auto movement_frames =
      count("render=240,248,48,48,0@");
  if (!check(movement_frames == 16U,
             "movement event should render sixteen frames") ||
      !check(count("sound=6,1;") == 2U,
             "movement event sound count mismatch")) {
    std::cerr << "frames=" << movement_frames << " trace="
              << fixture.trace << '\n';
    return false;
  }

  reset();
  play(9U);
  return check(count("render=240,248,48,48,0@") == 6U,
               "charge event frame count mismatch") &&
         check(count("deadline=8;wait;") == 8U,
               "charge event timing count mismatch");
}

bool test_combined_events() {
  reset();
  play(11U);
  if (!check(fixture.trace.find("open=UNIT_MOV.E5:7:26880;") !=
                 std::string::npos,
             "event eleven movement archive missing") ||
      !check(fixture.trace.find("open=UNIT_SPC.E5:7:26880;") !=
                 std::string::npos,
             "event eleven special archive missing") ||
      !check(count("render=240,248,48,48,0@") == 10U,
             "event eleven should render nine frames and one final image") ||
      !check(count("deadline=8;wait;") == 0U,
             "event eleven must skip start and finish waits")) return false;

  reset();
  play(12U);
  return check(fixture.trace.find("open=UNIT_SPC.E5") ==
                   std::string::npos,
               "event twelve must not load the special archive") &&
         check(count("render=240,248,48,48,0@") == 5U,
               "event twelve frame count mismatch");
}

}  // namespace

int main() {
  if (!test_rejected_actions()) return 1;
  if (!test_map_event()) return 2;
  if (!test_signed_camera_coordinates()) return 3;
  if (!test_special_event()) return 4;
  if (!test_remaining_sprite_events()) return 5;
  if (!test_space_variant_reverse()) return 6;
  if (!test_attack_effect()) return 7;
  if (!test_single_attack_event()) return 8;
  if (!test_attack_rounds_and_refresh()) return 9;
  if (!test_movement_and_charge()) return 10;
  if (!test_combined_events()) return 11;
  return 0;
}
