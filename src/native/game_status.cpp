#include <caocao/native/game_status.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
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
constexpr std::uint32_t kCoordinatesAddress = 0x0049ced8U;
constexpr std::uint32_t kStatusModeAddress = 0x0049cee0U;
constexpr std::uint32_t kCursorWordAddress = 0x00498078U;
constexpr std::uint32_t kDirectionWordAddress = 0x00498058U;
constexpr std::uint32_t kSelectedObjectOffsetsAddress = 0x0049cef8U;
constexpr std::size_t kSlotCount = 15;
constexpr std::size_t kObjectCount = 0x80;
constexpr std::size_t kObjectStorageCount = 0x81;
constexpr std::size_t kObjectStride = 0x40;

std::array<std::uint8_t, kSlotCount> private_state_bytes{};
std::array<std::uint8_t, kSlotCount> private_age_bytes{};
std::array<std::uint8_t, kObjectStorageCount * kObjectStride>
    private_objects_game_status{};
std::array<std::uint16_t, kObjectCount> selected_object_offsets{};
std::uint16_t private_selected_word = 0xffffU;
std::uint16_t cursor_word = 0xffffU;
std::uint16_t status_mode = 0x00ffU;
std::uint16_t direction_word = 0U;
std::array<std::uint32_t, 2> coordinates_game_status_snapshot{};
StatusWordTable status_words{};

std::array<std::uint8_t, kSlotCount>& state_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, kSlotCount>*>(
        kStateBase);
  }
  return private_state_bytes;
}

std::array<std::uint8_t, kSlotCount>& age_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, kSlotCount>*>(
        kAgeBase);
  }
  return private_age_bytes;
}

std::array<std::uint8_t, kObjectStorageCount * kObjectStride>&
object_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<
        std::uint8_t, kObjectStorageCount * kObjectStride>*>(kObjectBase);
  }
  return private_objects_game_status;
}

std::uint16_t& selected_word_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint16_t*>(kSelectedWordAddress);
  }
  return private_selected_word;
}

template <typename Value>
Value& mapped_storage(
    std::uint32_t native_address, Value& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<Value*>(native_address);
  }
  return fallback;
}

std::uint16_t& cursor_word_storage() noexcept {
  return mapped_storage(kCursorWordAddress, cursor_word);
}

std::uint16_t& status_mode_storage() noexcept {
  return mapped_storage(kStatusModeAddress, status_mode);
}

std::uint16_t& direction_word_storage() noexcept {
  return mapped_storage(kDirectionWordAddress, direction_word);
}

std::array<std::uint32_t, 2>& coordinates_storage() noexcept {
  return mapped_storage(
      kCoordinatesAddress, coordinates_game_status_snapshot);
}

std::array<std::uint16_t, kObjectCount>& selected_offsets_storage() noexcept {
  return mapped_storage(
      kSelectedObjectOffsetsAddress, selected_object_offsets);
}

StatusWordTable& status_words_storage() noexcept {
  return mapped_storage(kStatusWordTableAddress, status_words);
}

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
  return reinterpret_cast<ObjectDestructor>(&empty_thiscall_trivial_object_destructor);
}

}  // namespace

void age_game_status_slots(std::uint32_t target_slot) noexcept {
  for (std::uint16_t index = 0; index < kSlotCount; ++index) {
    if (static_cast<std::uint32_t>(index) == target_slot) {
      age_storage()[index] = 0;
    } else if (state_storage()[index] != 0xffU &&
               age_storage()[index] != 0xffU) {
      ++age_storage()[index];
    }
  }
}

void reset_game_status_objects() noexcept {
  for (std::size_t index = 0; index < kObjectCount; ++index) {
    auto* object = object_storage().data() + index * kObjectStride;
    clear_word_reset_game_status_objects(object);
    store_u16_reset_game_status_objects(object, 0);
    store_u32_reset_game_status_objects(object, 0);
  }
}

void reset_game_status() noexcept {
  fill_byte(state_storage().data(), kSlotCount, 0xffU);
  fill_byte(age_storage().data(), kSlotCount, 0U);
  reset_game_status_objects();
  selected_word_storage() = 0xffffU;
}

