#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/sequence_command_dispatch.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

using Dependencies = caocao::native::SequenceRuntimeDependencies;

struct FakeRuntime {
  std::vector<std::uint32_t> freed;
  std::vector<std::string> dde_payloads;
  std::vector<std::uint32_t> virtual_8_results;
  std::size_t virtual_8_index = 0;
  std::uint32_t virtual_10_result = 0;
  std::uint32_t virtual_c_result = 0;
  std::uint32_t dde_present = 0;
  std::uint8_t area_count_result = 0;
  std::vector<std::array<std::uint32_t, 6>> area_calls;
  std::uint32_t selected_command_result = 0;
  std::uint32_t fallback_command_result = 0;
};

FakeRuntime fake;

void __cdecl free_block(std::uint32_t block) noexcept {
  fake.freed.push_back(block);
}

std::uint32_t __fastcall virtual_8(void*, void*) noexcept {
  if (fake.virtual_8_index >= fake.virtual_8_results.size()) {
    std::exit(100);
  }
  return fake.virtual_8_results[fake.virtual_8_index++];
}

std::uint32_t __fastcall virtual_c(void*, void*) noexcept {
  return fake.virtual_c_result;
}

std::uint32_t __fastcall virtual_10(void*, void*) noexcept {
  return fake.virtual_10_result;
}

std::uint32_t __cdecl dde_available() noexcept {
  return fake.dde_present;
}

std::uint8_t __cdecl count_area(
    std::uint32_t selector, std::uint32_t filter,
    std::uint32_t x_begin, std::uint32_t y_begin,
    std::uint32_t x_end, std::uint32_t y_end) noexcept {
  fake.area_calls.push_back(
      {selector & 0xffU, filter & 0xffU, x_begin & 0xffU, y_begin & 0xffU,
       x_end & 0xffU, y_end & 0xffU});
  return fake.area_count_result;
}

std::uint32_t __cdecl selected_command(void*) noexcept {
  return fake.selected_command_result;
}

std::uint32_t __cdecl fallback_command(void*) noexcept {
  return fake.fallback_command_result;
}

void __cdecl dde_send(const char* payload) noexcept {
  fake.dde_payloads.emplace_back(payload);
}

void reset_fake() {
  fake = FakeRuntime{};
  caocao::native::sequence_runtime_dependencies() = {
      &free_block, &virtual_8, &virtual_10, &virtual_c, &count_area,
      &dde_available, &dde_send};
}

