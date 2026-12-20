#include <support/dialog_session_constructor_harness.hpp>

#include <caocao/native/session_initialization.hpp>

#include <algorithm>
#include <array>
#include <cstring>
#include <iomanip>
#include <iostream>

namespace {

struct ActionIconCase {
  std::uint32_t index;
  std::uint8_t byte;
};

constexpr std::array<ActionIconCase, 41> action_icon_cases = {{
    {0x000U, 0x00U}, {0x001U, 0x00U}, {0x002U, 0x00U},
    {0x003U, 0x00U}, {0x003U, 0x01U}, {0x004U, 0x02U},
    {0x00fU, 0x00U}, {0x010U, 0x01U}, {0x011U, 0x02U},
    {0x013U, 0x00U}, {0x013U, 0x01U}, {0x020U, 0x00U},
    {0x020U, 0x02U}, {0x021U, 0x00U}, {0x021U, 0x01U},
    {0x022U, 0x00U}, {0x023U, 0x00U}, {0x0aaU, 0x00U},
    {0x0abU, 0x00U}, {0x0acU, 0x00U}, {0x0adU, 0x00U},
    {0x048U, 0x00U}, {0x04cU, 0x00U}, {0x04dU, 0x00U},
    {0x051U, 0x00U}, {0x063U, 0x00U}, {0x064U, 0x00U},
    {0x065U, 0x00U}, {0x077U, 0x00U}, {0x095U, 0x00U},
    {0x0a2U, 0x00U}, {0x0a3U, 0x00U}, {0x0a4U, 0x00U},
    {0x0a5U, 0x00U}, {0x0a6U, 0x00U}, {0x0a7U, 0x00U},
    {0x0a8U, 0x00U}, {0x0a9U, 0x00U}, {0x1ffU, 0x00U},
    {0x200U, 0x00U}, {0xffffffffU, 0x00U},
}};

struct UnitActionCase {
  std::uint16_t word;
  std::uint8_t type;
  std::uint8_t action_byte;
};

constexpr std::array<UnitActionCase, 25> unit_action_cases = {{
    {0x0000U, 0x00U, 0x00U}, {0x0000U, 0x01U, 0x01U},
    {0x0000U, 0x02U, 0x02U}, {0x0001U, 0x00U, 0x00U},
    {0x0001U, 0x01U, 0x01U}, {0x0001U, 0x02U, 0x02U},
    {0x0002U, 0x00U, 0x00U}, {0x0003U, 0x00U, 0x00U},
    {0x0003U, 0x00U, 0x01U}, {0x0004U, 0x00U, 0x00U},
    {0x0004U, 0x01U, 0x01U}, {0x0004U, 0x22U, 0x10U},
    {0x0004U, 0x23U, 0x10U}, {0x0004U, 0x2bU, 0x00U},
    {0x0004U, 0x34U, 0x20U}, {0x0004U, 0x35U, 0x20U},
    {0x0004U, 0xffU, 0x20U}, {0x000fU, 0x00U, 0x01U},
    {0x0020U, 0x00U, 0x02U}, {0x0021U, 0x00U, 0x01U},
    {0x0065U, 0x00U, 0xffU}, {0x00a5U, 0x00U, 0x00U},
    {0x0200U, 0x17U, 0x00U}, {0xffffU, 0x34U, 0x00U},
    {0xff04U, 0x2bU, 0x02U},
}};

struct RecordActionCase {
  std::uint32_t record_index;
  std::uint16_t word;
  std::uint8_t type;
  std::uint8_t adjustment;
};

constexpr std::array<RecordActionCase, 10> record_action_cases = {{
    {0U, 0x0fffU, 0x03U, 0x00U},
    {0U, 0x0fffU, 0x03U, 0x02U},
    {0U, 0x0fffU, 0x03U, 0x03U},
    {0U, 0x0fffU, 0x03U, 0xffU},
    {1U, 0x0fffU, 0x0dU, 0x02U},
    {2U, 0x0fffU, 0x33U, 0x02U},
    {3U, 0x0065U, 0x00U, 0x02U},
    {4U, 0x0095U, 0x00U, 0x00U},
    {5U, 0x00a2U, 0x00U, 0x02U},
    {0x1ffU, 0x0fffU, 0x34U, 0x02U},
}};

struct SessionImageCase {
  const char* name;
  std::array<std::uint16_t, 4> words;
  std::array<std::uint8_t, 4> types;
  std::uint32_t unit_count;
  std::uint32_t drawable_count;
  std::int32_t unit_limit;
  std::uint32_t build_order_mode;
  std::uint32_t active_order_mode;
};

constexpr std::array<SessionImageCase, 5> session_image_cases = {{
    {"image-basic", {0x1234U, 0x0abcU, 0x0fffU, 0U},
     {0x02U, 0x30U, 0x45U, 0U}, 3U, 2U, 1, 2U, 1U},
    {"image-draw-all", {0x0010U, 0x0020U, 0x0030U, 0x0fffU},
     {0x00U, 0x21U, 0x22U, 0x29U}, 4U, 4U, 9, 3U, 3U},
    {"image-empty", {0U, 0U, 0U, 0U}, {0U, 0U, 0U, 0U},
     0U, 0U, 0, 0U, 0U},
    {"image-loaded-only", {0x0101U, 0x0202U, 0U, 0U},
     {0x01U, 0x02U, 0U, 0U}, 2U, 0U, -1, 1U, 5U},
    {"image-oversize", {0x0303U, 0x0404U, 0x0505U, 0U},
     {0x03U, 0x04U, 0x05U, 0U}, 3U, 9U, 8, 4U, 4U},
}};

std::array<std::uint8_t, 0x200 * 0x48> action_icon_records{};
std::array<std::uint8_t, 0x300> color_palette{};
std::array<std::uint8_t, 0x1000> color_mapping{};
std::array<std::uint8_t, 0x5000> image_resource_buffer{};
std::array<std::uint8_t, 4 * 0x900> image_session_buffer{};
std::array<std::uint32_t, 0x200> image_unit_words{};
std::uint32_t image_build_order_mode = 0;
std::uint32_t image_active_order_mode = 0;
std::uint32_t image_session_address = 0;
std::string image_events;
std::string close_events;
int close_handle_result = 1;

template <std::size_t Size>
std::uint32_t hash_block(
    const std::array<std::uint8_t, Size>& block);

const void* __cdecl select_action_icon_record(std::uint32_t index) noexcept {
  return action_icon_records.data() + index * 0x48U;
}

int __stdcall probe_close_handle(void* handle) noexcept {
  close_events += caocao::test_support::dialog_constructor_hex8(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handle))) + ';';
  return close_handle_result;
}

