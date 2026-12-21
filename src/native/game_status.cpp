#include <caocao/native/game_status.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <algorithm>
#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kStateBase = 0x0049efb0U;
constexpr std::uint32_t kAgeBase = 0x00498060U;
constexpr std::uint32_t kObjectBase = 0x0049cf68U;
constexpr std::uint32_t kSelectedWordAddress = 0x0049cee4U;
constexpr std::uint32_t kStatusWordTableAddress = 0x0049f1c0U;
constexpr std::size_t kSlotCount = 15;
constexpr std::size_t kObjectCount = 0x80;
constexpr std::size_t kObjectStorageCount = 0x81;
constexpr std::size_t kObjectStride = 0x40;

std::array<std::uint8_t, kSlotCount> state_bytes_49efb0{};
std::array<std::uint8_t, kSlotCount> age_bytes_498060{};
std::array<std::uint8_t, kObjectStorageCount * kObjectStride>
    objects_49cf68{};
std::array<std::uint16_t, kObjectCount> selected_object_offsets_49efc0{};
std::uint16_t selected_word_49cee4 = 0xffffU;
std::uint16_t cursor_word_498078 = 0xffffU;
std::uint16_t status_mode_49cee0 = 0x00ffU;
std::uint16_t direction_word_498058 = 0U;
std::array<std::uint32_t, 2> coordinates_49ced8{};
StatusWordTable status_words_49f1c0{};

bool overlaps(std::uint32_t base, std::size_t size, std::uint32_t address,
              std::size_t width) noexcept {
  return address >= base && address - base <= size - width;
}

