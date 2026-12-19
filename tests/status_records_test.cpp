#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

using namespace caocao::native;

std::uint32_t render_calls = 0U;
std::array<std::uint8_t, 4> source_object{};
std::uint16_t initialized_slot_type = 0xffffU;
std::uint16_t initialized_slot_index = 0xffffU;
std::uint32_t initialized_slot_calls = 0U;
std::uint32_t container_pointer_argument = 0U;
std::uint32_t restore_calls = 0U;
std::uint32_t finish_calls = 0U;
std::uint32_t choose_calls = 0U;
std::uint32_t search_calls = 0U;
std::uint32_t typed_create_calls = 0U;
std::array<std::uint16_t, 9> typed_create_arguments{};
std::uint16_t search_result = 0U;
void* create_result = nullptr;
std::uint16_t validation_result = 0U;
std::uint32_t validation_calls = 0U;
std::array<std::uint8_t, 0x3c000> map_resource{};
std::uint32_t resource_reset_calls = 0U;
std::uint32_t resource_open_calls = 0U;
std::uint32_t resource_decode_calls = 0U;
std::uint32_t resource_close_calls = 0U;
std::uint32_t resource_destroy_calls = 0U;
std::uint32_t resource_copy_calls = 0U;
std::uint32_t resource_slot_offset = 0U;
std::int32_t first_resource_index = -1;
std::int32_t second_resource_index = -1;
std::uint32_t closed_handle = 0U;
std::uint32_t destroyed_handle = 0U;
std::uint32_t selected_record_index = 0xffffffffU;

void check(bool condition) {
  if (!condition) std::abort();
}

std::uint32_t __cdecl render_status_map() noexcept {
  ++render_calls;
  return 0U;
}

void* __cdecl scripted_source(std::uint16_t) noexcept {
  return source_object.data();
}

std::uint16_t __cdecl scripted_validation(
    std::uint16_t*, std::uint16_t*, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  check(width == 3U && height == 3U && direction == 4U);
  ++validation_calls;
  return validation_result;
}

void* __cdecl scripted_create(
    std::uint16_t, std::uint16_t) noexcept {
  return create_result;
}

void __cdecl scripted_slot_initializer(
    std::uint16_t type, std::uint16_t slot) noexcept {
  ++initialized_slot_calls;
  initialized_slot_type = type;
  initialized_slot_index = slot;
}

std::uint32_t __cdecl scripted_container_extent(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  check(first == 0U && count == 4U);
  container_pointer_argument = offset;
  return 0x12345678U + offset;
}

void __cdecl scripted_restore() noexcept {
  ++restore_calls;
}

std::uint32_t __cdecl scripted_finish() noexcept {
  ++finish_calls;
  return 0xabcdef01U;
}

std::uint32_t __cdecl scripted_search(
    std::uint16_t* x, std::uint16_t* y) noexcept {
  ++search_calls;
  *x = 73U;
  *y = 79U;
  return search_result;
}

void __cdecl scripted_choose(
    std::uint16_t* x, std::uint16_t* y, std::uint16_t mode) noexcept {
  ++choose_calls;
  check(mode == 1U);
  *x = 83U;
  *y = 89U;
}

std::uint32_t __cdecl scripted_typed_create(
    std::uint16_t a0, std::uint16_t a1, std::uint16_t a2,
    std::uint16_t a3, std::uint16_t a4, std::uint16_t a5,
    std::uint16_t a6, std::uint16_t a7, std::uint16_t a8) noexcept {
  ++typed_create_calls;
  typed_create_arguments = {a0, a1, a2, a3, a4, a5, a6, a7, a8};
  return 0U;
}

void* __fastcall scripted_resource_reset(void* resource) noexcept {
  ++resource_reset_calls;
  static_cast<std::uint32_t*>(resource)[0] = 0U;
  return resource;
}

bool __fastcall scripted_resource_open(
    void* resource, void*, const char* path) noexcept {
  ++resource_open_calls;
  check(std::strcmp(path, "PMAPOBJ.E5") == 0);
  static_cast<std::uint32_t*>(resource)[0] = 0x13572468U;
  return true;
}

std::uint32_t __fastcall scripted_resource_decode(
    void*, void*, std::int32_t index, void* output) noexcept {
  ++resource_decode_calls;
  if (first_resource_index < 0) {
    first_resource_index = index;
  } else {
    second_resource_index = index;
  }
  const auto seed = static_cast<std::uint8_t>(index + 1);
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::uint32_t offset = 0U; offset < 0xf000U; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(seed + offset);
  }
  return 0xf000U;
}