std::uint32_t sort_comparisons = 0;
std::uint32_t sort_context = 0;
std::string sort_events;

std::uint32_t __fastcall probe_session_action_stat(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2cU];
}

std::string action_icon_snapshot(const ActionIconCase& action_case) {
  if (action_case.index < 0x200U) {
    action_icon_records[action_case.index * 0x48U + 0x2bU] =
        action_case.byte;
  }
  const auto result = caocao::native::action_icon_code_406a75(
      action_case.index);
  return "name=action-icon-" +
      caocao::test_support::dialog_constructor_hex8(action_case.index) + '-' +
      caocao::test_support::dialog_constructor_hex8(action_case.byte) +
      " code=" + caocao::test_support::dialog_constructor_hex8(
                     static_cast<std::uint8_t>(result));
}

std::string unit_action_snapshot(const UnitActionCase& action_case) {
  std::array<std::uint8_t, 0x40> unit{};
  unit.fill(0xa5U);
  unit[0x00] = static_cast<std::uint8_t>(action_case.word);
  unit[0x01] = static_cast<std::uint8_t>(action_case.word >> 8U);
  unit[0x2b] = action_case.type;
  const auto action_index = action_case.word & 0x0fffU;
  if (action_index < 0x200U) {
    action_icon_records[action_index * 0x48U + 0x2bU] =
        action_case.action_byte;
  }
  const auto result = caocao::native::unit_action_icon_406947(
      unit.data(), nullptr);
  std::ostringstream output;
  output << "name=unit-action-" << std::hex << std::setfill('0')
         << std::setw(4) << action_case.word << '-'
         << std::setw(2) << static_cast<std::uint32_t>(action_case.type)
         << '-' << std::setw(2) << static_cast<std::uint32_t>(
                                       action_case.action_byte)
         << " result="
         << caocao::test_support::dialog_constructor_hex8(result);
  return output.str();
}