void write_word(void* object, std::size_t offset,
                std::uint16_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void write_dword(void* object, std::size_t offset,
                 std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

ObjectDestructor trivial_object_destructor() noexcept {
  return reinterpret_cast<ObjectDestructor>(&empty_thiscall_42b510);
}

}  // namespace

void age_game_status_slots_426f52(std::uint32_t target_slot) noexcept {
  for (std::uint16_t index = 0; index < kSlotCount; ++index) {
    if (static_cast<std::uint32_t>(index) == target_slot) {
      age_bytes_498060[index] = 0;
    } else if (state_bytes_49efb0[index] != 0xffU &&
               age_bytes_498060[index] != 0xffU) {
      ++age_bytes_498060[index];
    }
  }
}

void reset_game_status_objects_426bd5() noexcept {
  for (std::size_t index = 0; index < kObjectCount; ++index) {
    auto* object = objects_49cf68.data() + index * kObjectStride;
    clear_word_42abf0(object);
    store_u16_42af50(object, 0);
    store_u32_4728a0(object, 0);
  }
}

void reset_game_status_426c32() noexcept {
  fill_byte_426a3c(state_bytes_49efb0.data(), kSlotCount, 0xffU);
  fill_byte_426a3c(age_bytes_498060.data(), kSlotCount, 0U);
  reset_game_status_objects_426bd5();
  selected_word_49cee4 = 0xffffU;
}

void* __fastcall status_record_constructor_42aaf0(
    void* object) noexcept {
  store_u32_4728a0(object, 0);
  write_word(object, 0x14U, 0);
  write_word(object, 0x04U, 0);
  write_word(object, 0x06U, 0);
  write_word(object, 0x08U, 0);
  write_word(object, 0x1aU, 0);
  for (std::size_t offset = 0x1eU; offset <= 0x2cU; offset += 2U) {
    write_word(object, offset, 0);
  }
  write_dword(object, 0x34U, byte_table_426871(0));
  write_word(object, 0x2eU, 0);
  write_word(object, 0x30U, 4);
  write_word(object, 0x3cU, 0);
  write_word(object, 0x3eU, 0);
  write_word(object, 0x38U, 0);
  write_word(object, 0x0aU, 3);
  write_word(object, 0x0cU, 3);
  write_word(object, 0x0eU, 1);
  write_word(object, 0x00U, 0);
  write_word(object, 0x02U, 0);
  return object;
}

void initialize_status_record_objects_426824() noexcept {
  construct_object_range_forward_481440(
      objects_49cf68.data(), kObjectStride,
      static_cast<std::int32_t>(kObjectStorageCount),
      &status_record_constructor_42aaf0, trivial_object_destructor());
}

void destroy_status_record_objects_426856() noexcept {
  destroy_object_range_reverse_4814e0(
      objects_49cf68.data(), kObjectStride,
      static_cast<std::int32_t>(kObjectStorageCount),
      trivial_object_destructor());
}

void initialize_status_record_objects_and_register_exit_426815() noexcept {
  initialize_status_record_objects_426824();
  (void)register_exit_callback_00426844();
}

std::uint32_t reset_game_status_return_one_413652() noexcept {
  reset_game_status_objects_426bd5();
  return 1U;
}

std::uint16_t select_highest_status_slot_427040() noexcept {
  std::uint16_t selected = 0;
  std::uint8_t highest_age = 0;
  for (std::uint16_t index = 0; index < kSlotCount; ++index) {
    if (state_bytes_49efb0[index] != 0xffU &&
        age_bytes_498060[index] > highest_age) {
      highest_age = age_bytes_498060[index];
      selected = index;
    }
  }
  return selected;
}

void select_status_objects_427e77() noexcept {
  selected_object_offsets_49efc0.fill(0U);
  std::uint16_t count = 0;
  for (std::uint16_t index = 0; index < kObjectCount; ++index) {
    auto* object = objects_49cf68.data() + index * kObjectStride;
    if ((field_u16_418e50(object) & 0x8001U) == 0x8001U) {
      selected_object_offsets_49efc0[count++] =
          static_cast<std::uint16_t>(index * kObjectStride);
    }
  }
  set_selected_status_object_count_498074(count);
}

void sort_status_objects_427c37() noexcept {
  const auto count = std::min<std::size_t>(
      selected_status_object_count_498074(), kObjectCount);
  for (std::size_t index = 0; index < count; ++index) {
    const auto offset = selected_object_offsets_49efc0[index];
    auto* object = objects_49cf68.data() + offset;
    store_u16_42ad50(
        object, static_cast<std::uint16_t>(
                    field_u16_42adf0(object) + 0x10U));
  }

  for (std::size_t index = 0; index < count; ++index) {
    auto current_offset = selected_object_offsets_49efc0[index];
    auto* current = objects_49cf68.data() + current_offset;
    auto current_score = triangle_table_value_498080(
        static_cast<std::size_t>(field_u16_42add0(current)) * 100U +
        field_u16_42aa20(current));
    for (std::size_t candidate_index = index + 1U;
         candidate_index < count; ++candidate_index) {
      const auto candidate_offset =
          selected_object_offsets_49efc0[candidate_index];
      auto* candidate = objects_49cf68.data() + candidate_offset;
      const auto candidate_score = triangle_table_value_498080(
          static_cast<std::size_t>(field_u16_42add0(candidate)) * 100U +
          field_u16_42aa20(candidate));
      const bool precedes =
          candidate_score < current_score ||
          (candidate_score == current_score &&
           field_u16_42ad70(candidate) < field_u16_42ad70(current));
      if (precedes) {
        selected_object_offsets_49efc0[index] = candidate_offset;
        selected_object_offsets_49efc0[candidate_index] = current_offset;
        current_offset = candidate_offset;
        current = candidate;
        current_score = candidate_score;
      }
    }
  }
}

void* selected_status_object(std::uint16_t index) noexcept {
  if (index >= selected_object_offsets_49efc0.size() ||
      index >= selected_status_object_count_498074()) {
    return nullptr;
  }
  const auto offset = selected_object_offsets_49efc0[index];
  if (offset >= objects_49cf68.size()) return nullptr;
  return objects_49cf68.data() + offset;
}

void* status_record_object_426aa8(std::uint16_t index) noexcept {
  if (index >= kObjectCount) return nullptr;
  return objects_49cf68.data() +
      static_cast<std::size_t>(index) * kObjectStride;
}

void* status_record_end_426aa8() noexcept {
  return objects_49cf68.data() + kObjectCount * kObjectStride;
}

std::uint32_t status_record_index_42689a(const void* record) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto base = reinterpret_cast<std::uintptr_t>(objects_49cf68.data());
  const auto difference = static_cast<std::int32_t>(address - base);
  return static_cast<std::uint32_t>(difference >> 6);
}

