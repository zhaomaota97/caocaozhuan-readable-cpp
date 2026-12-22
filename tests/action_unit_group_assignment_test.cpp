#include <action_unit_group_assignment_fixture.hpp>

#include <iostream>

namespace {

using namespace action_unit_group_assignment_test_support;

std::string expected(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.source_configuration_seen = false;
  current.free_configuration_seen = false;

  auto* const unit = find_unit(vector.identity);
  auto* const roster_record = roster(vector.identity);
  std::uint32_t* free_record = nullptr;
  const auto byte_group = static_cast<std::uint8_t>(vector.group);

  if (read_roster_group(roster_record, nullptr) == byte_group) {
    current.events += "result=00000001;";
    return current.events;
  }
  if (vector.found == 0U) {
    current.events += "result=ffffffff;";
    return current.events;
  }
  if (configuration(unit, nullptr) == 3U) {
    write_roster_group(roster_record, nullptr, byte_group);
    current.events += "result=00000001;";
    return current.events;
  }

  const auto unit_group = identity_group(unit, nullptr);
  if (unit_group != 0U && byte_group == 0U) {
    free_record = reinterpret_cast<std::uint32_t*>(unit);
  } else {
    const std::uint32_t first = unit_group != 0U ? 0x23U : 0U;
    const std::uint32_t limit = unit_group != 0U ? 0x73U : 0x23U;
    for (std::uint32_t index = first; index < limit; ++index) {
      auto* const candidate = unit_record(index);
      if (configuration(candidate, nullptr) == 0U) {
        free_record = reinterpret_cast<std::uint32_t*>(candidate);
        break;
      }
    }
  }

  if (free_record == nullptr) {
    reset_unit(unit, nullptr, 0U, 0U);
    write_roster_group(roster_record, nullptr, byte_group);
    current.events += "result=ffffffff;";
    return current.events;
  }

  write_roster_group(roster_record, nullptr, byte_group);
  if (configuration(unit, nullptr) == 2U) {
    (void)refresh_source_form(unit, nullptr);
  }
  if (free_record != reinterpret_cast<std::uint32_t*>(unit)) {
    (void)copy_unit_record(free_record, nullptr, unit);
    const auto value = read_unit_byte(unit, nullptr);
    initialize_unit_record(unit, value);
    store_unit_byte(unit, nullptr, 0U);
  }

  if (identity_group(free_record, nullptr) == 0U) {
    const auto state = available_state();
    choose_unit_mode(
        free_record, nullptr,
        state == static_cast<std::uint32_t>(byte_group) ? 2U : 3U);
  } else {
    choose_unit_mode(free_record, nullptr, byte_group == 0U ? 0U : 1U);
  }

  (void)refresh_unit_image(free_record, nullptr);
  if (configuration(free_record, nullptr) == 2U) {
    (void)refresh_unit_map(free_record, nullptr);
    if (byte_group == 0U) {
      store_unit_status(free_record, nullptr, 7U);
    }
    (void)initialize_map(nullptr, nullptr);
  }
  current.events += "result=00000001;";
  return current.events;
}

}  // namespace

int main() {
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_group_assignment.tsv");
  if (vectors.size() != 11U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto want = expected(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == want) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n'
              << "expected: " << want << '\n'
              << "actual:   " << actual << '\n';
    return 2;
  }
  return 0;
}
