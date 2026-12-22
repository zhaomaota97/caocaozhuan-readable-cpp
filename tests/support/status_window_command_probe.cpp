#include <caocao/native/status_window_command.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::uint32_t slot;
  std::uint32_t bitmap;
  std::uint32_t command;
  std::uint32_t selected_active;
  std::uint32_t status_byte;
  std::uint32_t warehouse;
  std::uint32_t buy;
  std::uint32_t sell;
  std::uint32_t selector;
  std::uint32_t field_zero;
  std::uint32_t field_four;
  std::uint32_t candidate;
  std::uint32_t secondary;
  std::uint32_t dialog_word;
};

struct Runtime {
  const Vector* vector{};
  std::array<std::uint8_t, 0x30> receiver{};
  std::array<std::uint8_t, 0x28> action_record{};
  std::uint32_t main_state{};
  std::string trace;
};

Runtime runtime;
const std::array<char, 5> kIdentity{'I', 'T', 'E', 'M', 0};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("bad hex value");
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<std::string> split_row(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("vector file missing");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    const auto field = split_row(line);
    if (field.size() != 15U) throw std::runtime_error("bad vector row");
    result.push_back({
        field[0], parse_hex(field[1]), parse_hex(field[2]),
        parse_hex(field[3]), parse_hex(field[4]), parse_hex(field[5]),
        parse_hex(field[6]), parse_hex(field[7]), parse_hex(field[8]),
        parse_hex(field[9]), parse_hex(field[10]), parse_hex(field[11]),
        parse_hex(field[12]), parse_hex(field[13]), parse_hex(field[14])});
  }
  return result;
}

std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

void event(const std::string& text) {
  if (!runtime.trace.empty()) runtime.trace.push_back('/');
  runtime.trace += text;
}

void seed_state() {
  for (std::size_t index = 0; index < runtime.receiver.size(); ++index) {
    runtime.receiver[index] = static_cast<std::uint8_t>(index * 37U + 0x5aU);
  }
  runtime.receiver[0x10] = static_cast<std::uint8_t>(
      runtime.vector->status_byte);
  const auto store = [](std::size_t offset, std::uint32_t value) {
    std::memcpy(runtime.receiver.data() + offset, &value, sizeof(value));
  };
  store(0x14, runtime.vector->warehouse);
  store(0x18, runtime.vector->buy);
  store(0x1c, runtime.vector->sell);

  runtime.action_record.fill(0xcc);
  std::memcpy(runtime.action_record.data(), &runtime.vector->field_zero,
              sizeof(runtime.vector->field_zero));
  std::memcpy(runtime.action_record.data() + 4, &runtime.vector->field_four,
              sizeof(runtime.vector->field_four));
}

std::string text_bytes(const std::uint8_t* text) {
  std::string result;
  for (std::size_t index = 0; index < 96U && text[index] != 0; ++index) {
    result += hex(text[index], 2);
  }
  return result;
}

std::uint32_t __cdecl selected_active() noexcept {
  event("active:" + hex(runtime.vector->selected_active, 8));
  return runtime.vector->selected_active;
}

void* __cdecl receiver() noexcept {
  return runtime.receiver.data();
}

void __cdecl enable_menu(std::uint32_t value) noexcept {
  event("menu:" + hex(value, 8));
}

void __fastcall set_low_bits(void* object, void*) noexcept {
  auto* status = static_cast<std::uint8_t*>(object);
  event("setbits:" + hex(status[0x10], 2));
  status[0x10] = static_cast<std::uint8_t>(status[0x10] | 0x0fU);
}

void __cdecl release_frame() noexcept {
  event("release");
}

std::uint32_t __fastcall select_action(void*, void*) noexcept {
  event("selector:" + hex(runtime.vector->selector, 8));
  return runtime.vector->selector;
}

void* __cdecl action_table_entry(std::uint8_t) noexcept {
  return runtime.action_record.data();
}

