#include <caocao/native/status_records.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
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
constexpr std::uintptr_t kNativeStatusBaseRecords = 0x0049CF30U;
constexpr char kMapObjectResource[] = "PMAPOBJ.E5";

std::array<std::uint8_t, kStatusBaseRecordCount * kStatusBaseRecordStride>
    bases{};

StatusBaseRecordState& bases_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<StatusBaseRecordState*>(
        kNativeStatusBaseRecords);
  }
  return bases;
}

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
  return clear_first_u32_and_return(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index,
    void* output) noexcept {
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* handle) noexcept {
  return close_owned_handle(handle);
}

std::uint32_t __fastcall default_destroy_resource(
    std::uint32_t* handle) noexcept {
  return destroy_action_record(handle);
}

void __cdecl default_copy_map_block(
    std::uint16_t width, std::int32_t rows,
    const void* source, void* destination) noexcept {
  const auto* source_bytes =
      static_cast<const std::uint8_t*>(source);
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  for (std::int32_t row = 0; row < rows; ++row) {
    const auto offset = static_cast<std::size_t>(row) * width;
    reverse_copy_u16(
        source_bytes + offset, destination_bytes + offset, width);
  }
}

const StatusRecordDependencies kDefaultDependencies = {
    &render_status_map_status_record_dependencies,
    &random_modulo,
    &validate_map_footprint,
    &status_source_object,
    &create_status_record,
    &initialize_status_record_slot,
    &container_extent_pointer,
    &search_status_record_position,
    &choose_free_record_position,
    &restore_loaded_palette,
    &finish_status_record_selection,
    &record_address,
    &create_status_record_with_fallback,
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_destroy_resource,
    &default_copy_map_block,
    &advance_status_record,
    &lookup_input_byte,
    &advance_by_lookup_byte,
};

StatusRecordDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusRecordDependencies& status_record_dependencies() noexcept {
  return dependencies;
}

void reset_status_record_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t lookup_status_record(
    std::int16_t identifier) noexcept {
  const auto expected = static_cast<std::uint16_t>(identifier);
  for (std::uint16_t index = 0; index < kRecordCount; ++index) {
    const auto* record = status_record_object(index);
    if ((field_u16_select_status_objects(record) & 0x8000U) != 0U &&
        field_u16_lookup_status_record(record) == expected) {
      return index;
    }
  }
  return kMissingRecord;
}

void* status_record_coordinates_default_status_coordinates(
    const void* identifier) noexcept {
  const auto index = lookup_status_record(
      static_cast<std::int16_t>(field_u16_compare_session_mode0(identifier)));
  if (index == kMissingRecord) return nullptr;

  const auto* record = status_record_object(index);
  std::uint16_t x = 0U;
  std::uint16_t y = 0U;
  copy_word_pair_status_record_coordinates(record, &x, &y);
  set_status_record_coordinates(x, y);

  return status_record_coordinates_build_status_path();
}

std::uint32_t classify_status_record(
    const void* identifier) noexcept {
  const auto index = lookup_status_record(
      static_cast<std::int16_t>(field_u16_compare_session_mode0(identifier)));
  if (index == kMissingRecord) return 0xffU;

  const auto state = field_u16_default_read_word_slot_2(
      status_record_object(index));
  if (state <= 1U) return 1U;
  if (state <= 3U) return 3U;
  return 0xffU;
}

std::uint32_t clear_status_record(
    std::int16_t identifier) noexcept {
  const auto index = lookup_status_record(identifier);
  if (index >= kRecordCount) return 0xffffU;

  clear_word_reset_game_status_objects(status_record_object(index));
  if (static_cast<std::uint16_t>(identifier) == 0x1000U) {
    set_selected_status_record_word(0xffffU);
  }
  return 0U;
}

void assign_status_record_template(
    void* record, std::uint32_t encoded_index) noexcept {
  store_u32(record, 0x34U, byte_table_status_record_constructor(encoded_index));
  store_u16(record, 0x2aU,
            static_cast<std::uint16_t>(
                byte_table_byte(encoded_index, 1U)));
}

