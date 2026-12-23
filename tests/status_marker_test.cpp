#include <caocao/native/status_marker.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

constexpr std::uint32_t kWidth = 5U;
constexpr std::uint32_t kHeight = 4U;
constexpr std::size_t kCells = kWidth * kHeight;
constexpr std::uint8_t kEmpty = 0xFFU;

struct Fixture {
  std::array<caocao::native::StatusMarkerRecord,
             caocao::native::kStatusMarkerCapacity>
      records{};
  std::array<std::uint8_t, kCells> object_cells{};
  std::array<std::uint8_t, kCells> marker_cells{};
  std::array<std::uint8_t, kCells * 0x900U> terrain_cells{};
  std::array<std::uint8_t, 9U * 0x900U> effect_tiles{};
  std::array<std::uint32_t, 65> resource{};
  std::uint32_t camera_slot_1{0};
  std::uint32_t camera_slot_2{0};
  std::array<std::uint32_t, 2> sound_state{};
  std::uint16_t input_word{0};
  std::string trace;
  int force_sound_restart{0};
};

Fixture fixture;

caocao::native::StatusMarkerView __cdecl view() noexcept {
  return {
      fixture.records.data(),
      fixture.object_cells.data(),
      fixture.marker_cells.data(),
      fixture.terrain_cells.data(),
      fixture.effect_tiles.data(),
      kWidth,
      kHeight,
  };
}

void __fastcall set_origin(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  fixture.trace += "origin=" + std::to_string(x) + "," +
                   std::to_string(y) + ";";
}

std::uint32_t __fastcall camera_x(
    const void*, void*) noexcept {
  return fixture.camera_slot_1;
}

std::uint32_t __fastcall camera_y(
    const void*, void*) noexcept {
  return fixture.camera_slot_2;
}

void* __cdecl clear_resource(void* resource) noexcept {
  fixture.trace += "clear;";
  auto* const words = static_cast<std::uint32_t*>(resource);
  words[0] = 0U;
  return resource;
}

bool __cdecl open_resource(void*, const char* path) noexcept {
  fixture.trace += std::string("open=") + path + ";";
  return true;
}

std::uint32_t __cdecl decompress_resource(
    void*, std::int32_t index, std::uint8_t* output) noexcept {
  fixture.trace += "decompress=" + std::to_string(index) + ";";
  for (std::size_t i = 0; i < 9U * 0x900U; ++i) {
    output[i] = static_cast<std::uint8_t>(index + 1);
  }
  return 1U;
}

std::uint32_t __fastcall close_resource(
    std::uint32_t*) noexcept {
  fixture.trace += "close;";
  return 1U;
}

std::uint32_t __fastcall destroy_resource(
    std::uint32_t*, void*) noexcept {
  fixture.trace += "destroy;";
  return 1U;
}

void __fastcall play_sound(
    void*, void*, std::int32_t sound, std::int32_t restart) noexcept {
  fixture.trace += "sound=" + std::to_string(sound) + "," +
                   std::to_string(restart) + ";";
}

void __cdecl set_deadline(std::uint32_t amount) noexcept {
  fixture.trace += "deadline=" + std::to_string(amount) + ";";
}

void __cdecl wait() noexcept {
  fixture.trace += "wait;";
}

void __fastcall refresh(
    void*, void*, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  fixture.trace += "refresh=" + std::to_string(x) + "," +
                   std::to_string(y) + "," + std::to_string(width) +
                   "," + std::to_string(height) + ";";
}

std::uint16_t __cdecl input_word() noexcept {
  return fixture.input_word;
}

void install() noexcept {
  caocao::native::status_marker_dependencies() = {
      &view,
      nullptr,
      &set_origin,
      &camera_x,
      &camera_y,
      fixture.resource.data(),
      fixture.sound_state.data(),
      &clear_resource,
      &open_resource,
      &decompress_resource,
      &close_resource,
      &destroy_resource,
      &play_sound,
      &set_deadline,
      &wait,
      &refresh,
      &input_word,
  };
}

