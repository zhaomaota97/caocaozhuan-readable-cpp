#include <caocao/native/select_and_run_neighbor_action.hpp>

#include <array>
#include <cstdint>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

struct Fixture {
  std::array<std::uint8_t, 0x30> actor{};
  std::array<std::array<std::uint8_t, 0x30>, 0x100> units{};
  std::array<std::uint8_t, 0x40> action_records{};
  std::string trace;
  std::uint8_t mask_80{};
  std::uint8_t mask_02{};
  std::uint8_t state{};
  std::uint8_t first_candidate{0xFF};
  std::uint8_t second_candidate{0xFF};
  std::uint32_t condition_index{};
  std::uint32_t condition_value{1};
  std::uint32_t target_field_10{1};
  std::uint32_t marker_present{};
  int expand_calls{};
};

Fixture fixture;

void event(const std::string& value) {
  fixture.trace += value + ';';
}

std::uint8_t* primary_block() noexcept {
  event("fill-primary");
  return nullptr;
}

std::uint8_t* offset_block() noexcept {
  event("fill-offset");
  return nullptr;
}

void fill(std::uint8_t*, std::uint32_t count,
          std::uint32_t value) noexcept {
  event("fill=" + std::to_string(count) + ',' + std::to_string(value));
}

std::uint8_t __fastcall record_class(const void*, void*) noexcept {
  event("record-class");
  return 0;
}

std::uint8_t __fastcall record_variant(
    const std::uint32_t*, void*) noexcept {
  event("record-variant");
  return 3;
}

std::uint8_t __fastcall expand(
    void*, void*, const std::uint8_t*, std::uint32_t mode,
    std::uint8_t flags, std::uint8_t blocked) noexcept {
  event("expand=" + std::to_string(mode) + ',' +
        std::to_string(flags) + ',' + std::to_string(blocked));
  return fixture.expand_calls++ == 0
      ? fixture.first_candidate : fixture.second_candidate;
}

std::uint32_t __fastcall mask(
    const void*, void*, std::uint32_t value) noexcept {
  event("mask=" + std::to_string(value));
  return value == 0x80U ? fixture.mask_80 : fixture.mask_02;
}

std::uint8_t __fastcall state(const void*, void*) noexcept {
  event("state");
  return fixture.state;
}

std::uint8_t* action_record(std::uint32_t index) noexcept {
  event("action-record=" + std::to_string(index));
  return fixture.action_records.data();
}

std::uint32_t __fastcall condition_index(
    const void*, void*, std::uint32_t index) noexcept {
  event("condition-index=" + std::to_string(index));
  return fixture.condition_index;
}

std::uint32_t condition_value(
    const void*, std::uint8_t index) noexcept {
  event("condition-value=" + std::to_string(index));
  return fixture.condition_value;
}

std::uint8_t* unit_record(std::uint32_t index) noexcept {
  event("unit-record=" + std::to_string(index));
  return fixture.units[index].data();
}

const std::uint8_t* coordinate(std::uint8_t index) noexcept {
  event("coordinate=" + std::to_string(index));
  return fixture.units[index].data() + 6;
}

void select_image(std::uint8_t unit, std::uint8_t mode) noexcept {
  event("select=" + std::to_string(unit) + ',' +
        std::to_string(mode));
}

void __fastcall update_panel(
    void*, void*, std::uint8_t mode, std::uint8_t unit,
    std::uint8_t selected) noexcept {
  event("update-panel=" + std::to_string(mode) + ',' +
        std::to_string(unit) + ',' + std::to_string(selected));
}

void __fastcall run_panel(
    void*, void*, std::uint8_t acting, std::uint8_t target) noexcept {
  event("run-panel=" + std::to_string(acting) + ',' +
        std::to_string(target));
}

std::uint32_t __fastcall field_10(const void*, void*) noexcept {
  event("field-10");
  return fixture.target_field_10;
}

std::uint32_t __fastcall marker(
    void*, void*, std::int32_t value) noexcept {
  event("marker=" + std::to_string(value));
  return fixture.marker_present;
}

void __fastcall set_bits(void*, void*, std::uint32_t value) noexcept {
  event("set=" + std::to_string(value));
}

void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh-map");
}