void store_u16(void* object, std::size_t offset, std::uint16_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint16_t load_u16(const void* object, std::size_t offset) {
  std::uint16_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t address(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

void check(bool condition, int failure) {
  if (!condition) std::exit(failure);
}

void write_magic(std::array<std::uint8_t, 0x100>& record,
                 std::uint8_t version, std::uint8_t mode) {
  record[0] = 'E';
  record[1] = 'E';
  record[2] = 'X';
  record[3] = 0;
  record[4] = version;
  record[5] = mode;
}

void prepare_attribute_command(std::uint8_t* command, std::uint16_t index,
                               std::uint16_t attribute,
                               std::uint32_t right,
                               std::uint16_t comparison) {
  store_u16(command, 0x00, 2);
  store_u16(command, 0x02, index);
  store_u16(command, 0x04, 0x23);
  store_u16(command, 0x06, attribute);
  store_u16(command, 0x08, 4);
  store_u32(command, 0x0a, right);
  store_u16(command, 0x0e, 0x24);
  store_u16(command, 0x10, comparison);
}

void prepare_area_command(std::uint8_t* command, std::uint16_t selector,
                          std::uint32_t right, std::uint16_t comparison,
                          std::uint16_t filter, std::uint8_t x_begin,
                          std::uint8_t y_begin, std::uint8_t x_end,
                          std::uint8_t y_end) {
  store_u16(command, 0x00, 3);
  store_u16(command, 0x02, selector);
  store_u16(command, 0x04, 4);
  store_u32(command, 0x06, right);
  store_u16(command, 0x0a, 0x24);
  store_u16(command, 0x0c, comparison);
  store_u16(command, 0x0e, 0x3f);
  store_u16(command, 0x10, filter);
  store_u16(command, 0x12, 4);
  store_u32(command, 0x14, x_begin);
  store_u16(command, 0x18, 4);
  store_u32(command, 0x1a, y_begin);
  store_u16(command, 0x1e, 4);
  store_u32(command, 0x20, x_end);
  store_u16(command, 0x24, 4);
  store_u32(command, 0x26, y_end);
}

void clear_attribute_records() {
  for (std::uint32_t index = 0; index <= 0x202U; ++index) {
    auto* const action =
        caocao::native::differential_action_record(index);
    if (action != nullptr) std::memset(action, 0, 0x48);
  }
  caocao::native::seed_differential_unit_records(0);
  caocao::native::set_differential_global_value(0x004ac63cU, 3);
  std::size_t identity_size = 0;
  auto* const identity = caocao::native::differential_global_object_dispatch_action_command(
      identity_size);
  std::memset(identity, 0, identity_size);
}

void seed_select_units(std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records(0U);
  for (std::uint32_t index = 0; index < 0x73U; ++index) {
    auto* const unit =
        caocao::native::differential_unit_record(index);
    unit[6] = static_cast<std::uint8_t>(0x80U + index);
    unit[7] = static_cast<std::uint8_t>(index * 3U);
  }
  const auto set_class = [](std::uint32_t index,
                            std::uint8_t value) {
    caocao::native::differential_unit_record(index)[0x0c] = value;
  };
  switch (scenario) {
    case 0: break;
    case 1: set_class(0, 1); break;
    case 2: set_class(0, 2); break;
    case 3: set_class(14, 2); break;
    case 4: set_class(15, 2); break;
    case 5: set_class(34, 2); break;
    case 6: set_class(35, 2); break;
    case 7: set_class(114, 2); break;
    case 8: set_class(0, 2); set_class(15, 2); break;
    case 9: set_class(0, 2); set_class(114, 2); break;
    case 10:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(15, 2);
      set_class(35, 2);
      break;
    case 11:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(34, 2);
      set_class(114, 2);
      break;
    case 12:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(15, 2);
      break;
    case 13:
      for (std::uint32_t index = 0; index < 15; ++index) {
        set_class(index, 1);
      }
      set_class(34, 2);
      break;
    case 14: set_class(7, 2); break;
    case 15: break;
    default: std::exit(101);
  }
}

}  // namespace

int main() {
  {
    reset_fake();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> record{};
    store_u32(object.data(), 0x20, address(record.data()));
    store_u32(object.data(), 0x34, 7);
    check(caocao::native::load_sequence_record(
              object.data(), nullptr, record.data()) == 0U,
          1);
    check(fake.freed == std::vector<std::uint32_t>({address(record.data())}),
          2);
    check(load_u32(object.data(), 0x20) == address(record.data()), 3);
    check(load_u32(object.data(), 0x34) == 0U, 4);
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x100> record{};
    write_magic(record, 0, 0);
    store_u32(record.data(), 0x10, 17);
    store_u32(object.data(), 0x08, 3);
    check(caocao::native::load_sequence_record(
              object.data(), nullptr, record.data()) == 1U,
          5);
    check(load_u32(object.data(), 0x20) == address(record.data()), 6);
    check(load_u32(object.data(), 0x30) == 0x10U, 7);
    check(load_u32(object.data(), 0x28) == 1U, 8);
    check(load_u32(object.data(), 0x34) == 0U, 9);
    check(load_u32(object.data(), 0x0c) == address(record.data() + 0x14), 10);
  }
  {
    reset_fake();
    fake.dde_present = 1;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x100> record{};
    write_magic(record, 1, 1);
    store_u16(record.data(), 0x06, 1);
    store_u16(record.data(), 0x08, 4);
    std::memcpy(record.data() + 0x0a, "RUN", 4);
    store_u16(record.data(), 0x0e, 0);
    store_u16(record.data(), 0x10, 0);
    store_u32(record.data(), 0x12, 9);
    check(caocao::native::load_sequence_record(
              object.data(), nullptr, record.data()) == 1U,
          11);
    check(load_u32(object.data(), 0x30) == 0x12U, 12);
    check(load_u32(object.data(), 0x34) == 1U, 13);
    check(fake.dde_payloads == std::vector<std::string>({"RUN"}), 14);
    check(load_u32(object.data(), 0x0c) == address(record.data() + 9), 15);
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x100> record{};
    write_magic(record, 1, 1);
    store_u16(record.data(), 0x06, 1);
    store_u16(record.data(), 0x08, 2);
    std::memcpy(record.data() + 0x0a, "A", 2);
    store_u16(record.data(), 0x0c, 0);
    store_u16(record.data(), 0x0e, 0);
    check(caocao::native::load_sequence_record(
              object.data(), nullptr, record.data()) == 1U,
          16);
    check(load_u32(object.data(), 0x34) == 1U, 17);
    check(fake.dde_payloads.empty(), 18);
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x100> record{};
    store_u32(object.data(), 0x20, 0x11223344U);
    write_magic(record, 1, 3);
    check(caocao::native::load_sequence_record(
              object.data(), nullptr, record.data()) == 0U,
          19);
    check(fake.freed == std::vector<std::uint32_t>({0x11223344U}), 20);
  }
  {
    reset_fake();
    fake.virtual_c_result = 0;
    std::array<std::uint8_t, 0x80> object{};
    store_u32(object.data(), 0x10, 0x12345678U);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 1U,
          21);
    check(load_u16(object.data(), 0x10) == 0xffffU, 22);
  }
  {
    reset_fake();
    fake.virtual_c_result = 1;
    std::array<std::uint8_t, 0x80> object{};
    store_u32(object.data(), 0x10, 0x12345678U);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 0U,
          23);
    check(load_u32(object.data(), 0x10) == 0x12345678U, 24);
  }
  {
    reset_fake();
    std::array<std::uint8_t, 0x80> object{};
    store_u32(object.data(), 0x10, 0xffffU);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 0U,
          25);
    store_u32(object.data(), 0x28, 1);
    store_u32(object.data(), 0x2c, 1);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 0U,
          26);
  }
  {
    reset_fake();
    fake.virtual_8_results = {1, 3};
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x200> sequence{};
    store_u32(object.data(), 0x10, 0xffffU);
    store_u32(object.data(), 0x20, address(sequence.data()));
    store_u32(object.data(), 0x28, 1);
    store_u32(sequence.data(), 0x00, 0x20);
    store_u16(sequence.data(), 0x20, 1);
    store_u16(sequence.data(), 0x40, 0);
    store_u16(sequence.data(), 0x42, 7);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 1U,
          27);
    check(load_u32(object.data(), 0x24) == 1U, 28);
    check(load_u32(object.data(), 0x04) == 0U, 29);
    check(fake.virtual_8_index == 2U, 30);
  }
  {
    reset_fake();
    fake.virtual_8_results = {0, 3};
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x200> sequence{};
    store_u32(object.data(), 0x10, 0xffffU);
    store_u32(object.data(), 0x20, address(sequence.data()));
    store_u32(object.data(), 0x28, 1);
    store_u32(sequence.data(), 0x00, 0x20);
    store_u16(sequence.data(), 0x20, 1);
    store_u16(sequence.data(), 0x40, 0);
    store_u16(sequence.data(), 0x42, 7);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 0U,
          31);
  }
  {
    reset_fake();
    fake.virtual_8_results = {0, 3, 1, 3};
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x200> sequence{};
    store_u32(object.data(), 0x10, 0xffffU);
    store_u32(object.data(), 0x20, address(sequence.data()));
    store_u32(object.data(), 0x28, 1);
    store_u32(sequence.data(), 0x00, 0x20);
    store_u16(sequence.data(), 0x20, 2);
    store_u16(sequence.data(), 0x40, 0);
    store_u16(sequence.data(), 0x42, 7);
    check(caocao::native::reload_sequence_entries(
              object.data(), nullptr) == 0U,
          131);
    check(fake.virtual_8_index == 4U, 132);
  }
  {
    reset_fake();
    caocao::native::fixed_condition_state()[0x02] = 5U;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    store_u32(object.data(), 0x0c, address(command.data()));
    store_u16(command.data(), 0x00, 4);
    store_u32(command.data(), 0x02, 6);
    store_u16(command.data(), 0x06, 0x24);
    store_u16(command.data(), 0x08, 2);
    check(caocao::native::compare_sequence_dword(
              object.data()) == 1U,
          32);
    check(load_u32(object.data(), 0x0c) == address(command.data() + 0x0a), 33);
  }
  {
    reset_fake();
    caocao::native::fixed_condition_state()[0x02] = 5U;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    store_u32(object.data(), 0x0c, address(command.data()));
    store_u16(command.data(), 0x00, 4);
    store_u32(command.data(), 0x02, 7);
    store_u16(command.data(), 0x06, 0x24);
    store_u16(command.data(), 0x08, 1);
    check(caocao::native::compare_sequence_dword(
              object.data()) == 1U,
          34);
  }
  {
    reset_fake();
    caocao::native::fixed_condition_state()[0x02] = 0xffU;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    store_u32(object.data(), 0x0c, address(command.data()));
    store_u16(command.data(), 0x00, 4);
    store_u32(command.data(), 0x02, 0xffffffffU);
    store_u16(command.data(), 0x06, 0x24);
    store_u16(command.data(), 0x08, 1);
    check(caocao::native::compare_sequence_dword(
              object.data()) == 0U,
          35);
  }
  {
    reset_fake();
    caocao::native::fixed_condition_state()[0x02] = 6U;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    store_u32(object.data(), 0x0c, address(command.data()));
    store_u16(command.data(), 0x00, 5);
    check(caocao::native::compare_sequence_dword(
              object.data()) == 5U,
          36);
    check(load_u32(object.data(), 0x0c) == address(command.data() + 2), 37);
  }
  {
    reset_fake();
    clear_attribute_records();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    prepare_attribute_command(command.data(), 0, 5, 10, 0);
    store_u32(caocao::native::differential_action_record(0U), 0x1c,
              10);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 1U,
          38);
    check(load_u32(object.data(), 0x0c) == address(command.data() + 0x12), 39);
  }
  {
    reset_fake();
    clear_attribute_records();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    prepare_attribute_command(command.data(), 0, 5, 11, 0);
    store_u32(caocao::native::differential_action_record(0U), 0x1c,
              10);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 0U,
          40);
  }
  {
    reset_fake();
    clear_attribute_records();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    prepare_attribute_command(command.data(), 0, 6, 8, 1);
    caocao::native::differential_action_record(0U)[0x20] = 7;
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 1U,
          41);
  }
  {
    reset_fake();
    clear_attribute_records();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    prepare_attribute_command(command.data(), 4, 7, 20, 0);
    auto* const action = caocao::native::differential_action_record(4U);
    store_u32(action, 0x00, 0x735);
    auto* const unit = caocao::native::differential_unit_record(0U);
    unit[0x0c] = 2;
    store_u32(unit, 0x00, 0x735);
    store_u32(unit, 0x10, 20);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 1U,
          42);
  }
  {
    reset_fake();
    clear_attribute_records();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    prepare_attribute_command(command.data(), 4, 7, 20, 1);
    caocao::native::differential_action_record(4U)[0] = 0x35;
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 0U,
          43);
  }
  {
    reset_fake();
    clear_attribute_records();
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    prepare_attribute_command(command.data(), 0xffff, 0, 0, 0);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 0U,
          44);
    prepare_attribute_command(command.data(), 0, 5, 0, 0);
    command.at(0x00) = 3;
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_unit_attribute(
              object.data()) == 5U,
          45);
  }
  {
    reset_fake();
    fake.area_count_result = 10;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    prepare_area_command(command.data(), 2, 10, 2, 1, 1, 2, 3, 4);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_area_count(
              object.data()) == 1U,
          46);
    check(fake.area_calls.size() == 1U, 47);
    check(fake.area_calls[0] ==
              std::array<std::uint32_t, 6>{2, 1, 1, 2, 3, 4},
          48);
    check(load_u32(object.data(), 0x0c) == address(command.data() + 0x2a), 49);
  }
  {
    reset_fake();
    fake.area_count_result = 10;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    prepare_area_command(command.data(), 0xffff, 11, 1, 0xffff, 1, 2, 3, 4);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_area_count(
              object.data()) == 1U,
          50);
    check(fake.area_calls[0] ==
              std::array<std::uint32_t, 6>{6, 0, 1, 2, 3, 4},
          51);
  }
  {
    reset_fake();
    fake.area_count_result = 10;
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x40> command{};
    prepare_area_command(command.data(), 2, 9, 0, 1, 1, 2, 3, 4);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_area_count(
              object.data()) == 1U,
          52);
    prepare_area_command(command.data(), 2, 10, 1, 1, 1, 2, 3, 4);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_area_count(
              object.data()) == 0U,
          53);
    store_u16(command.data(), 0x00, 5);
    store_u32(object.data(), 0x0c, address(command.data()));
    check(caocao::native::compare_sequence_area_count(
              object.data()) == 5U,
          54);
  }
  {
    reset_fake();
    struct Case {
      std::uint32_t scenario;
      std::uint32_t fallback_order;
      std::uint16_t expected;
    };
    const std::array<Case, 16> cases{{
        {0, 0, 0x0000}, {1, 1, 0x0000}, {2, 0, 0x0080},
        {3, 1, 0x2a8e}, {4, 1, 0x2d8f}, {5, 1, 0x66a2},
        {6, 1, 0x69a3}, {7, 1, 0x56f2}, {8, 1, 0x0080},
        {9, 1, 0x0080}, {10, 0, 0x69a3}, {11, 0, 0x56f2},
        {12, 0, 0x2d8f}, {13, 0, 0x66a2}, {14, 1, 0x1587},
        {15, 0, 0x0000},
    }};
    for (const auto& item : cases) {
      std::array<std::uint8_t, 0x40> object{};
      store_u16(object.data(), 0x38, 0xa5a5);
      seed_select_units(item.scenario);
      auto* const result =
          caocao::native::select_configured_unit_name(
              nullptr, nullptr,
              reinterpret_cast<std::uint16_t*>(object.data() + 0x38),
              item.fallback_order);
      check(result == reinterpret_cast<std::uint16_t*>(object.data() + 0x38),
            60 + static_cast<int>(item.scenario));
      check(load_u16(object.data(), 0x38) == item.expected,
            80 + static_cast<int>(item.scenario));
    }
  }
  {
    fake.selected_command_result = 0x12345678U;
    fake.fallback_command_result = 0x11111111U;
    caocao::native::sequence_command_dispatch_dependencies().handlers.fill(
        &fallback_command);
    std::array<std::uint8_t, 0x80> object{};
    std::array<std::uint8_t, 0x20> command{};
    auto dispatch = [&object, &command](std::uint16_t value) {
      store_u16(command.data(), 0, value);
      store_u32(object.data(), 0x0c, address(command.data()));
      return caocao::native::dispatch_sequence_command(
          object.data());
    };
    check(dispatch(0) == 3U, 55);
    check(dispatch(1) == 4U, 56);
    check(dispatch(0x6c) == 5U, 57);
    for (std::uint16_t value = 2; value <= 0x6b; ++value) {
      caocao::native::sequence_command_dispatch_dependencies()
          .handlers[value - 2] = &selected_command;
      check(dispatch(value) == 0x12345678U, 58);
      caocao::native::sequence_command_dispatch_dependencies()
          .handlers[value - 2] = &fallback_command;
    }
  }
  {
    caocao::native::reset_sequence_runtime_dependencies();
    std::array<std::uint8_t, 0x10> object{};
    std::array<std::uint8_t, 4> packed{0x34U, 0x12U, 0x78U, 0x56U};
    store_u32(object.data(), 0x0c, address(packed.data()));
    check(caocao::native::sequence_runtime_dependencies()
              .invoke_virtual_10(object.data(), nullptr) == 0x1234U,
          59);
  }
  caocao::native::reset_sequence_command_dispatch_dependencies();
  caocao::native::reset_sequence_runtime_dependencies();
  return 0;
}