void* __fastcall status_record_constructor(
    void* object) noexcept {
  store_u32_reset_game_status_objects(object, 0);
  write_word(object, 0x14U, 0);
  write_word(object, 0x04U, 0);
  write_word(object, 0x06U, 0);
  write_word(object, 0x08U, 0);
  write_word(object, 0x1aU, 0);
  for (std::size_t offset = 0x1eU; offset <= 0x2cU; offset += 2U) {
    write_word(object, offset, 0);
  }
  write_dword(object, 0x34U, byte_table_status_record_constructor(0));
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

void initialize_status_record_objects() noexcept {
  construct_object_range_forward(
      object_storage().data(), kObjectStride,
      static_cast<std::int32_t>(kObjectStorageCount),
      &status_record_constructor, trivial_object_destructor());
}

void destroy_status_record_objects() noexcept {
  destroy_object_range_reverse_default_destroy_action_objects(
      object_storage().data(), kObjectStride,
      static_cast<std::int32_t>(kObjectStorageCount),
      trivial_object_destructor());
}

void initialize_status_record_objects_and_register_exit() noexcept {
  initialize_status_record_objects();
  (void)register_fixed_exit_callback_slot_16();
}

std::uint32_t reset_game_status_return_one() noexcept {
  reset_game_status_objects();
  return 1U;
}

std::uint16_t select_highest_status_slot() noexcept {
  std::uint16_t selected = 0;
  std::uint8_t highest_age = 0;
  for (std::uint16_t index = 0; index < kSlotCount; ++index) {
    if (state_storage()[index] != 0xffU &&
        age_storage()[index] > highest_age) {
      highest_age = age_storage()[index];
      selected = index;
    }
  }
  return selected;
}

void select_status_objects() noexcept {
  auto& selected_offsets = selected_offsets_storage();
  selected_offsets.fill(0U);
  std::uint16_t count = 0;
  for (std::uint16_t index = 0; index < kObjectCount; ++index) {
    auto* object = object_storage().data() + index * kObjectStride;
    if ((field_u16_select_status_objects(object) & 0x8001U) == 0x8001U) {
      selected_offsets[count++] =
          static_cast<std::uint16_t>(index * kObjectStride);
    }
  }
  set_selected_status_object_count(count);
}

void sort_status_objects() noexcept {
  auto& selected_offsets = selected_offsets_storage();
  const auto count = std::min<std::size_t>(
      selected_status_object_count(), kObjectCount);
  for (std::size_t index = 0; index < count; ++index) {
    const auto offset = selected_offsets[index];
    auto* object = object_storage().data() + offset;
    store_u16_sort_status_objects(
        object, static_cast<std::uint16_t>(
                    field_u16_sort_status_objects_slot_4(object) + 0x10U));
  }

  for (std::size_t index = 0; index < count; ++index) {
    auto current_offset = selected_offsets[index];
    auto* current = object_storage().data() + current_offset;
    auto current_score = triangle_table_value(
        static_cast<std::size_t>(field_u16_sort_status_objects_slot_3(current)) * 100U +
        field_u16_sort_status_objects_slot_1(current));
    for (std::size_t candidate_index = index + 1U;
         candidate_index < count; ++candidate_index) {
      const auto candidate_offset = selected_offsets[candidate_index];
      auto* candidate = object_storage().data() + candidate_offset;
      const auto candidate_score = triangle_table_value(
          static_cast<std::size_t>(field_u16_sort_status_objects_slot_3(candidate)) * 100U +
          field_u16_sort_status_objects_slot_1(candidate));
      const bool precedes =
          candidate_score < current_score ||
          (candidate_score == current_score &&
           field_u16_sort_status_objects_slot_2(candidate) < field_u16_sort_status_objects_slot_2(current));
      if (precedes) {
        selected_offsets[index] = candidate_offset;
        selected_offsets[candidate_index] = current_offset;
        current_offset = candidate_offset;
        current = candidate;
        current_score = candidate_score;
      }
    }
  }
}

void* selected_status_object(std::uint16_t index) noexcept {
  auto& selected_offsets = selected_offsets_storage();
  if (index >= selected_offsets.size() ||
      index >= selected_status_object_count()) {
    return nullptr;
  }
  const auto offset = selected_offsets[index];
  if (offset >= object_storage().size()) return nullptr;
  return object_storage().data() + offset;
}

void* status_record_object(std::uint16_t index) noexcept {
  if (index >= kObjectCount) return nullptr;
  return object_storage().data() +
      static_cast<std::size_t>(index) * kObjectStride;
}

void* status_record_end() noexcept {
  return object_storage().data() + kObjectCount * kObjectStride;
}

std::uint32_t status_record_index(const void* record) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto base = reinterpret_cast<std::uintptr_t>(object_storage().data());
  const auto difference = static_cast<std::int32_t>(address - base);
  return static_cast<std::uint32_t>(difference >> 6);
}

void set_status_record_coordinates(
    std::uint16_t x, std::uint16_t y) noexcept {
  coordinates_storage() = {x, y};
}

std::uint32_t* status_record_coordinates_build_status_path() noexcept {
  return coordinates_storage().data();
}