std::uint32_t __fastcall scripted_resource_close(
    std::uint32_t* handle) noexcept {
  ++resource_close_calls;
  closed_handle = *handle;
  *handle = 0U;
  return 1U;
}

std::uint32_t __fastcall scripted_resource_destroy(
    std::uint32_t* handle) noexcept {
  ++resource_destroy_calls;
  destroyed_handle = *handle;
  return 1U;
}

void __cdecl scripted_map_copy(
    std::uint16_t width, std::int32_t rows,
    const void* source, void* destination) noexcept {
  ++resource_copy_calls;
  check(width == 0x30U && rows == 0x500);
  const auto* source_bytes = static_cast<const std::uint8_t*>(source);
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  for (std::int32_t row = 0; row < rows; ++row) {
    for (std::uint16_t column = 0U; column < width; ++column) {
      destination_bytes[static_cast<std::uint32_t>(row) * width + column] =
          source_bytes[static_cast<std::uint32_t>(row) * width +
                       width - column - 1U];
    }
  }
}

std::uint32_t __cdecl scripted_container_extent_map(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  check(first == 0U && count == 4U);
  resource_slot_offset = offset;
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      map_resource.data()));
}

std::uint32_t __cdecl scripted_record_address(
    std::uint32_t index) noexcept {
  selected_record_index = index;
  return 0xabcdef01U;
}

void set_word(std::uint32_t address, std::uint16_t value) {
  set_differential_game_status_word(address, value);
}

void set_u32(std::uint32_t address, std::uint32_t value) {
  set_differential_game_status_value(address, value);
}

void seed_record(std::uint16_t index, std::uint16_t identifier,
                 std::uint16_t active, std::uint16_t state,
                 std::uint16_t x, std::uint16_t y) {
  const auto base = 0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U;
  set_word(base + 0x28U, active);
  set_word(base + 0x3aU, identifier);
  set_word(base + 0x2eU, state);
  set_word(base + 0x1eU, x);
  set_word(base + 0x20U, y);
}

std::uint16_t record_word(std::uint16_t index, std::size_t offset) {
  const auto snapshot = game_status_snapshot();
  std::uint16_t value = 0U;
  std::memcpy(&value,
              snapshot.objects_49cf68.data() +
                  static_cast<std::size_t>(index) * 0x40U + offset,
              sizeof(value));
  return value;
}

std::uint32_t record_u32(std::uint16_t index, std::size_t offset) {
  const auto snapshot = game_status_snapshot();
  std::uint32_t value = 0U;
  std::memcpy(&value,
              snapshot.objects_49cf68.data() +
                  static_cast<std::size_t>(index) * 0x40U + offset,
              sizeof(value));
  return value;
}

}  // namespace