SelectAndRunNeighborActionDependencies dependencies() {
  return {
      &primary_block, &offset_block, &fill, &record_class,
      &record_variant, &expand, &mask, &state, &condition_index,
      &condition_value, &action_record, &unit_record, &coordinate,
      &select_image, &update_panel, &run_panel, &field_10,
      &marker, &set_bits, &refresh_map,
  };
}

void reset(
    std::uint8_t mask_80, std::uint8_t state_value,
    std::uint8_t first, std::uint8_t second,
    std::uint32_t condition, std::uint32_t target_field,
    std::uint32_t marker_value) {
  fixture = {};
  fixture.mask_80 = mask_80;
  fixture.state = state_value;
  fixture.first_candidate = first;
  fixture.second_candidate = second;
  fixture.condition_value = condition;
  fixture.target_field_10 = target_field;
  fixture.marker_present = marker_value;
  fixture.actor[0] = 0x12;
  fixture.actor[4] = 0x21;
  select_and_run_neighbor_action_dependencies() = dependencies();
}

bool expect(const char* name, const std::string& expected) {
  select_and_run_neighbor_action(
      fixture.actor.data(), nullptr);
  reset_select_and_run_neighbor_action_dependencies();
  if (fixture.trace == expected) return true;
  std::cerr << name << " mismatch\n";
  std::cerr << "expected: " << expected << '\n';
  std::cerr << "actual:   " << fixture.trace << '\n';
  return false;
}

}  // namespace

int main() {
  reset(1, 0, 5, 0xFF, 1, 1, 0);
  if (!expect(
          "high-mask",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;")) {
    return 1;
  }

  reset(0, 4, 5, 0xFF, 1, 1, 0);
  if (!expect(
          "blocked-state-before-condition",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;")) {
    return 2;
  }

  reset(0, 0, 5, 0xFF, 0, 1, 0);
  if (!expect(
          "condition-rejected",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;action-record=18;condition-index=0;"
          "condition-value=0;")) {
    return 3;
  }

  reset(0, 0, 5, 0xFF, 7, 1, 0);
  if (!expect(
          "target-has-value",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;action-record=18;condition-index=0;"
          "condition-value=0;mask=2;state;coordinate=5;select=33,5;"
          "update-panel=1,5,255;run-panel=33,5;unit-record=5;"
          "field-10;set=2;set=4;refresh-map;")) {
    return 4;
  }

  reset(0, 0, 5, 0xFF, 7, 0, 0);
  if (!expect(
          "marker-missing",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;action-record=18;condition-index=0;"
          "condition-value=0;mask=2;state;coordinate=5;select=33,5;"
          "update-panel=1,5,255;run-panel=33,5;unit-record=5;"
          "field-10;marker=46;set=2;set=4;refresh-map;")) {
    return 5;
  }

  reset(0, 0, 5, 0xFF, 7, 0, 1);
  if (!expect(
          "second-refresh-empty",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;action-record=18;condition-index=0;"
          "condition-value=0;mask=2;state;coordinate=5;select=33,5;"
          "update-panel=1,5,255;run-panel=33,5;unit-record=5;"
          "field-10;marker=46;fill-offset;fill=1600,255;"
          "record-variant;expand=3,0,0;set=2;set=4;"
          "refresh-map;")) {
    return 6;
  }

  reset(0, 0, 5, 9, 7, 0, 1);
  if (!expect(
          "second-target",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;action-record=18;condition-index=0;"
          "condition-value=0;mask=2;state;coordinate=5;select=33,5;"
          "update-panel=1,5,255;run-panel=33,5;unit-record=5;"
          "field-10;marker=46;fill-offset;fill=1600,255;"
          "record-variant;expand=3,0,0;select=33,9;"
          "run-panel=33,9;set=2;set=4;refresh-map;")) {
    return 7;
  }

  select_and_run_neighbor_action_dependencies() = dependencies();
  fixture = {};
  fixture.actor[0] = 0x12;
  fixture.actor[4] = 0x21;
  fixture.first_candidate = 5;
  fixture.mask_02 = 1;
  if (!expect(
          "bit-two-rejected",
          "fill-primary;fill=1600,255;record-class;record-variant;expand=3,0,0;"
          "mask=128;state;action-record=18;condition-index=0;"
          "condition-value=0;mask=2;")) {
    return 8;
  }

  return 0;
}