void set_selected_status_record_word(
    std::uint16_t value) noexcept {
  selected_word_storage() = value;
}

std::uint16_t status_record_cursor() noexcept {
  return cursor_word_storage();
}

void set_status_record_cursor(std::uint16_t value) noexcept {
  cursor_word_storage() = value;
}

void set_status_mode(std::uint16_t value) noexcept {
  status_mode_storage() = value;
}

std::uint16_t status_direction_word() noexcept {
  return direction_word_storage();
}

void set_status_direction_word(std::uint16_t value) noexcept {
  direction_word_storage() = value;
}

std::uint8_t* status_sentinel_object() noexcept {
  return object_storage().data() + kObjectCount * kObjectStride;
}

void reduce_status_word_table() noexcept {
  for (auto& value : status_words_storage()) {
    value = static_cast<std::uint16_t>((value & 2U) >> 1U);
  }
}

void set_game_status_state_byte(
    std::uint16_t slot, std::uint8_t value) noexcept {
  if (slot < state_storage().size()) {
    state_storage()[slot] = value;
  }
}

GameStatusSnapshot game_status_snapshot() noexcept {
  GameStatusSnapshot snapshot{};
  snapshot.state_bytes = state_storage();
  snapshot.age_bytes = age_storage();
  std::copy_n(object_storage().data(), snapshot.objects_game_status_snapshot.size(),
              snapshot.objects_game_status_snapshot.data());
  std::copy_n(
      object_storage().data() + snapshot.objects_game_status_snapshot.size(),
      snapshot.sentinel_object.size(),
      snapshot.sentinel_object.data());
  snapshot.selected_object_offsets = selected_offsets_storage();
  snapshot.selected_word = selected_word_storage();
  snapshot.status_mode = status_mode_storage();
  snapshot.direction_word = direction_word_storage();
  const auto& coordinates = coordinates_storage();
  snapshot.coordinate_x =
      static_cast<std::uint16_t>(coordinates[0]);
  snapshot.coordinate_y =
      static_cast<std::uint16_t>(coordinates[1]);
  return snapshot;
}

const StatusWordTable& status_word_table_snapshot() noexcept {
  return status_words_storage();
}

void seed_differential_status_word_table() noexcept {
  auto& words = status_words_storage();
  for (std::size_t index = 0; index < words.size(); ++index) {
    words[index] = static_cast<std::uint16_t>(
        index * 40503U + 0x5a5aU);
  }
}