int main() {
  seed_differential_game_status_state(0x0042896aU, 0U);
  seed_record(0U, 0x1000U, 0x0001U, 0U, 0U, 0U);
  seed_record(5U, 0x1000U, 0x8001U, 2U, 0x0012U, 0x0034U);

  check(lookup_status_record_42896a(0x1000) == 5U);

  const std::uint16_t identifier[2] = {0x1000U, 0U};
  auto* coordinates = static_cast<std::uint32_t*>(
      status_record_coordinates_4289f8(identifier));
  check(coordinates == status_record_coordinates_49ced8());
  check(coordinates[0] == 0x0012U && coordinates[1] == 0x0034U);
  check(classify_status_record_428a69(identifier) == 3U);

  set_differential_game_status_value(0x0049cee4U, 0x1234U);
  check(clear_status_record_428b22(0x1000) == 0U);
  check(record_word(5U, 0x28U) == 0U);
  check(game_status_snapshot().selected_word_49cee4 == 0xffffU);

  seed_differential_game_status_state(0x0042896aU, 0U);
  seed_record(7U, 0x1001U, 0x8001U, 0U, 0U, 0U);
  set_word(0x0049cf68U + 7U * 0x40U + 0x1aU, 0xaaaaU);
  set_word(0x0049cf68U + 7U * 0x40U + 0x2cU, 0xbbbbU);
  set_word(0x0049cf68U + 7U * 0x40U + 0x2eU, 0xccccU);
  set_differential_byte_table_byte(0x1000U, 1U, 0x5aU);
  status_record_dependencies().render_status_map_428b05 =
      &render_status_map;
  render_calls = 0U;
  check(configure_status_record_428b87(0x1001, 0x1000, 9) == 0U);
  check(render_calls == 1U);
  check(record_word(7U, 0x1aU) == 0U);
  check(record_word(7U, 0x2cU) == 0x1000U);
  check(record_word(7U, 0x2eU) == 9U);
  check(record_word(7U, 0x2aU) == 0x005aU);
  check(record_u32(7U, 0x34U) == 0x00494920U);

  render_calls = 0U;
  check(configure_status_record_428b87(0x7777, 0x1000, 9) ==
        0xffffffffU);
  check(render_calls == 0U);

  const std::uint16_t missing[2] = {0x7777U, 0U};
  check(status_record_coordinates_4289f8(missing) == nullptr);
  check(classify_status_record_428a69(missing) == 0xffU);
  check(clear_status_record_428b22(0x7777) == 0xffffU);

  set_u32(0x0049cf68U + 7U * 0x40U + 0x2cU, 0x00091000U);
  check(configure_status_record_428b87(0x1001, -1, -1) == 0U);
  check(record_word(7U, 0x2cU) == 0x1000U);
  check(record_word(7U, 0x2eU) == 9U);

  seed_differential_game_status_state(0U, 0U);
  set_differential_game_status_word(0x0049cee4U, 0x1234U);
  auto* initializer_record = status_record_object_426aa8(9U);
  const auto initial_flags = record_word(9U, 0x28U);
  set_differential_byte_table_byte(0x1002U, 1U, 0x6dU);
  check(initialize_status_record_428c1e(
            0x1000U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 0x1002U,
            initializer_record) == 9U);
  check(game_status_snapshot().selected_word_49cee4 == 9U);
  check(record_word(9U, 0x00U) == 0U);
  check(record_word(9U, 0x02U) == 0U);
  check(record_word(9U, 0x04U) == 4U);
  check(record_word(9U, 0x06U) == 5U);
  check(record_word(9U, 0x08U) == 6U);
  check(record_word(9U, 0x0aU) == 7U);
  check(record_word(9U, 0x0cU) == 8U);
  check(record_word(9U, 0x0eU) == 9U);
  check(record_word(9U, 0x16U) == 0U);
  check(record_word(9U, 0x18U) == 0U);
  check(record_word(9U, 0x1aU) == 0U);
  check(record_word(9U, 0x1eU) == 0xffffU);
  check(record_word(9U, 0x20U) == 0xffffU);
  check(record_word(9U, 0x22U) == 0xffffU);
  check(record_word(9U, 0x24U) == 0xffffU);
  check(record_word(9U, 0x28U) ==
        static_cast<std::uint16_t>((initial_flags & 0xfffeU) | 1U));
  check(record_word(9U, 0x2aU) == 0x006dU);
  check(record_word(9U, 0x2cU) == 0x1002U);
  check(record_word(9U, 0x2eU) == 10U);
  check(record_word(9U, 0x30U) == 4U);
  check(record_u32(9U, 0x34U) == 0x00494932U);
  check(record_word(9U, 0x3cU) == 0xffffU);

  seed_differential_game_status_state(0U, 0U);
  set_differential_game_status_word(0x0049cee4U, 0x1234U);
  initializer_record = status_record_object_426aa8(9U);
  set_word(0x0049cf68U + 9U * 0x40U + 0x28U, 0xaaaaU);
  check(initialize_status_record_428c1e(
            0x1005U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0x1000U,
            initializer_record) == 9U);
  check(game_status_snapshot().selected_word_49cee4 == 0x1234U);
  check((record_word(9U, 0x28U) & 0x4001U) == 0x4001U);
  check(record_word(9U, 0x28U) == 0xeaabU);

  seed_differential_game_status_state(0U, 0U);
  for (std::uint16_t index = 0U; index < 0x80U; ++index) {
    set_word(0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U +
                 0x28U,
             0x8000U);
  }
  set_word(0x0049cf68U + 3U * 0x40U + 0x28U, 0U);
  set_word(0x0049cf68U + 4U * 0x40U + 0x28U, 0U);
  for (std::uint32_t address = 0x0049efb0U; address < 0x0049efbfU;
       ++address) {
    set_differential_game_status_value(address, 0xffU);
  }
  for (std::uint32_t address = 0x00498060U; address < 0x0049806fU;
       ++address) {
    set_differential_game_status_value(address, 0U);
  }
  status_record_dependencies().initialize_record_slot_426c6a =
      &scripted_slot_initializer;
  status_record_dependencies().container_extent_47fa40 =
      &scripted_container_extent;
  initialized_slot_calls = 0U;
  auto* created = create_status_record_426db2(0x2345U, 5U);
  check(created == status_record_object_426aa8(3U));
  check(record_word(3U, 0x3aU) == 0x2345U);
  check(record_word(3U, 0x28U) == 0x8000U);
  check(record_u32(3U, 0x10U) == 0x12345678U);
  check(initialized_slot_calls == 1U);
  check(initialized_slot_type == 5U && initialized_slot_index == 0U);
  created = create_status_record_426db2(0x2346U, 5U);
  check(created == status_record_object_426aa8(4U));
  check(initialized_slot_calls == 1U);
  check(container_pointer_argument == 0U);
  check(create_status_record_426db2(1U, 0x00ceU) ==
        status_record_end_426aa8());

  seed_differential_game_status_state(0U, 0U);
  status_record_dependencies().source_record_4268cc = &scripted_source;
  status_record_dependencies().create_record_426db2 = &scripted_create;
  status_record_dependencies().search_record_position_429017 =
      &scripted_search;
  status_record_dependencies().choose_record_position_428dab =
      &scripted_choose;
  status_record_dependencies().validate_map_footprint_42830a =
      &scripted_validation;
  std::memset(source_object.data(), 0, source_object.size());
  const std::uint16_t source_word = 0x1002U;
  std::memcpy(source_object.data(), &source_word, sizeof(source_word));
  source_object[2] = 7U;
  validation_result = 0U;
  validation_calls = 0U;
  create_result = status_record_object_426aa8(9U);
  search_calls = 0U;
  choose_calls = 0U;
  check(create_status_record_with_fallback_428eb0(
            0x1005U, 11U, 13U, 17U, 19U, 23U, 29U, 31U, 0x1000U) == 9U);
  check(record_word(9U, 0x04U) == 11U && record_word(9U, 0x06U) == 13U);
  check(record_word(9U, 0x08U) == 0U);
  check(record_word(9U, 0x0aU) == 19U);
  check(record_word(9U, 0x0cU) == 23U);
  check(record_word(9U, 0x0eU) == 29U);
  check(record_word(9U, 0x2eU) == 31U);
  check(record_word(9U, 0x2cU) == 0x1000U);
  check(search_calls == 0U && choose_calls == 0U);

  validation_result = 0xffffU;
  validation_calls = 0U;
  search_result = 0U;
  check(create_status_record_with_fallback_428eb0(
            0x1005U, 11U, 13U, 17U, 19U, 23U, 29U, 31U, 0x1000U) == 9U);
  check(search_calls == 0U && choose_calls == 1U);
  check(record_word(9U, 0x04U) == 83U && record_word(9U, 0x06U) == 89U);

  search_calls = 0U;
  choose_calls = 0U;
  search_result = 1U;
  create_result = status_record_object_426aa8(9U);
  check(create_status_record_with_fallback_428eb0(
            0x1000U, 11U, 13U, 17U, 19U, 23U, 29U, 31U, 0x1000U) == 9U);
  check(search_calls == 1U && choose_calls == 0U);
  check(record_word(9U, 0x04U) == 73U && record_word(9U, 0x06U) == 79U);

  create_result = status_record_end_426aa8();
  check(create_status_record_with_fallback_428eb0(
            0x1005U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U) == 0x80U);
  source_object[0] = 2U;
  source_object[1] = 0U;
  create_result = status_record_object_426aa8(9U);
  check(create_status_record_with_fallback_428eb0(
            0x1005U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U) == 0xffffffffU);
  seed_record(10U, 0x1005U, 0x8000U, 0U, 0U, 0U);
  check(create_status_record_with_fallback_428eb0(
            0x1005U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U) == 0x80U);

  status_record_dependencies().restore_palette_41e405 = &scripted_restore;
  status_record_dependencies().finish_record_selection_426abd =
      &scripted_finish;
  set_differential_status_base_record(0U, 0U, 0U, 0U);
  set_differential_status_base_record(1U, 0x8000U, 0x0041U, 0x0043U);
  restore_calls = 0U;
  finish_calls = 0U;
  std::uint16_t base_x = 0U;
  std::uint16_t base_y = 0U;
  check(search_status_record_position_429017(&base_x, &base_y) == 1U);
  check(base_x == 0x0041U && base_y == 0x0043U);
  check(restore_calls == 1U && finish_calls == 1U);
  set_differential_status_base_record(1U, 0U, 0U, 0U);
  check(search_status_record_position_429017(&base_x, &base_y) == 0U);

  status_record_dependencies().create_with_fallback_428eb0 =
      &scripted_typed_create;
  typed_create_calls = 0U;
  check(create_typed_status_record_42909d(
            0x2345U, 7U, 9U, 11U, 0x0006U, 0x20U) == 0xffffU);
  check(typed_create_calls == 1U);
  check(typed_create_arguments[0] == 0x3345U);
  check(typed_create_arguments[1] == 7U);
  check(typed_create_arguments[2] == 9U);
  check(typed_create_arguments[3] == 11U);
  check(typed_create_arguments[4] == 3U);
  check(typed_create_arguments[5] == 3U);
  check(typed_create_arguments[6] == 1U);
  check(typed_create_arguments[7] == 2U);
  check(typed_create_arguments[8] == 0U);

  seed_record(12U, 0x1234U, 0x8000U, 0U, 0U, 0U);
  set_word(0x0049cf68U + 12U * 0x40U + 0x30U, 4U);
  check(status_record_is_not_four_4290fb(0x1234) == 0U);
  set_word(0x0049cf68U + 12U * 0x40U + 0x30U, 5U);
  check(status_record_is_not_four_4290fb(0x1234) == 1U);
  check(status_record_is_not_four_4290fb(0x7000) == 0xffffU);

  status_record_dependencies().record_address_426aa8 =
      &scripted_record_address;
  set_selected_status_record_word_49cee4(0xffffU);
  check(finish_status_record_selection_426abd() == 0xabcdef01U);
  check(selected_record_index == 0x80U);
  set_selected_status_record_word_49cee4(0x1234U);
  check(finish_status_record_selection_426abd() == 0xabcdef01U);
  check(selected_record_index == 0x1234U);

  seed_record(12U, 0x1234U, 0x8000U, 0U, 0U, 0U);
  set_selected_status_record_word_49cee4(12U);
  check(selected_status_record_is_active_426af3() == 1U);
  seed_record(12U, 0x1234U, 0U, 0U, 0U, 0U);
  check(selected_status_record_is_active_426af3() == 0U);
  set_selected_status_record_word_49cee4(0xffffU);
  check(selected_status_record_is_active_426af3() == 0U);
  set_selected_status_record_word_49cee4(0x0123U);
  check(selected_status_record_is_active_426af3() == 0U);

  status_record_dependencies().reset_resource_4032b0 =
      &scripted_resource_reset;
  status_record_dependencies().open_resource_41fb35 =
      &scripted_resource_open;
  status_record_dependencies().decode_resource_41fc89 =
      &scripted_resource_decode;
  status_record_dependencies().close_resource_4192c5 =
      &scripted_resource_close;
  status_record_dependencies().destroy_resource_4032d0 =
      &scripted_resource_destroy;
  status_record_dependencies().copy_map_block_41ee53 =
      &scripted_map_copy;
  status_record_dependencies().container_extent_47fa40 =
      &scripted_container_extent_map;
  map_resource.fill(0U);
  resource_reset_calls = 0U;
  resource_open_calls = 0U;
  resource_decode_calls = 0U;
  resource_close_calls = 0U;
  resource_destroy_calls = 0U;
  resource_copy_calls = 0U;
  resource_slot_offset = 0U;
  first_resource_index = -1;
  second_resource_index = -1;
  closed_handle = 0U;
  destroyed_handle = 0U;
  set_map_resource_selection_48baec(0x1234U);
  initialize_status_record_slot_426c6a(0x8005U, 3U);
  check(resource_reset_calls == 1U);
  check(resource_open_calls == 1U);
  check(resource_decode_calls == 2U);
  check(first_resource_index == 0x000a);
  check(second_resource_index == 0x000b);
  check(closed_handle == 0x13572468U);
  check(resource_close_calls == 1U);
  check(resource_destroy_calls == 1U);
  check(destroyed_handle == 0U);
  check(resource_copy_calls == 2U);
  check(resource_slot_offset == 3U * 0x0003c000U);
  check(map_resource_selection_48baec() == 0xffffU);
  for (std::uint32_t row = 0U; row < 0x500U; ++row) {
    for (std::uint32_t column = 0U; column < 0x30U; ++column) {
      const auto offset = row * 0x30U + column;
      check(map_resource[0x2d000U + offset] ==
            map_resource[row * 0x30U + 0x2fU - column]);
      check(map_resource[0x0f000U + offset] ==
            map_resource[0x1e000U + row * 0x30U + 0x2fU - column]);
    }
  }

  reset_status_record_dependencies();
  return 0;
}