std::string record_action_snapshot(const RecordActionCase& c) {
  std::array<std::uint8_t, 8> object{};
  object.fill(0xa5U);
  const auto offset = c.record_index * 0x48U;
  std::fill_n(action_icon_records.begin() + offset, 0x48U, 0U);
  action_icon_records[offset] = static_cast<std::uint8_t>(c.word);
  action_icon_records[offset + 1U] =
      static_cast<std::uint8_t>(c.word >> 8U);
  action_icon_records[offset + 0x2bU] = c.type;
  std::memcpy(object.data(), &c.record_index, sizeof(c.record_index));
  object[5U] = c.adjustment;
  const auto result = caocao::native::record_action_icon_43fc48(
      reinterpret_cast<const std::uint32_t*>(object.data()), nullptr, 0U);
  std::ostringstream out;
  out << "name=record-action-" << std::hex << std::setfill('0');
  out << std::setw(3) << c.record_index << '-' << std::setw(4) << c.word;
  out << '-' << std::setw(2) << static_cast<std::uint32_t>(c.type);
  out << '-' << std::setw(2) << static_cast<std::uint32_t>(c.adjustment);
  out << " result=";
  out << caocao::test_support::dialog_constructor_hex8(result);
  return out.str();
}

void prepare_color_tables() {
  for (std::size_t index = 0; index < color_palette.size(); ++index) {
    color_palette[index] = static_cast<std::uint8_t>(
        (index * 37U + index / 7U * 13U) & 0x0fU);
  }
  for (std::size_t index = 0; index < color_mapping.size(); ++index) {
    color_mapping[index] = static_cast<std::uint8_t>(
        (index * 29U + index / 16U * 5U) & 0xffU);
  }
}

std::string tint_snapshot(
    const char* name, std::array<std::uint8_t, 18> pixels,
    int width, int height, std::uint8_t shade) {
  caocao::native::tint_session_image_430480(
      pixels.data(), width, height, shade);
  std::ostringstream output;
  output << "name=" << name << " hash="
         << caocao::test_support::dialog_constructor_hex8(
                hash_block(pixels))
         << " bytes=";
  for (std::size_t index = 0; index < pixels.size(); ++index) {
    if (index != 0U) output << ',';
    output << static_cast<std::uint32_t>(pixels[index]);
  }
  return output.str();
}

void* __fastcall image_reset_resource(void* resource) noexcept {
  image_events += "r;";
  *static_cast<std::uint32_t*>(resource) = 0U;
  return resource;
}

bool __fastcall image_open_resource(
    void* resource, void*, const char* path) noexcept {
  image_events += std::string("o") + (path != nullptr ? path : "") + ';';
  *static_cast<std::uint32_t*>(resource) = 0x12345678U;
  return true;
}

std::uint32_t __fastcall image_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  (void)resource;
  image_events += "d" + std::to_string(index) + ';';
  auto* const bytes = static_cast<std::uint8_t*>(output);
  for (std::size_t offset = 0; offset < 0x900U; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        index * 7U + static_cast<std::int32_t>(offset) + 3);
  }
  auto* const source = image_resource_buffer.data() + 0x3600U;
  for (std::size_t offset = 0; offset < 0x900U; ++offset) {
    source[offset] = static_cast<std::uint8_t>(
        index * 11U + static_cast<std::int32_t>(offset) + 5);
  }
  return 0x900U;
}