void set_differential_game_status_value(std::uint32_t address,
                                        std::uint32_t value) noexcept {
  if (overlaps(kStateBase, state_storage().size(), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kStateBase);
    std::memcpy(state_storage().data() + offset, &value, sizeof(value));
    return;
  }
  if (overlaps(kAgeBase, age_storage().size(), address, sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kAgeBase);
    std::memcpy(age_storage().data() + offset, &value, sizeof(value));
    return;
  }
  if (overlaps(kObjectBase, object_storage().size(), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kObjectBase);
    std::memcpy(object_storage().data() + offset, &value, sizeof(value));
    return;
  }
  if (address == kSelectedWordAddress) {
    const auto word = static_cast<std::uint16_t>(value);
    std::memcpy(&selected_word_storage(), &word, sizeof(word));
    return;
  }
  if (address == 0x00498078U) {
    cursor_word_storage() = static_cast<std::uint16_t>(value);
    return;
  }
  if (address == 0x00498058U) {
    direction_word_storage() = static_cast<std::uint16_t>(value);
    return;
  }
  if (overlaps(kStatusWordTableAddress,
               status_words_storage().size() * sizeof(std::uint16_t), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(
        address - kStatusWordTableAddress);
    std::memcpy(reinterpret_cast<std::uint8_t*>(
                    status_words_storage().data()) + offset,
                &value, sizeof(value));
  }
}

void set_differential_game_status_word(std::uint32_t address,
                                       std::uint16_t value) noexcept {
  if (overlaps(kObjectBase, object_storage().size(), address,
               sizeof(value))) {
    const auto offset = static_cast<std::size_t>(address - kObjectBase);
    std::memcpy(object_storage().data() + offset, &value, sizeof(value));
    return;
  }
  if (address == kSelectedWordAddress) {
    selected_word_storage() = value;
    return;
  }
  if (address == 0x00498078U) {
    cursor_word_storage() = value;
    return;
  }
  if (address == 0x00498058U) {
    direction_word_storage() = value;
  }
}

void set_differential_game_status_byte(std::uint32_t address,
                                       std::uint8_t value) noexcept {
  if (overlaps(kStateBase, state_storage().size(), address, sizeof(value))) {
    state_storage()[address - kStateBase] = value;
    return;
  }
  if (overlaps(kAgeBase, age_storage().size(), address, sizeof(value))) {
    age_storage()[address - kAgeBase] = value;
    return;
  }
  if (overlaps(kObjectBase, object_storage().size(), address, sizeof(value))) {
    object_storage()[address - kObjectBase] = value;
  }
}

void set_differential_selected_status_object_offset(
    std::uint16_t index, std::uint16_t offset) noexcept {
  auto& selected_offsets = selected_offsets_storage();
  if (index < selected_offsets.size()) {
    selected_offsets[index] = offset;
  }
}

void seed_differential_game_status_state(std::uint32_t function_address,
                                         std::uint32_t variant) noexcept {
  state_storage().fill(0xffU);
  age_storage().fill(0U);
  object_storage().fill(0U);
  selected_offsets_storage().fill(0U);
  selected_word_storage() = 0xffffU;
  direction_word_storage() = 0U;
  coordinates_storage().fill(0U);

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
      std::memcpy(object_storage().data() + index * kObjectStride + 0x28U,
                  &value, sizeof(value));
    }
    if (variant == 1U) {
      const std::uint16_t near_misses[] = {0x8000U, 0x0001U, 0x8004U};
      for (std::size_t index = 0; index < std::size(near_misses); ++index) {
        std::memcpy(object_storage().data() + (index + 2U) * kObjectStride +
                        0x28U,
                    &near_misses[index], sizeof(near_misses[index]));
      }
    }
    set_selected_status_object_count(0x8074U);
    return;
  }

  if (function_address == 0x00427c37U) {
    for (std::size_t index = 0; index < 10000U; ++index) {
      set_triangle_table_value(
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
        std::uint8_t* object = object_storage().data() + index * kObjectStride;
        std::memcpy(object + 0x04U, &fields[index][0], sizeof(std::uint16_t));
        std::memcpy(object + 0x06U, &fields[index][1], sizeof(std::uint16_t));
        std::memcpy(object + 0x08U, &fields[index][2], sizeof(std::uint16_t));
        std::memcpy(object + 0x26U, &fields[index][3], sizeof(std::uint16_t));
      }
      auto& selected_offsets = selected_offsets_storage();
      selected_offsets[0] = 0x0000U;
      selected_offsets[1] = 0x00c0U;
      selected_offsets[2] = 0x0040U;
      selected_offsets[3] = 0x0080U;
      set_selected_status_object_count(4U);
    } else {
      set_selected_status_object_count(0U);
    }
    return;
  }

  if (function_address == 0x00426ff1U) {
    if (variant == 1U) {
      state_storage().fill(0xffU);
      for (std::size_t index = 0; index < kSlotCount; ++index) {
        age_storage()[index] = static_cast<std::uint8_t>(index * 9U + 1U);
      }
      return;
    }
  }

  if (function_address == 0x00426f52U) {
    if (variant == 1U) {
      for (std::size_t index = 0; index < kSlotCount; ++index) {
        state_storage()[index] = static_cast<std::uint8_t>(index);
        age_storage()[index] = static_cast<std::uint8_t>(index * 17U);
      }
      state_storage()[2] = 0xffU;
      state_storage()[7] = 0xffU;
      age_storage()[1] = 0xffU;
      age_storage()[5] = 0xfeU;
    } else if (variant >= 2U) {
      state_storage().fill(0U);
      age_storage().fill(0xffU);
    }
    return;
  }

  if (function_address == 0x00427040U) {
    for (std::size_t index = 0; index < kSlotCount; ++index) {
      state_storage()[index] = static_cast<std::uint8_t>(index + 1U);
      age_storage()[index] = static_cast<std::uint8_t>(index * 9U + 1U);
    }
    if (variant == 1U) {
      age_storage().fill(50U);
    } else if (variant == 2U) {
      age_storage()[3] = 200U;
      age_storage()[11] = 200U;
    } else if (variant == 3U) {
      state_storage()[14] = 0xffU;
      age_storage()[14] = 0xffU;
    } else if (variant == 4U) {
      state_storage().fill(0xffU);
      age_storage().fill(200U);
      state_storage()[5] = 0U;
      age_storage()[5] = 7U;
    }
    return;
  }

  for (std::size_t index = 0; index < kSlotCount; ++index) {
    state_storage()[index] = static_cast<std::uint8_t>(index * 7U + 3U);
    age_storage()[index] = static_cast<std::uint8_t>(index * 9U + 1U);
  }
  for (std::size_t index = 0; index < object_storage().size(); ++index) {
    object_storage()[index] = static_cast<std::uint8_t>(index * 13U + 5U);
  }
  selected_word_storage() = 0x1234U;
}

}  // namespace caocao::native
