#include <caocao/native/status_records.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/status_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint16_t kMissingRecord = 0xffffU;
constexpr std::uint32_t kRecordCount = 0x80U;
constexpr std::uint32_t kStatusBaseRecordCount = 4U;
constexpr std::uint32_t kStatusBaseRecordStride = 0x0eU;
constexpr char kMapObjectResource[] = "PMAPOBJ.E5";

std::array<std::uint8_t, kStatusBaseRecordCount * kStatusBaseRecordStride>
    bases_49cf30{};

std::uint16_t load_u16(const void* object, std::size_t offset) noexcept {
  std::uint16_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u16(void* object, std::size_t offset,
               std::uint16_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* __fastcall default_reset_resource(
    void* resource) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index,
    void* output) noexcept {
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* handle) noexcept {
  return close_owned_handle_4192c5(handle);
}

std::uint32_t __fastcall default_destroy_resource(
    std::uint32_t* handle) noexcept {
  return destroy_action_record_4032d0(handle);
}

void __cdecl default_copy_map_block(
    std::uint16_t width, std::int32_t rows,
    const void* source, void* destination) noexcept {
  const auto* source_bytes =
      static_cast<const std::uint8_t*>(source);
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  for (std::int32_t row = 0; row < rows; ++row) {
    const auto offset = static_cast<std::size_t>(row) * width;
    reverse_copy_u16_41edf7(
        source_bytes + offset, destination_bytes + offset, width);
  }
}

const StatusRecordDependencies kDefaultDependencies = {
    &render_status_map_428b05,
    &random_modulo_47fb13,
    &validate_map_footprint_42830a,
    &status_source_object_4268cc,
    &create_status_record_426db2,
    &initialize_status_record_slot_426c6a,
    &container_extent_pointer_47fa40,
    &search_status_record_position_429017,
    &choose_free_record_position_428dab,
    &restore_loaded_palette_41e405,
    &finish_status_record_selection_426abd,
    &record_address_426aa8,
    &create_status_record_with_fallback_428eb0,
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_destroy_resource,
    &default_copy_map_block,
    &advance_status_record_42a4f5,
    &lookup_input_byte_427f04,
    &advance_by_lookup_byte_427f2e,
};

StatusRecordDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusRecordDependencies& status_record_dependencies() noexcept {
  return dependencies;
}

void reset_status_record_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t lookup_status_record_42896a(
    std::int16_t identifier) noexcept {
  const auto expected = static_cast<std::uint16_t>(identifier);
  for (std::uint16_t index = 0; index < kRecordCount; ++index) {
    const auto* record = status_record_object_426aa8(index);
    if ((field_u16_418e50(record) & 0x8000U) != 0U &&
        field_u16_42ac90(record) == expected) {
      return index;
    }
  }
  return kMissingRecord;
}

void* status_record_coordinates_4289f8(
    const void* identifier) noexcept {
  const auto index = lookup_status_record_42896a(
      static_cast<std::int16_t>(field_u16_42a910(identifier)));
  if (index == kMissingRecord) return nullptr;

  const auto* record = status_record_object_426aa8(index);
  std::uint16_t x = 0U;
  std::uint16_t y = 0U;
  copy_word_pair_42ae90(record, &x, &y);
  set_status_record_coordinates_49ced8(x, y);

  return status_record_coordinates_49ced8();
}

std::uint32_t classify_status_record_428a69(
    const void* identifier) noexcept {
  const auto index = lookup_status_record_42896a(
      static_cast<std::int16_t>(field_u16_42a910(identifier)));
  if (index == kMissingRecord) return 0xffU;

  const auto state = field_u16_42af70(
      status_record_object_426aa8(index));
  if (state <= 1U) return 1U;
  if (state <= 3U) return 3U;
  return 0xffU;
}

std::uint32_t clear_status_record_428b22(
    std::int16_t identifier) noexcept {
  const auto index = lookup_status_record_42896a(identifier);
  if (index >= kRecordCount) return 0xffffU;

  clear_word_42abf0(status_record_object_426aa8(index));
  if (static_cast<std::uint16_t>(identifier) == 0x1000U) {
    set_selected_status_record_word_49cee4(0xffffU);
  }
  return 0U;
}

void assign_status_record_template_42a4b0(
    void* record, std::uint32_t encoded_index) noexcept {
  store_u32(record, 0x34U, byte_table_426871(encoded_index));
  store_u16(record, 0x2aU,
            static_cast<std::uint16_t>(
                byte_table_byte_426871(encoded_index, 1U)));
}

bool __fastcall advance_status_record_42a4f5(
    void* record, void*, std::uint16_t direction) noexcept {
  auto template_index = static_cast<std::uint16_t>(
      load_u16(record, 0x1aU) + 1U);
  auto* const record_bytes = static_cast<std::uint8_t*>(record);
  const std::uint8_t* stream = nullptr;
  std::memcpy(&stream, record_bytes + 0x34U, sizeof(stream));
  if (static_cast<std::uint16_t>(stream[0]) <= template_index) {
    template_index = 0U;
  }
  store_u16(record, 0x1aU, template_index);
  store_u16(record, 0x2aU, static_cast<std::uint16_t>(
      stream[static_cast<std::size_t>(template_index) + 1U]));

  auto x = load_u16(record, 0x04U);
  auto y = load_u16(record, 0x06U);
  if (validate_map_footprint_42830a(
          &x, &y, load_u16(record, 0x0aU), load_u16(record, 0x0cU),
          direction) == 0xffffU) {
    return false;
  }

  store_u16(record, 0x04U, x);
  store_u16(record, 0x06U, y);
  store_u16(record, 0x2eU, direction);
  return true;
}

std::uint32_t process_status_stream_42a361(void* record) noexcept {
  const auto current = load_u16(record, 0x00U);
  const auto index = load_u16(record, 0x02U);
  if (current > index) {
    store_u16(record, 0x02U, static_cast<std::uint16_t>(index + 1U));
    return static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(record) & 0xffff0000U);
  }

  store_u16(record, 0x02U, 0U);
  bool processed = false;
  if (load_u16(record, 0x3cU) == 0xffffU) return 0xffffU;

  auto* stream = reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(
      dependencies.container_extent_47fa40(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
          load_u16(record, 0x3eU), 0U, 4U)));
  for (;;) {
    std::uint16_t entry_size = 0U;
    const auto command = dependencies.read_stream_byte_427f04(
        stream, &entry_size);
    if (command == 0xefU) return 0xffffU;
    if (processed) return 0U;

    const auto argument = static_cast<std::uint16_t>(command & 0x0fU);
    processed = true;
    if ((command & 0xf0U) == 0U) {
      dependencies.advance_status_record_42a4f5(record, nullptr, argument);
    } else if ((command & 0xf0U) == 0x10U) {
      store_u16(record, 0x2eU, argument);
    }

    stream = reinterpret_cast<const std::uint8_t*>(
        dependencies.advance_stream_byte_427f2e(stream));
    store_u16(record, 0x3eU, static_cast<std::uint16_t>(
        load_u16(record, 0x3eU) + entry_size));
  }
}