bool __fastcall advance_status_record(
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
  if (validate_map_footprint(
          &x, &y, load_u16(record, 0x0aU), load_u16(record, 0x0cU),
          direction) == 0xffffU) {
    return false;
  }

  store_u16(record, 0x04U, x);
  store_u16(record, 0x06U, y);
  store_u16(record, 0x2eU, direction);
  return true;
}

std::uint32_t process_status_stream(void* record) noexcept {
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
      dependencies.container_extent(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4c8U)),
          load_u16(record, 0x3eU), 0U, 4U)));
  for (;;) {
    std::uint16_t entry_size = 0U;
    const auto command = dependencies.read_stream_byte(
        stream, &entry_size);
    if (command == 0xefU) return 0xffffU;
    if (processed) return 0U;

    const auto argument = static_cast<std::uint16_t>(command & 0x0fU);
    processed = true;
    if ((command & 0xf0U) == 0U) {
      dependencies.advance_status_record(record, nullptr, argument);
    } else if ((command & 0xf0U) == 0x10U) {
      store_u16(record, 0x2eU, argument);
    }

    stream = reinterpret_cast<const std::uint8_t*>(
        dependencies.advance_stream_byte(stream));
    store_u16(record, 0x3eU, static_cast<std::uint16_t>(
        load_u16(record, 0x3eU) + entry_size));
  }
}

void __cdecl maintain_status_records() noexcept {
  auto* record = static_cast<std::uint8_t*>(status_record_object(0U));
  for (std::uint16_t index = 0U; index < 0x80U; ++index) {
    if ((field_u16_select_status_objects(record) & 0x8000U) != 0U) {
      if (field_u16_maintain_status_records(record) == 2U) {
        if ((process_status_stream(record) & 0xffffU) == 0xffffU) {
          retire_status_record(record);
        }
      } else {
        retire_status_record(record);
      }
    }
    record += 0x40U;
  }
}

std::uint32_t configure_status_record(
    std::int16_t identifier, std::int16_t first_value,
    std::int16_t second_value) noexcept {
  const auto index = lookup_status_record(identifier);
  if (index >= kRecordCount) return 0xffffffffU;

  auto* record = status_record_object(index);
  store_u16_configure_status_record_slot_1(record, 0U);
  if (first_value != -1) {
    store_u16_configure_status_record_slot_2(record, static_cast<std::uint16_t>(first_value));
    assign_status_record_template(
        record, static_cast<std::uint16_t>(first_value));
  }
  if (second_value != -1) {
    store_u16_reset_game_status_objects(record,
                     static_cast<std::uint16_t>(second_value));
  }
  dependencies.render_status_map_status_record_dependencies();
  return 0U;
}

std::uint32_t initialize_status_record(
    std::uint16_t identifier, std::uint16_t field_04,
    std::uint16_t field_06, std::uint16_t field_08,
    std::uint16_t field_0a, std::uint16_t field_0c,
    std::uint16_t field_0e, std::uint16_t field_2e,
    std::uint16_t template_index, void* record) noexcept {
  std::uint16_t record_flags = 1U;
  if ((identifier & 0xf000U) == 0x1000U) {
    if (low_twelve_bits(identifier) == 0U) {
      set_selected_status_record_word(
          static_cast<std::uint16_t>(status_record_index(record)));
    } else {
      record_flags = 0x4001U;
    }
  }

  store_u16_initialize_status_record_slot_4(record, 0U);
  store_u16_reset_game_status_objects(record, field_2e);
  store_u16_initialize_status_record_slot_3(record, 0U);
  store_u16_configure_status_record_slot_1(record, 0U);
  store_u16_initialize_status_record_slot_2(record, 0U);
  store_u16_default_store_slot_2(record, 0U);
  store_u16_default_store_slot_3(record, field_04);
  store_u16_default_store_slot_4(record, field_06);
  store_u16_default_store_slot_1(record, field_08);
  store_u16_default_store_slot_6(record, field_0a);
  store_u16_default_store_slot_5(record, field_0c);
  store_u16_initialize_status_record_slot_5(record, field_0e);
  store_word_pair_status_render_dependencies(record, 0xffffU, 0xffffU);
  store_word_pair_initialize_status_record(record, 0xffffU, 0xffffU);
  store_u16_initialize_status_record_slot_1(record, 4U);
  store_u16_default_store_slot(record, 0xffffU);
  set_word_bits_28(record, record_flags, record_flags);
  store_u16_configure_status_record_slot_2(record, template_index);
  assign_status_record_template(record, template_index);
  return static_cast<std::uint16_t>(status_record_index(record));
}