std::uint32_t __fastcall image_container_extent(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  (void)first_index;
  (void)count;
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  if (address == image_session_address + 0x38U) {
    return static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(
                   image_session_buffer.data())) +
           offset;
  }
  return static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(
                 image_resource_buffer.data())) +
         offset;
}

void __cdecl image_copy_bytes(
    const void* source, void* destination, std::uint32_t size) noexcept {
  image_events += "c" + std::to_string(size) + ';';
  std::memcpy(destination, source, size);
}

void __cdecl image_pump_messages() noexcept {
  image_events += "p;";
}

std::uint32_t __fastcall image_close_resource(
    std::uint32_t* resource) noexcept {
  image_events += "h" + caocao::test_support::dialog_constructor_hex8(
                       *resource) +
                  ';';
  *resource = 0U;
  return 1U;
}

void __fastcall image_clear_list(void* object) noexcept {
  auto* const base = static_cast<std::uint8_t*>(object);
  image_events += "l;";
  std::memset(base + 0x8cU, 0, 0x1eU * sizeof(std::uint32_t));
  std::memset(base + 0x28U, 0xffU, 0x0fU);
  constexpr std::uint32_t zero = 0U;
  std::memcpy(base + 0x108U, &zero, sizeof(zero));
}

void __fastcall image_order_units(
    void* object, void*, std::uint32_t mode) noexcept {
  (void)object;
  image_events += "s" + std::to_string(mode) + ';';
}

void __fastcall image_refresh_order(void* object) noexcept {
  (void)object;
  image_events += "q;";
}

std::uint16_t __fastcall image_unit_word(
    const void* unit, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(unit);
  const auto word = static_cast<std::uint16_t>(
      bytes[0] | (static_cast<std::uint16_t>(bytes[1]) << 8U));
  return static_cast<std::uint16_t>(word & 0x0fffU);
}

std::uint8_t __fastcall image_unit_icon(
    const void* unit, void*) noexcept {
  return caocao::native::unit_action_icon_406947(unit, nullptr);
}