void reset() noexcept {
  fixture.records.fill({kEmpty, kEmpty, kEmpty, kEmpty, kEmpty});
  fixture.object_cells.fill(0x20U);
  fixture.marker_cells.fill(0x00U);
  fixture.terrain_cells.fill(0x00U);
  fixture.effect_tiles.fill(0x00U);
  fixture.resource.fill(0U);
  fixture.camera_slot_1 = 0U;
  fixture.camera_slot_2 = 0U;
  fixture.input_word = 0U;
  fixture.trace.clear();
  install();
}

bool check(bool condition, const char* message) {
  if (!condition) std::cerr << message << '\n';
  return condition;
}

std::size_t index(std::uint8_t x, std::uint8_t y) noexcept {
  return static_cast<std::size_t>(x) +
         static_cast<std::size_t>(y) * kWidth;
}

bool test_low_flag_placement() {
  reset();
  caocao::native::place_status_marker(2U, 1U, 0x99U, 0U, 1, 0);
  const auto& record = fixture.records[0];
  return check(record.x == 2U && record.y == 1U &&
                   record.marker == 0x1AU && record.flag == 0U &&
                   record.original == 0x20U,
               "low flag placement record mismatch") &&
         check(fixture.object_cells[index(2U, 1U)] == 0x1AU,
               "low flag placement object cell mismatch") &&
         check(fixture.marker_cells[index(2U, 1U)] == 0U,
               "low flag placement marker layer mismatch") &&
         check(fixture.trace.find("sound=19,0;") != std::string::npos &&
                   fixture.trace.find("deadline=1;") != std::string::npos &&
                   fixture.trace.find("refresh=2,1,1,1;") != std::string::npos,
               "low flag placement side effects mismatch");
}

bool test_flags_one_and_two() {
  reset();
  caocao::native::place_status_marker(1U, 1U, 0x77U, 1U, 0, 0);
  if (!check(fixture.records[0].marker == 0x1BU &&
                 fixture.records[0].flag == 1U,
             "flag one marker mismatch")) return false;
  reset();
  caocao::native::place_status_marker(1U, 1U, 0x77U, 2U, 0, 0);
  return check(fixture.records[0].marker == 0x1BU &&
                   fixture.records[0].flag == 2U &&
                   fixture.trace.find("sound=19,0;") != std::string::npos,
               "flag two marker mismatch");
}

bool test_effect_placement() {
  reset();
  fixture.terrain_cells.fill(0U);
  for (std::size_t cell = 0; cell < kCells; ++cell) {
    for (std::size_t byte = 0; byte < 0x900U; ++byte) {
      fixture.terrain_cells[cell * 0x900U + byte] =
          static_cast<std::uint8_t>(cell + byte);
    }
  }
  caocao::native::place_status_marker(2U, 1U, 0x0FU, 4U, 0, 0);
  const auto in_bounds_cell = index(1U, 0U) * 0x900U;
  return check(fixture.trace.find("decompress=0;") != std::string::npos,
               "effect placement decompression index mismatch") &&
         check(fixture.trace.find("sound=15,0;") != std::string::npos,
               "effect placement sound mismatch") &&
         check(fixture.effect_tiles[0] == fixture.terrain_cells[in_bounds_cell],
               "effect placement first copied tile mismatch") &&
         check(fixture.trace.find("refresh=1,0,3,3;") != std::string::npos,
               "effect placement refresh mismatch");
}

bool test_effect_marker_wait_paths() {
  reset();
  fixture.input_word = 0x1000U;
  caocao::native::place_status_marker(2U, 1U, 0x11U, 4U, 0, 0);
  if (!check(fixture.trace.find("sound=18,0;") != std::string::npos &&
                 fixture.trace.find("deadline=30;") != std::string::npos &&
                 fixture.trace.find("deadline=50;") == std::string::npos,
             "isolated 0x11 effect waits mismatch")) {
    std::cerr << fixture.trace << '\n';
    return false;
  }

  reset();
  fixture.input_word = 0x1000U;
  fixture.object_cells[index(3U, 1U)] = 0x11U;
  caocao::native::place_status_marker(2U, 1U, 0x11U, 4U, 0, 0);
  return check(fixture.trace.find("sound=18,0;") == std::string::npos &&
                   fixture.trace.find("deadline=30;") == std::string::npos &&
                   fixture.trace.find("deadline=50;") != std::string::npos,
               "adjacent 0x11 effect waits mismatch");
}