std::uint32_t __cdecl action_field_zero(const void* record) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, record, sizeof(value));
  event("field-zero:" + hex(value, 8));
  return value;
}

std::uint32_t __cdecl action_field_four(const void* record) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(record) + 4,
              sizeof(value));
  event("field-four:" + hex(value, 8));
  return value;
}

std::uint8_t* __cdecl resolve_identity(std::uint32_t value) noexcept {
  event("identity:" + hex(value, 8));
  return reinterpret_cast<std::uint8_t*>(
      const_cast<char*>(kIdentity.data()));
}

std::uint32_t __cdecl display_dialog(
    const std::uint8_t* text, std::uint32_t action,
    std::uint32_t flags) noexcept {
  event("dialog:" + text_bytes(text) + ':' + hex(action, 8) + ':' +
        hex(flags, 8));
  return 0;
}

void __cdecl run_sell(std::uint32_t mode) noexcept {
  event("sell:" + hex(mode, 8));
}

void __cdecl run_buy(std::uint32_t mode) noexcept {
  event("sell:" + hex(mode, 8));
}

void __cdecl run_warehouse() noexcept {
  event("warehouse");
}

bool __fastcall collect_candidates(void*, void*) noexcept {
  event("candidates");
  return runtime.vector->candidate != 0U;
}

std::uintptr_t __cdecl secondary_window() noexcept {
  return runtime.vector->secondary;
}

std::int32_t __stdcall show_window(void*, std::int32_t command) noexcept {
  event("show:" + hex(runtime.vector->secondary, 8) + ':' +
        hex(static_cast<std::uint32_t>(command), 8));
  return 0;
}

std::uint32_t __cdecl set_dialog_word(std::uint16_t word) noexcept {
  event("word:" + hex(word, 8));
  return 0;
}

void __cdecl set_main_state(std::uint32_t value) noexcept {
  runtime.main_state = value;
}

std::uint16_t __cdecl discard_word() noexcept {
  event("discard:" + hex(runtime.vector->dialog_word, 8));
  return static_cast<std::uint16_t>(runtime.vector->dialog_word);
}

void run_case(const Vector& vector) {
  using namespace caocao::native;
  runtime = {};
  runtime.vector = &vector;
  runtime.main_state = 0xdeadbeefU;
  seed_state();
  reset_status_window_command_dependencies();
  auto& hooks = status_window_command_dependencies();
  hooks.selected_record_is_active = &selected_active;
  hooks.status_receiver = &receiver;
  hooks.enable_menu = &enable_menu;
  hooks.set_low_control_bits = &set_low_bits;
  hooks.release_frame = &release_frame;
  hooks.action_selector = &select_action;
  hooks.action_table_entry = &action_table_entry;
  hooks.action_field_zero = &action_field_zero;
  hooks.action_field_four = &action_field_four;
  hooks.resolve_action_identity = &resolve_identity;
  hooks.display_dialog = &display_dialog;
  hooks.run_sell_dialog = &run_sell;
  hooks.run_buy_dialog = &run_buy;
  hooks.run_warehouse_dialog = &run_warehouse;
  hooks.collect_candidates = &collect_candidates;
  hooks.secondary_window = &secondary_window;
  hooks.show_window = &show_window;
  hooks.set_dialog_word = &set_dialog_word;
  hooks.set_main_window_start_state = &set_main_state;
  hooks.discard_dialog_word = &discard_word;

  status_window_draw_content(
      vector.slot, reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(vector.bitmap)), vector.command);

  std::cout << "case=" << vector.name << " state=";
  for (const auto byte : runtime.receiver) std::cout << hex(byte, 2);
  std::cout << " trace=" << runtime.trace << " main="
            << hex(runtime.main_state, 8) << '\n';
  reset_status_window_command_dependencies();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector : load_vectors(argv[1])) run_case(vector);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