void __cdecl image_fill(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept {
  image_events += "f" + std::to_string(width) + 'x' +
                  std::to_string(height) + ':' +
                  std::to_string(shade) + ';';
  const auto count = static_cast<std::size_t>(width) *
                     static_cast<std::size_t>(height);
  for (std::size_t index = 0; index < count; ++index) {
    pixels[index] = static_cast<std::uint8_t>(shade * 33U + index);
  }
}

std::string image_snapshot(const SessionImageCase& image_case) {
  std::array<std::uint8_t, 0x214> object{};
  object.fill(0xa5U);
  image_session_buffer.fill(0x5aU);
  image_resource_buffer.fill(0x3cU);
  image_unit_words.fill(0xaabbccddU);
  image_events.clear();
  image_session_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object.data()));
  image_build_order_mode = image_case.build_order_mode;
  image_active_order_mode = image_case.active_order_mode;

  std::array<std::array<std::uint8_t, 0x40>, 4> units{};
  std::array<const void*, 5> unit_pointers{};
  for (std::uint32_t index = 0; index < image_case.unit_count; ++index) {
    units[index].fill(0xa5U);
    units[index][0] = static_cast<std::uint8_t>(image_case.words[index]);
    units[index][1] = static_cast<std::uint8_t>(
        image_case.words[index] >> 8U);
    units[index][0x2bU] = image_case.types[index];
    unit_pointers[index] = units[index].data();
  }

  auto& dependencies =
      caocao::native::session_image_initialization_dependencies();
  dependencies.reset_resource = &image_reset_resource;
  dependencies.open_resource = &image_open_resource;
  dependencies.decode_resource = &image_decode_resource;
  dependencies.container = &image_container_extent;
  dependencies.copy_bytes = &image_copy_bytes;
  dependencies.pump_messages = &image_pump_messages;
  dependencies.close_resource = &image_close_resource;
  dependencies.clear_list = &image_clear_list;
  dependencies.order_units = &image_order_units;
  dependencies.refresh_order = &image_refresh_order;
  dependencies.unit_word = &image_unit_word;
  dependencies.unit_icon = &image_unit_icon;
  dependencies.fill_image = &image_fill;
  dependencies.movement_resource = "UNIT_MOV.E5";
  dependencies.resource_container = image_resource_buffer.data();
  dependencies.unit_words = image_unit_words.data();
  dependencies.build_order_mode = &image_build_order_mode;
  dependencies.active_order_mode = &image_active_order_mode;

  caocao::native::initialize_session_images_45c119(
      object.data(), nullptr, unit_pointers.data(),
      image_case.drawable_count, image_case.unit_limit);

  std::uint32_t stored_count = 0;
  std::uint32_t stored_limit = 0;
  std::uint32_t stored_drawable = 0;
  std::memcpy(&stored_count, object.data() + 0x04, sizeof(stored_count));
  std::memcpy(&stored_limit, object.data() + 0x10c, sizeof(stored_limit));
  std::memcpy(
      &stored_drawable, object.data() + 0x110, sizeof(stored_drawable));

  std::uint32_t words_hash = 2166136261U;
  const auto* const word_bytes = reinterpret_cast<const std::uint8_t*>(
      image_unit_words.data());
  for (std::size_t index = 0; index < image_unit_words.size() * 4U;
       ++index) {
    words_hash ^= word_bytes[index];
    words_hash *= 16777619U;
  }
  std::uint32_t object_hash = 2166136261U;
  for (std::size_t index = 4; index < object.size(); ++index) {
    object_hash ^= object[index];
    object_hash *= 16777619U;
  }
  std::ostringstream output;
  output << "name=" << image_case.name
         << " events=" << image_events
         << " object=" << caocao::test_support::dialog_constructor_hex8(
                                object_hash)
         << " images=" << caocao::test_support::dialog_constructor_hex8(
                                hash_block(image_session_buffer))
         << " words=" << caocao::test_support::dialog_constructor_hex8(
                                words_hash)
         << " count=" << stored_count
         << " limit=" << stored_limit
         << " drawable=" << stored_drawable;
  return output.str();
}

std::string handle_snapshot(
    const char* name,
    std::uint32_t (__fastcall* operation)(std::uint32_t*) noexcept,
    std::uint32_t handle, int close_result) {
  close_events.clear();
  close_handle_result = close_result;
  const auto result = operation(&handle);
  return std::string("name=") + name + " result=" +
      caocao::test_support::dialog_constructor_hex8(result) + " handle=" +
      caocao::test_support::dialog_constructor_hex8(handle) + " calls=" +
      close_events;
}

int __cdecl probe_compare(std::uint32_t left, std::uint32_t right,
                          std::uint32_t context) noexcept {
  ++sort_comparisons;
  sort_context = context;
  if (sort_comparisons <= 8U) {
    sort_events += std::to_string(left) + ':' + std::to_string(right) + ';';
  }
  return static_cast<int>(left) - static_cast<int>(right);
}

template <std::size_t Size>
std::uint32_t hash_block(const std::array<std::uint8_t, Size>& block) {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : block) {
    hash ^= byte;
    hash *= 16777619U;
  }
  return hash;
}

void prepare_comparator_records(
    std::array<std::uint8_t, 0x48>& left,
    std::array<std::uint8_t, 0x48>& right) {
  left.fill(0U);
  right.fill(0U);
  left[0x00] = 0x34;
  left[0x01] = 0x12;
  right[0x00] = 0x21;
  right[0x01] = 0x43;
  left[0x2b] = 0x2a;
  right[0x2b] = 0x0a;
  left[0x2c] = 0x20;
  right[0x2c] = 0x10;
  left[0x15] = 0x10;
  right[0x15] = 0x20;
  left[0x16] = 0x30;
  right[0x16] = 0x40;
  left[0x17] = 0x50;
  right[0x17] = 0x60;
}