void __cdecl maintain_status_records_429c95() noexcept {
  auto* record = static_cast<std::uint8_t*>(status_record_object_426aa8(0U));
  for (std::uint16_t index = 0U; index < 0x80U; ++index) {
    if ((field_u16_418e50(record) & 0x8000U) != 0U) {
      if (field_u16_418e70(record) == 2U) {
        if ((process_status_stream_42a361(record) & 0xffffU) == 0xffffU) {
          retire_status_record_429d44(record);
        }
      } else {
        retire_status_record_429d44(record);
      }
    }
    record += 0x40U;
  }
}

std::uint32_t configure_status_record_428b87(
    std::int16_t identifier, std::int16_t first_value,
    std::int16_t second_value) noexcept {
  const auto index = lookup_status_record_42896a(identifier);
  if (index >= kRecordCount) return 0xffffffffU;

  auto* record = status_record_object_426aa8(index);
  store_u16_42acb0(record, 0U);
  if (first_value != -1) {
    store_u16_42af30(record, static_cast<std::uint16_t>(first_value));
    assign_status_record_template_42a4b0(
        record, static_cast<std::uint16_t>(first_value));
  }
  if (second_value != -1) {
    store_u16_42af50(record,
                     static_cast<std::uint16_t>(second_value));
  }
  dependencies.render_status_map_428b05();
  return 0U;
}