bool test_low_removal_and_miss() {
  reset();
  caocao::native::place_status_marker(2U, 1U, 0x99U, 2U, 0, 1);
  const auto original = fixture.records[0].original;
  fixture.trace.clear();
  caocao::native::remove_status_marker(2U, 1U, 2U, 0);
  if (!check(fixture.object_cells[index(2U, 1U)] == original,
             "low removal object restore mismatch") ||
      !check(fixture.marker_cells[index(2U, 1U)] == kEmpty,
             "low removal marker layer mismatch") ||
      !check(fixture.records[0].flag == kEmpty,
             "low removal record reset mismatch")) return false;

  fixture.trace.clear();
  caocao::native::remove_status_marker(4U, 3U, 8U, 0);
  return check(fixture.trace.empty(), "removal miss changed state");
}

bool test_effect_removal_and_adjacent_sound() {
  reset();
  fixture.records[0] = {2U, 1U, 0x11U, 0x44U, 4U};
  fixture.object_cells[index(2U, 1U)] = 0x11U;
  fixture.object_cells[index(3U, 1U)] = 0x11U;
  fixture.input_word = 0x1000U;
  caocao::native::remove_status_marker(2U, 1U, 4U, 1);
  if (!check(fixture.trace.find("decompress=1;") != std::string::npos,
             "effect removal decompression index mismatch")) {
    std::cerr << fixture.trace << '\n';
    return false;
  }
  const bool has_expected_wait =
      fixture.trace.find("sound=18,0;") != std::string::npos &&
      fixture.trace.find("deadline=30;") != std::string::npos &&
      fixture.trace.find("deadline=50;") == std::string::npos;
  if (!has_expected_wait) std::cerr << fixture.trace << '\n';
  return check(fixture.trace.find("origin=2,1;") != std::string::npos,
               "effect removal origin mismatch") &&
         check(has_expected_wait,
               "effect removal adjacent wait mismatch") &&
         check(fixture.object_cells[index(2U, 1U)] == 0x44U,
               "effect removal object restore mismatch") &&
         check(fixture.records[0].x == kEmpty && fixture.records[0].flag == kEmpty,
               "effect removal record reset mismatch");
}

bool test_full_table_and_origin_camera_arithmetic() {
  reset();
  for (auto& record : fixture.records) record.flag = 0U;
  caocao::native::place_status_marker(2U, 1U, 0x11U, 4U, 1, 0);
  if (!check(fixture.trace.empty(), "full table changed state")) return false;

  reset();
  fixture.camera_slot_1 = 0x30U;
  fixture.camera_slot_2 = 0x30U;
  caocao::native::place_status_marker(2U, 1U, 0x0FU, 4U, 0, 0);
  return check(fixture.trace.find("refresh=0,0,3,3;") != std::string::npos,
               "camera-relative origin arithmetic mismatch");
}

bool test_selected_record_overwrite() {
  reset();
  fixture.records[0] = {2U, 1U, 0x33U, 0x22U, 9U};
  caocao::native::place_status_marker(2U, 1U, 0x0FU, 4U, 0, 1);
  return check(fixture.records[0].marker == 0x0FU &&
                   fixture.records[0].original == 0x20U,
               "matching record was not overwritten");
}

}  // namespace

int main() {
  if (!test_low_flag_placement() ||
      !test_flags_one_and_two() ||
      !test_effect_placement() ||
      !test_effect_marker_wait_paths() ||
      !test_low_removal_and_miss() ||
      !test_effect_removal_and_adjacent_sound() ||
      !test_full_table_and_origin_camera_arithmetic() ||
      !test_selected_record_overwrite()) {
    return 1;
  }
  caocao::native::reset_status_marker_dependencies();
  std::cout << "PASS: status marker placement and removal\n";
  return 0;
}