std::string comparator_snapshot(
    std::uint32_t mode,
    int (__cdecl* compare)(std::uint32_t, std::uint32_t, std::uint32_t)) {
  std::array<std::uint8_t, 0x48> left{};
  std::array<std::uint8_t, 0x48> right{};
  prepare_comparator_records(left, right);
  std::array<const std::uint8_t*, 0x100> records{};
  records.fill(left.data());
  records[18] = right.data();
  const auto result = compare(
      0xaabbcc02U, 0x11223312U,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(records.data())));
  std::ostringstream output;
  output << "name=compare-mode-" << mode
         << " result="
         << caocao::test_support::dialog_constructor_hex8(
                static_cast<std::uint32_t>(result))
         << " hash="
         << caocao::test_support::dialog_constructor_hex8(hash_block(left))
         << ',' << caocao::test_support::dialog_constructor_hex8(
                          hash_block(right));
  return output.str();
}

void print_sort_snapshot(
    const char* name, std::array<std::uint8_t, 8> bytes,
    std::uint32_t direction, std::uint32_t context) {
  const std::string before = "7,2,9,1,5,3,8,4";
  sort_comparisons = 0;
  sort_context = 0;
  sort_events.clear();
  caocao::native::sort_session_bytes_45bdc3(
      bytes.data(), static_cast<std::uint32_t>(bytes.size()),
      &probe_compare, direction, context);
  std::cout << "name=" << name << " bytes=";
  for (std::size_t index = 0; index < bytes.size(); ++index) {
    if (index != 0U) std::cout << ',';
    std::cout << static_cast<std::uint32_t>(bytes[index]);
  }
  std::cout << " before=" << before
            << " calls=" << sort_comparisons
            << " context="
            << caocao::test_support::dialog_constructor_hex8(sort_context)
            << " events=" << sort_events
            << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::array<std::uint8_t, 0x40> block{};
  block.fill(0xa5U);
  void* const render_result =
      caocao::native::initialize_render_block_4613f3(
          block.data(), nullptr, 0x11223344U, 0x55667788U,
          0x99aabbccU, 0x26U);
  std::cout << "name=render-block result="
            << (render_result == block.data() ? '1' : '0')
            << " hash="
            << caocao::test_support::dialog_constructor_hex8(hash_block(block))
            << '\n';
  caocao::test_support::DialogSessionLifecycleHarness lifecycle;
  std::cout
      << caocao::test_support::format_dialog_session_lifecycle_result(
             "clear-images", lifecycle.run_clear())
      << '\n';
  std::cout
      << caocao::test_support::format_dialog_session_lifecycle_result(
             "destroy-keep", lifecycle.run_destroy(0U))
      << '\n';
  std::cout
      << caocao::test_support::format_dialog_session_lifecycle_result(
             "destroy-free", lifecycle.run_destroy(1U))
      << '\n';
  constexpr std::array<std::uint8_t, 8> sort_input = {
      7U, 2U, 9U, 1U, 5U, 3U, 8U, 4U};
  print_sort_snapshot("sort-ascending", sort_input, 0U, 0x12345678U);
  print_sort_snapshot("sort-descending", sort_input, 1U, 0x87654321U);
  constexpr std::array<
      int (__cdecl*)(std::uint32_t, std::uint32_t, std::uint32_t), 6>
      comparators = {
          &caocao::native::compare_session_mode0_45dcee,
          &caocao::native::compare_session_mode1_45dd32,
          &caocao::native::compare_session_mode2_45dd81,
          &caocao::native::compare_session_mode3_45ddd0,
          &caocao::native::compare_session_mode4_45de14,
          &caocao::native::compare_session_mode5_45de58,
      };
  auto& order_dependencies =
      caocao::native::dialog_session_order_dependencies();
  order_dependencies.action_stat_mode3 = &probe_session_action_stat;
  order_dependencies.action_stat_mode4 = &probe_session_action_stat;
  order_dependencies.action_stat_mode5 = &probe_session_action_stat;
  for (std::uint32_t mode = 0; mode < comparators.size(); ++mode) {
    std::cout << comparator_snapshot(mode, comparators[mode]) << std::endl;
  }
  caocao::native::reset_dialog_session_order_dependencies();
  caocao::test_support::DialogSessionOrderHarness order_harness;
  for (std::uint32_t mode = 0; mode < 6U; ++mode) {
    std::cout
        << caocao::test_support::format_dialog_session_order_result(
               "order-mode-" + std::to_string(mode), order_harness.run(mode))
        << '\n';
  }
  std::cout
      << caocao::test_support::format_dialog_session_order_result(
             "order-invalid", order_harness.run(6U))
      << '\n';
  for (std::uint32_t mode = 0; mode < 6U; ++mode) {
    std::cout
        << caocao::test_support::format_dialog_session_order_result(
               "refresh-mode-" + std::to_string(mode),
               order_harness.run_refresh(mode))
        << '\n';
  }
  std::cout
      << caocao::test_support::format_dialog_session_order_result(
             "refresh-invalid", order_harness.run_refresh(6U))
      << '\n';
  auto& initialization_dependencies =
      caocao::native::session_initialization_dependencies();
  initialization_dependencies.select_action_record =
      &select_action_icon_record;
  initialization_dependencies.close_handle = &probe_close_handle;
  prepare_color_tables();
  initialization_dependencies.color_palette = color_palette.data();
  initialization_dependencies.color_mapping = color_mapping.data();
  for (const auto& action_case : action_icon_cases) {
    std::cout << action_icon_snapshot(action_case) << '\n';
  }
  std::cout << handle_snapshot(
                   "destroy-zero",
                   &caocao::native::destroy_action_record_4032d0,
                   0U, 0)
            << '\n';
  std::cout << handle_snapshot(
                   "destroy-fail",
                   &caocao::native::destroy_action_record_4032d0,
                   0x12345678U, 0)
            << '\n';
  std::cout << handle_snapshot(
                   "destroy-success",
                   &caocao::native::destroy_action_record_4032d0,
                   0x12345678U, 1)
            << '\n';
  std::cout << handle_snapshot(
                   "release-success-high",
                   &caocao::native::release_owned_handle_418f49,
                   0xffffffffU, 1)
            << '\n';
  std::cout << handle_snapshot(
                   "close-success",
                   &caocao::native::close_owned_handle_4192c5,
                   0x01020304U, 1)
            << '\n';
  for (const auto& action_case : unit_action_cases) {
    std::cout << unit_action_snapshot(action_case) << '\n';
  }
  for (const auto& action_case : record_action_cases) {
    std::cout << record_action_snapshot(action_case) << '\n';
  }
  constexpr std::array<std::uint8_t, 18> tint_input = {
      0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U,
      9U, 10U, 11U, 12U, 13U, 14U, 15U, 16U, 255U};
  std::cout << tint_snapshot(
                   "tint-5x3-shade6", tint_input, 5, 3, 6U)
            << '\n';
  std::cout << tint_snapshot(
                   "tint-3x2-shade32", tint_input, 3, 2, 0x20U)
            << '\n';
  std::cout << tint_snapshot(
                   "tint-6x3-shadeff", tint_input, 6, 3, 0xffU)
            << '\n';
  auto empty_pixels = tint_input;
  empty_pixels.fill(0U);
  std::cout << tint_snapshot(
                   "tint-empty", empty_pixels, 17, 1, 7U)
            << '\n';
  std::cout << tint_snapshot(
                   "tint-zero-count", tint_input, 0, 17, 7U)
            << '\n';
  for (const auto& image_case : session_image_cases) {
    std::cout << image_snapshot(image_case) << '\n';
  }
  caocao::native::reset_session_initialization_dependencies();
  caocao::native::reset_session_image_initialization_dependencies();
  for (const auto& vector :
       caocao::test_support::load_dialog_session_constructor_vectors(
           argv[1])) {
    caocao::test_support::DialogSessionConstructorHarness harness(vector);
    const auto result = harness.run();
    std::cout
        << caocao::test_support::format_dialog_session_constructor_result(
               vector, result)
        << '\n';
  }
  return 0;
}