std::uint32_t initialize_status_record_428c1e(
    std::uint16_t identifier, std::uint16_t field_04,
    std::uint16_t field_06, std::uint16_t field_08,
    std::uint16_t field_0a, std::uint16_t field_0c,
    std::uint16_t field_0e, std::uint16_t field_2e,
    std::uint16_t template_index, void* record) noexcept {
  std::uint16_t record_flags = 1U;
  if ((identifier & 0xf000U) == 0x1000U) {
    if (low_twelve_bits_4268bc(identifier) == 0U) {
      set_selected_status_record_word_49cee4(
          static_cast<std::uint16_t>(status_record_index_42689a(record)));
    } else {
      record_flags = 0x4001U;
    }
  }

  store_u16_42ac30(record, 0U);
  store_u16_42af50(record, field_2e);
  store_u16_42ac10(record, 0U);
  store_u16_42acb0(record, 0U);
  store_u16_40e180(record, 0U);
  store_u16_42ac50(record, 0U);
  store_u16_42ad90(record, field_04);
  store_u16_42adb0(record, field_06);
  store_u16_42aa40(record, field_08);
  store_u16_42acd0(record, field_0a);
  store_u16_42aa60(record, field_0c);
  store_u16_42ad30(record, field_0e);
  store_word_pair_42ae60(record, 0xffffU, 0xffffU);
  store_word_pair_42aec0(record, 0xffffU, 0xffffU);
  store_u16_42af90(record, 4U);
  store_u16_42aef0(record, 0xffffU);
  set_word_bits_28_42ae10(record, record_flags, record_flags);
  store_u16_42af30(record, template_index);
  assign_status_record_template_42a4b0(record, template_index);
  return static_cast<std::uint16_t>(status_record_index_42689a(record));
}

void __cdecl retire_status_record_429d44(void* record) noexcept {
  store_u16_42af90(record, 4U);
  clear_global_bit_498070_42852f(field_u16_42afb0(record));
  store_u16_42aef0(record, 0xffffU);
}

void choose_free_record_position_428dab(
    std::uint16_t* x, std::uint16_t* y,
    std::uint16_t avoid_occupied) noexcept {
  for (;;) {
    *x = static_cast<std::uint16_t>(dependencies.random_modulo_47fb13(100U));
    *y = static_cast<std::uint16_t>(dependencies.random_modulo_47fb13(100U));
    if (dependencies.validate_map_footprint_42830a(
            x, y, 3U, 3U, 4U) == 0xffffU) {
      continue;
    }
    if (avoid_occupied != 1U) return;

    std::uint16_t index = 0U;
    for (; index < kRecordCount; ++index) {
      const auto* record = status_record_object_426aa8(index);
      if ((field_u16_418e50(record) & 0x8000U) != 0U &&
          *x == field_u16_42aa20(record) &&
          *y == field_u16_42add0(record)) {
        break;
      }
    }
    if (index == kRecordCount) return;
  }
}

void* status_source_object_4268cc(std::uint16_t identifier) noexcept {
  if ((identifier & 0xf000U) == 0x1000U) {
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        record_table_entry_40be60(identifier & 0x0fffU)));
  }
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004a1100U));
}

void release_status_source_426923(std::uint16_t identifier) noexcept {
  if ((identifier & 0xf000U) == 0x1000U) {
    (void)copy_nondigits_407757(
        dependencies.source_record_4268cc(identifier));
    return;
  }
  (void)pointer_offset_42aad0(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004a1100U)));
}

void initialize_status_record_slot_426c6a(
    std::uint16_t type, std::uint16_t slot) noexcept {
  std::array<std::uint8_t, 0x114> resource{};
  (void)dependencies.reset_resource_4032b0(resource.data());

  const auto encoded_index = static_cast<std::uint16_t>(type << 1U);
  set_map_resource_selection_48baec(0xffffU);
  const auto base_value = dependencies.container_extent_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4a8U)),
      static_cast<std::uint32_t>(slot) * 0x0003c000U, 0U, 4U);
  auto* const base = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(base_value));
  auto* const secondary = base + 0x1e000U;

  (void)dependencies.open_resource_41fb35(
      resource.data(), nullptr, kMapObjectResource);
  (void)dependencies.decode_resource_41fc89(
      resource.data(), nullptr, encoded_index, secondary);
  (void)dependencies.decode_resource_41fc89(
      resource.data(), nullptr,
      static_cast<std::int32_t>(encoded_index) + 1, base);

  auto* const handle = reinterpret_cast<std::uint32_t*>(resource.data());
  (void)dependencies.close_resource_4192c5(handle);
  dependencies.copy_map_block_41ee53(
      0x30U, 0x500, base, secondary + 0xf000U);
  dependencies.copy_map_block_41ee53(
      0x30U, 0x500, secondary, base + 0xf000U);
  (void)dependencies.destroy_resource_4032d0(handle);
}