void __cdecl retire_status_record(void* record) noexcept {
  store_u16_initialize_status_record_slot_1(record, 4U);
  clear_global_bit(field_u16_retire_status_record(record));
  store_u16_default_store_slot(record, 0xffffU);
}

void choose_free_record_position(
    std::uint16_t* x, std::uint16_t* y,
    std::uint16_t avoid_occupied) noexcept {
  for (;;) {
    *x = static_cast<std::uint16_t>(dependencies.random_modulo(100U));
    *y = static_cast<std::uint16_t>(dependencies.random_modulo(100U));
    if (dependencies.validate_map_footprint(
            x, y, 3U, 3U, 4U) == 0xffffU) {
      continue;
    }
    if (avoid_occupied != 1U) return;

    std::uint16_t index = 0U;
    for (; index < kRecordCount; ++index) {
      const auto* record = status_record_object(index);
      if ((field_u16_select_status_objects(record) & 0x8000U) != 0U &&
          *x == field_u16_sort_status_objects_slot_1(record) &&
          *y == field_u16_sort_status_objects_slot_3(record)) {
        break;
      }
    }
    if (index == kRecordCount) return;
  }
}

void* status_source_object(std::uint16_t identifier) noexcept {
  if ((identifier & 0xf000U) == 0x1000U) {
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        record_table_entry(identifier & 0x0fffU)));
  }
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004a1100U));
}

std::uint32_t release_status_source(std::uint16_t identifier) noexcept {
  if ((identifier & 0xf000U) == 0x1000U) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        copy_nondigits(dependencies.source_record(identifier))));
  }
  return static_cast<std::uint32_t>(pointer_offset_release_status_source(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004a1100U))));
}

void initialize_status_record_slot(
    std::uint16_t type, std::uint16_t slot) noexcept {
  std::array<std::uint8_t, 0x114> resource{};
  (void)dependencies.reset_resource(resource.data());

  const auto encoded_index = static_cast<std::uint16_t>(type << 1U);
  set_map_resource_selection(0xffffU);
  const auto base_value = dependencies.container_extent(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4a8U)),
      static_cast<std::uint32_t>(slot) * 0x0003c000U, 0U, 4U);
  auto* const base = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(base_value));
  auto* const secondary = base + 0x1e000U;

  (void)dependencies.open_resource(
      resource.data(), nullptr, kMapObjectResource);
  (void)dependencies.decode_resource_initialize_status_record_slot(
      resource.data(), nullptr, encoded_index, secondary);
  (void)dependencies.decode_resource_initialize_status_record_slot(
      resource.data(), nullptr,
      static_cast<std::int32_t>(encoded_index) + 1, base);

  auto* const handle = reinterpret_cast<std::uint32_t*>(resource.data());
  (void)dependencies.close_resource(handle);
  dependencies.copy_map_block(
      0x30U, 0x500, base, secondary + 0xf000U);
  dependencies.copy_map_block(
      0x30U, 0x500, secondary, base + 0xf000U);
  (void)dependencies.destroy_resource(handle);
}

void* create_status_record(
    std::uint16_t identifier, std::uint16_t type) noexcept {
  if (type >= 0x00ceU) return status_record_end();

  std::uint16_t record_index = 0U;
  void* record = nullptr;
  for (; record_index < kRecordCount; ++record_index) {
    record = status_record_object(record_index);
    if ((field_u16_select_status_objects(record) & 0x8000U) == 0U) break;
  }
  if (record_index == kRecordCount) return status_record_end();

  store_u16_create_status_record(record, identifier);
  clear_word_reset_game_status_objects(record);
  set_word_bits_28(record, 0x8000U, 0x8000U);

  std::uint16_t slot = find_state_slot(type);
  if (slot == 15U) {
    slot = assign_status_slot(type);
    dependencies.initialize_record_slot(type, slot);
  }
  age_game_status_slots(slot);
  const auto data = dependencies.container_extent(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004ae4a8U)),
      static_cast<std::uint32_t>(slot) * 0x0003c000U, 0U, 4U);
  store_u32(record, 0x10U, data);
  return record;
}