void set_status_record_coordinates_49ced8(
    std::uint16_t x, std::uint16_t y) noexcept {
  coordinates_49ced8 = {x, y};
}

std::uint32_t* status_record_coordinates_49ced8() noexcept {
  return coordinates_49ced8.data();
}

void set_selected_status_record_word_49cee4(
    std::uint16_t value) noexcept {
  selected_word_49cee4 = value;
}

std::uint16_t status_record_cursor_498078() noexcept {
  return cursor_word_498078;
}

void set_status_record_cursor_498078(std::uint16_t value) noexcept {
  cursor_word_498078 = value;
}

void set_status_mode_49cee0(std::uint16_t value) noexcept {
  status_mode_49cee0 = value;
}

std::uint16_t status_direction_word_498058() noexcept {
  return direction_word_498058;
}

void set_status_direction_word_498058(std::uint16_t value) noexcept {
  direction_word_498058 = value;
}

std::uint8_t* status_sentinel_object_49efa8() noexcept {
  return objects_49cf68.data() + kObjectCount * kObjectStride;
}

void reduce_status_word_table_427f8e() noexcept {
  for (auto& value : status_words_49f1c0) {
    value = static_cast<std::uint16_t>((value & 2U) >> 1U);
  }
}

void set_game_status_state_byte(
    std::uint16_t slot, std::uint8_t value) noexcept {
  if (slot < state_bytes_49efb0.size()) {
    state_bytes_49efb0[slot] = value;
  }
}

GameStatusSnapshot game_status_snapshot() noexcept {
  GameStatusSnapshot snapshot{};
  snapshot.state_bytes_49efb0 = state_bytes_49efb0;
  snapshot.age_bytes_498060 = age_bytes_498060;
  std::copy_n(objects_49cf68.data(), snapshot.objects_49cf68.size(),
              snapshot.objects_49cf68.data());
  std::copy_n(
      objects_49cf68.data() + snapshot.objects_49cf68.size(),
      snapshot.sentinel_object_49efa8.size(),
      snapshot.sentinel_object_49efa8.data());
  snapshot.selected_object_offsets_49efc0 =
      selected_object_offsets_49efc0;
  snapshot.selected_word_49cee4 = selected_word_49cee4;
  snapshot.status_mode_49cee0 = status_mode_49cee0;
  snapshot.direction_word_498058 = direction_word_498058;
  snapshot.coordinate_x_49ced8 =
      static_cast<std::uint16_t>(coordinates_49ced8[0]);
  snapshot.coordinate_y_49cedc =
      static_cast<std::uint16_t>(coordinates_49ced8[1]);
  return snapshot;
}

const StatusWordTable& status_word_table_snapshot() noexcept {
  return status_words_49f1c0;
}

void seed_differential_status_word_table() noexcept {
  for (std::size_t index = 0; index < status_words_49f1c0.size(); ++index) {
    status_words_49f1c0[index] = static_cast<std::uint16_t>(
        index * 40503U + 0x5a5aU);
  }
}