void* create_status_record_426db2(
    std::uint16_t identifier, std::uint16_t type) noexcept {
  if (type >= 0x00ceU) return status_record_end_426aa8();

  std::uint16_t record_index = 0U;
  void* record = nullptr;
  for (; record_index < kRecordCount; ++record_index) {
    record = status_record_object_426aa8(record_index);
    if ((field_u16_418e50(record) & 0x8000U) == 0U) break;
  }
  if (record_index == kRecordCount) return status_record_end_426aa8();

  store_u16_42ac70(record, identifier);
  clear_word_42abf0(record);
  set_word_bits_28_42ae10(record, 0x8000U, 0x8000U);

  std::uint16_t slot = find_state_slot_426efe(type);
  if (slot == 15U) {
    slot = assign_status_slot_426ff1(type);
    dependencies.initialize_record_slot_426c6a(type, slot);
  }
  age_game_status_slots_426f52(slot);
  const auto data = dependencies.container_extent_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4a8U)),
      static_cast<std::uint32_t>(slot) * 0x0003c000U, 0U, 4U);
  store_u32(record, 0x10U, data);
  return record;
}

std::uint32_t create_status_record_with_fallback_428eb0(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t template_index) noexcept {
  if (lookup_status_record_42896a(
          static_cast<std::int16_t>(identifier)) < kRecordCount) {
    return 0x80U;
  }

  const auto* source = static_cast<const std::uint8_t*>(
      dependencies.source_record_4268cc(identifier));
  if (high_nibble_42a930(source) != 0x1000U) return 0xffffffffU;

  auto* record = dependencies.create_record_426db2(
      field_u16_42a910(source), field_u8_42a950(source));
  if (record == status_record_end_426aa8()) return 0x80U;

  if (dependencies.validate_map_footprint_42830a(
          &x, &y, 3U, 3U, 4U) == 0xffffU) {
    if (low_twelve_bits_4268bc(identifier) == 0U) {
      if (dependencies.search_record_position_429017(&x, &y) == 0U) {
        dependencies.choose_record_position_428dab(&x, &y, 1U);
      }
    } else {
      dependencies.choose_record_position_428dab(&x, &y, 1U);
    }
  }

  return initialize_status_record_428c1e(
      identifier, x, y, 0U, field_0a, field_0c, field_0e, field_2e,
      template_index, record);
}

std::uint32_t search_status_record_position_429017(
    std::uint16_t* x, std::uint16_t* y) noexcept {
  dependencies.restore_palette_41e405();
  dependencies.finish_record_selection_426abd();

  for (std::uint32_t index = 0U; index < 4U; ++index) {
    const auto* record = bases_49cf30.data() +
        static_cast<std::size_t>(index) * kStatusBaseRecordStride;
    if ((load_u16(record, 0U) & 0x8000U) != 0U) {
      *x = load_u16(record, 2U);
      *y = load_u16(record, 4U);
      return 1U;
    }
  }
  return 0U;
}

std::uint32_t create_typed_status_record_42909d(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t template_index) noexcept {
  const auto masked_field_0a = static_cast<std::uint16_t>(field_0a & 3U);
  const auto bounded_template = template_index > 0x12U
      ? static_cast<std::uint16_t>(0U) : template_index;
  dependencies.create_with_fallback_428eb0(
      static_cast<std::uint16_t>(identifier | 0x1000U),
      x, y, field_08, 3U, 3U, 1U, masked_field_0a,
      bounded_template);
  return 0xffffU;
}

std::uint32_t status_record_is_not_four_4290fb(
    std::int16_t identifier) noexcept {
  const auto index = lookup_status_record_42896a(identifier);
  if (index >= kRecordCount) return 0xffffU;
  return field_u16_418e70(status_record_object_426aa8(index)) == 4U
      ? 0U : 1U;
}

std::uint32_t finish_status_record_selection_426abd() noexcept {
  auto selected = game_status_snapshot().selected_word_49cee4;
  if (selected == 0xffffU) selected = 0x80U;
  return dependencies.record_address_426aa8(selected);
}

std::uint32_t selected_status_record_is_active_426af3() noexcept {
  const auto selected = game_status_snapshot().selected_word_49cee4;
  if (selected == 0xffffU) return 0U;
  (void)finish_status_record_selection_426abd();
  if (selected >= kRecordCount) return 0U;
  return (field_u16_418e50(status_record_object_426aa8(selected)) & 0x8000U)
      != 0U ? 1U : 0U;
}

void set_differential_status_base_record(
    std::uint16_t index, std::uint16_t marker,
    std::uint16_t x, std::uint16_t y) noexcept {
  if (index >= kStatusBaseRecordCount) return;
  auto* record = bases_49cf30.data() +
      static_cast<std::size_t>(index) * kStatusBaseRecordStride;
  store_u16(record, 0U, marker);
  store_u16(record, 2U, x);
  store_u16(record, 4U, y);
}

void clear_differential_status_base_records() noexcept {
  bases_49cf30.fill(0U);
}

const StatusBaseRecordState& status_base_record_snapshot() noexcept {
  return bases_49cf30;
}

}  // namespace caocao::native