std::uint32_t create_status_record_with_fallback(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t template_index) noexcept {
  if (lookup_status_record(
          static_cast<std::int16_t>(identifier)) < kRecordCount) {
    return 0x80U;
  }

  const auto* source = static_cast<const std::uint8_t*>(
      dependencies.source_record(identifier));
  if (high_nibble_create_status_record_with_fallback(source) != 0x1000U) return 0xffffffffU;

  auto* record = dependencies.create_record(
      field_u16_compare_session_mode0(source), field_u8_create_status_record_with_fallback(source));
  if (record == status_record_end()) return 0x80U;

  if (dependencies.validate_map_footprint(
          &x, &y, 3U, 3U, 4U) == 0xffffU) {
    if (low_twelve_bits(identifier) == 0U) {
      if (dependencies.search_record_position(&x, &y) == 0U) {
        dependencies.choose_record_position(&x, &y, 1U);
      }
    } else {
      dependencies.choose_record_position(&x, &y, 1U);
    }
  }

  return initialize_status_record(
      identifier, x, y, 0U, field_0a, field_0c, field_0e, field_2e,
      template_index, record);
}

std::uint32_t search_status_record_position(
    std::uint16_t* x, std::uint16_t* y) noexcept {
  dependencies.restore_palette();
  dependencies.finish_record_selection();

  auto& base_records = bases_storage();
  for (std::uint32_t index = 0U; index < 4U; ++index) {
    const auto* record = base_records.data() +
        static_cast<std::size_t>(index) * kStatusBaseRecordStride;
    if ((load_u16(record, 0U) & 0x8000U) != 0U) {
      *x = load_u16(record, 2U);
      *y = load_u16(record, 4U);
      return 1U;
    }
  }
  return 0U;
}

std::uint32_t create_typed_status_record(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t field_08, std::uint16_t field_0a,
    std::uint16_t template_index) noexcept {
  const auto masked_field_0a = static_cast<std::uint16_t>(field_0a & 3U);
  const auto bounded_template = template_index > 0x12U
      ? static_cast<std::uint16_t>(0U) : template_index;
  dependencies.create_with_fallback(
      static_cast<std::uint16_t>(identifier | 0x1000U),
      x, y, field_08, 3U, 3U, 1U, masked_field_0a,
      bounded_template);
  return 0xffffU;
}

std::uint32_t status_record_is_not_four(
    std::int16_t identifier) noexcept {
  const auto index = lookup_status_record(identifier);
  if (index >= kRecordCount) return 0xffffU;
  return field_u16_maintain_status_records(status_record_object(index)) == 4U
      ? 0U : 1U;
}

std::uint32_t finish_status_record_selection() noexcept {
  auto selected = game_status_snapshot().selected_word;
  if (selected == 0xffffU) selected = 0x80U;
  return dependencies.record_address(selected);
}

std::uint32_t selected_status_record_is_active() noexcept {
  const auto selected = game_status_snapshot().selected_word;
  if (selected == 0xffffU) return 0U;
  (void)finish_status_record_selection();
  if (selected >= kRecordCount) return 0U;
  return (field_u16_select_status_objects(status_record_object(selected)) & 0x8000U)
      != 0U ? 1U : 0U;
}

void set_differential_status_base_record(
    std::uint16_t index, std::uint16_t marker,
    std::uint16_t x, std::uint16_t y) noexcept {
  if (index >= kStatusBaseRecordCount) return;
  auto* record = bases_storage().data() +
      static_cast<std::size_t>(index) * kStatusBaseRecordStride;
  store_u16(record, 0U, marker);
  store_u16(record, 2U, x);
  store_u16(record, 4U, y);
}

void clear_differential_status_base_records() noexcept {
  bases_storage().fill(0U);
}

const StatusBaseRecordState& status_base_record_snapshot() noexcept {
  return bases_storage();
}

}  // namespace caocao::native