void set_differential_game_status_value(std::uint32_t address,
                                        std::uint32_t value) noexcept {
  if (overlaps(kStateBase, state_bytes_49efb0.size(), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kStateBase);
    std::memcpy(state_bytes_49efb0.data() + offset, &value, sizeof(value));
    return;
  }
  if (overlaps(kAgeBase, age_bytes_498060.size(), address, sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kAgeBase);
    std::memcpy(age_bytes_498060.data() + offset, &value, sizeof(value));
    return;
  }
  if (overlaps(kObjectBase, objects_49cf68.size(), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kObjectBase);
    std::memcpy(objects_49cf68.data() + offset, &value, sizeof(value));
    return;
  }
  if (address == kSelectedWordAddress) {
    const auto word = static_cast<std::uint16_t>(value);
    std::memcpy(&selected_word_49cee4, &word, sizeof(word));
    return;
  }
  if (address == 0x00498078U) {
    cursor_word_498078 = static_cast<std::uint16_t>(value);
    return;
  }
  if (address == 0x00498058U) {
    direction_word_498058 = static_cast<std::uint16_t>(value);
    return;
  }
  if (overlaps(kStatusWordTableAddress,
               status_words_49f1c0.size() * sizeof(std::uint16_t), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(
        address - kStatusWordTableAddress);
    std::memcpy(reinterpret_cast<std::uint8_t*>(
                    status_words_49f1c0.data()) + offset,
                &value, sizeof(value));
  }
}

void set_differential_game_status_word(std::uint32_t address,
                                       std::uint16_t value) noexcept {
  if (overlaps(kObjectBase, objects_49cf68.size(), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kObjectBase);
    std::memcpy(objects_49cf68.data() + offset, &value, sizeof(value));
    return;
  }
  if (address == kSelectedWordAddress) {
    selected_word_49cee4 = value;
    return;
  }
  if (address == 0x00498078U) {
    cursor_word_498078 = value;
    return;
  }
  if (address == 0x00498058U) {
    direction_word_498058 = value;
  }
}

void set_differential_game_status_byte(std::uint32_t address,
                                       std::uint8_t value) noexcept {
  if (overlaps(kStateBase, state_bytes_49efb0.size(), address, sizeof(value))) {
    state_bytes_49efb0[address - kStateBase] = value;
    return;
  }
  if (overlaps(kAgeBase, age_bytes_498060.size(), address, sizeof(value))) {
    age_bytes_498060[address - kAgeBase] = value;
    return;
  }
  if (overlaps(kObjectBase, objects_49cf68.size(), address, sizeof(value))) {
    objects_49cf68[address - kObjectBase] = value;
  }
}

void set_differential_selected_status_object_offset(
    std::uint16_t index, std::uint16_t offset) noexcept {
  if (index < selected_object_offsets_49efc0.size()) {
    selected_object_offsets_49efc0[index] = offset;
  }
}

void seed_differential_game_status_state(std::uint32_t function_address,
                                         std::uint32_t variant) noexcept {
  state_bytes_49efb0.fill(0xffU);
  age_bytes_498060.fill(0U);
  objects_49cf68.fill(0U);
  selected_object_offsets_49efc0.fill(0U);
  selected_word_49cee4 = 0xffffU;
  direction_word_498058 = 0U;
  coordinates_49ced8.fill(0U);

  if (function_address == 0x00427e77U) {
    for (std::size_t index = 0; index < kObjectCount; ++index) {
      std::uint16_t value = 0;
      if (variant == 1U &&
          (index == 0U || index == 1U || index == 63U || index == 127U)) {
        value = 0x8001U;
      } else if (variant == 2U) {
        value = 0x8001U;
      } else if (variant == 3U && (index & 1U) == 0U) {
        value = 0x8003U;
      }
      std::memcpy(objects_49cf68.data() + index * kObjectStride + 0x28U,
                  &value, sizeof(value));
    }
    if (variant == 1U) {
      const std::uint16_t near_misses[] = {0x8000U, 0x0001U, 0x8004U};
      for (std::size_t index = 0; index < std::size(near_misses); ++index) {
        std::memcpy(objects_49cf68.data() + (index + 2U) * kObjectStride +
                        0x28U,
                    &near_misses[index], sizeof(near_misses[index]));
      }
    }
    set_selected_status_object_count_498074(0x8074U);
    return;
  }

  if (function_address == 0x00427c37U) {
    for (std::size_t index = 0; index < 10000U; ++index) {
      set_triangle_table_value_498080(
          index, static_cast<std::uint16_t>(index * 37U + 0x1234U));
    }
    if (variant == 1U) {
      const std::uint16_t fields[][4] = {
          {3U, 2U, 0x0012U, 0U},
          {4U, 1U, 0xfff8U, 0U},
          {3U, 2U, 0x004bU, 0U},
          {0U, 0U, 0x0101U, 0U},
      };
      for (std::size_t index = 0; index < 4U; ++index) {
        std::uint8_t* object = objects_49cf68.data() + index * kObjectStride;
        std::memcpy(object + 0x04U, &fields[index][0], sizeof(std::uint16_t));
        std::memcpy(object + 0x06U, &fields[index][1], sizeof(std::uint16_t));
        std::memcpy(object + 0x08U, &fields[index][2], sizeof(std::uint16_t));
        std::memcpy(object + 0x26U, &fields[index][3], sizeof(std::uint16_t));
      }
      selected_object_offsets_49efc0[0] = 0x0000U;
      selected_object_offsets_49efc0[1] = 0x00c0U;
      selected_object_offsets_49efc0[2] = 0x0040U;
      selected_object_offsets_49efc0[3] = 0x0080U;
      set_selected_status_object_count_498074(4U);
    } else {
      set_selected_status_object_count_498074(0U);
    }
    return;
  }

  if (function_address == 0x00426ff1U) {
    if (variant == 1U) {
      state_bytes_49efb0.fill(0xffU);
      for (std::size_t index = 0; index < kSlotCount; ++index) {
        age_bytes_498060[index] = static_cast<std::uint8_t>(index * 9U + 1U);
      }
      return;
    }
  }

  if (function_address == 0x00426f52U) {
    if (variant == 1U) {
      for (std::size_t index = 0; index < kSlotCount; ++index) {
        state_bytes_49efb0[index] = static_cast<std::uint8_t>(index);
        age_bytes_498060[index] = static_cast<std::uint8_t>(index * 17U);
      }
      state_bytes_49efb0[2] = 0xffU;
      state_bytes_49efb0[7] = 0xffU;
      age_bytes_498060[1] = 0xffU;
      age_bytes_498060[5] = 0xfeU;
    } else if (variant >= 2U) {
      state_bytes_49efb0.fill(0U);
      age_bytes_498060.fill(0xffU);
    }
    return;
  }

  if (function_address == 0x00427040U) {
    for (std::size_t index = 0; index < kSlotCount; ++index) {
      state_bytes_49efb0[index] = static_cast<std::uint8_t>(index + 1U);
      age_bytes_498060[index] = static_cast<std::uint8_t>(index * 9U + 1U);
    }
    if (variant == 1U) {
      age_bytes_498060.fill(50U);
    } else if (variant == 2U) {
      age_bytes_498060[3] = 200U;
      age_bytes_498060[11] = 200U;
    } else if (variant == 3U) {
      state_bytes_49efb0[14] = 0xffU;
      age_bytes_498060[14] = 0xffU;
    } else if (variant == 4U) {
      state_bytes_49efb0.fill(0xffU);
      age_bytes_498060.fill(200U);
      state_bytes_49efb0[5] = 0U;
      age_bytes_498060[5] = 7U;
    }
    return;
  }

  for (std::size_t index = 0; index < kSlotCount; ++index) {
    state_bytes_49efb0[index] = static_cast<std::uint8_t>(index * 7U + 3U);
    age_bytes_498060[index] = static_cast<std::uint8_t>(index * 9U + 1U);
  }
  for (std::size_t index = 0; index < objects_49cf68.size(); ++index) {
    objects_49cf68[index] = static_cast<std::uint8_t>(index * 13U + 5U);
  }
  selected_word_49cee4 = 0x1234U;
}

}  // namespace caocao::native
