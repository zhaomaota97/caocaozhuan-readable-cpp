#include <caocao/native/status_list_initialization.hpp>
#include <caocao/native/stage_resource_name.hpp>

#include <array>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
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
  std::int32_t left;
  std::int32_t right;
  std::int32_t number_width;
  std::int32_t level_width;
  std::array<std::uint8_t, 10> modes;
  std::array<std::uint8_t, 10> types;
  std::array<std::uint32_t, 10> indexes;
  std::array<std::uint8_t, 10> rounds;
};

struct Runtime {
  const Vector* vector = nullptr;
  std::size_t read_index = 0;
  std::size_t notify_index = 0;
  std::string trace;
};

Runtime runtime;
std::array<std::uint32_t, 3> layout_storage{};

constexpr char kUnusedSaveText[] =
    "\xce\xb4\xca\xb9\xd3\xc3\xb1\xa3\xb4\xe6\xbd\xf8\xb6\xc8";
constexpr char kRoundFormat[] =
    "%s - %s - (\xb5\xda%2d\xbb\xd8\xba\xcf)";
constexpr char kBattleFormat[] =
    "%s - %s - \xd5\xbd\xb6\xb7\xbd\xe1\xca\xf8";
constexpr char kGenericFormat[] = "%s  %s";

struct ListViewColumn {
  std::uint32_t mask;
  std::int32_t format;
  std::int32_t width;
  const char* text;
  std::int32_t text_capacity;
  std::int32_t subitem;
  std::int32_t image;
  std::int32_t order;
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("bad hex value");
  }
  return static_cast<std::uint32_t>(value);
}

std::int32_t parse_signed_hex(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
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

std::vector<std::string> split_list(const std::string& text) {
  std::vector<std::string> values;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(',', start);
    values.push_back(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return values;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("vector file missing");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto field = split_row(line);
    if (field.size() != 9 || field[5].size() != 10 ||
        field[6].size() != 10) {
      throw std::runtime_error("bad vector row");
    }
    const auto indexes = split_list(field[7]);
    const auto rounds = split_list(field[8]);
    if (indexes.size() != 10 || rounds.size() != 10) {
      throw std::runtime_error("bad row list");
    }
    Vector vector{};
    vector.name = field[0];
    vector.left = parse_signed_hex(field[1]);
    vector.right = parse_signed_hex(field[2]);
    vector.number_width = parse_signed_hex(field[3]);
    vector.level_width = parse_signed_hex(field[4]);
    for (std::size_t index = 0; index < 10; ++index) {
      vector.modes[index] = static_cast<std::uint8_t>(
          parse_hex(field[5].substr(index, 1)));
      vector.types[index] = static_cast<std::uint8_t>(
          parse_hex(field[6].substr(index, 1)));
      vector.indexes[index] = parse_hex(indexes[index]);
      vector.rounds[index] = static_cast<std::uint8_t>(
          parse_hex(rounds[index]));
    }
    vectors.push_back(vector);
  }
  return vectors;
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

std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void __fastcall assign_layout(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  event("layout:" + hex(count, 2));
  for (std::size_t index = 0; index < count && index < layout_storage.size();
       ++index) {
    layout_storage[index] = values[index];
    event((index == 0 ? "" : ",") + hex(values[index], 8));
  }
  static_cast<std::uint8_t*>(object)[0x14] = count;
  store_u32(object, 0x18, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(layout_storage.data())));
}

std::int32_t __stdcall get_client_rect(
    void*, caocao::native::StatusListRectangle* rectangle) noexcept {
  rectangle->left = runtime.vector->left;
  rectangle->top = 0x11;
  rectangle->right = runtime.vector->right;
  rectangle->bottom = 0x22;
  event("rect:" + hex(static_cast<std::uint32_t>(rectangle->left), 8) + ":" +
        hex(static_cast<std::uint32_t>(rectangle->right), 8));
  return 1;
}

std::intptr_t __stdcall send_message(
    void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (message == 0x1011U) {
    const auto* const text =
        reinterpret_cast<const char*>(lparam);
    if (std::strcmp(text, "No.99") == 0) {
      event("measure:number:" +
            hex(static_cast<std::uint32_t>(runtime.vector->number_width), 8));
      return runtime.vector->number_width;
    }
    event("measure:level:" +
          hex(static_cast<std::uint32_t>(runtime.vector->level_width), 8));
    return runtime.vector->level_width;
  }
  if (message == 0x101BU) {
    const auto* const column =
        reinterpret_cast<const ListViewColumn*>(lparam);
    event("column:" + hex(static_cast<std::uint32_t>(wparam), 8) + ":" +
          hex(static_cast<std::uint32_t>(column->format), 8) + ":" +
          hex(static_cast<std::uint32_t>(column->width), 8) + ":" +
          (column->text == nullptr ? std::string("null") :
                                   std::string(column->text)));
    return 1;
  }
  event("send-other:" + hex(message, 8));
  return 0;
}

std::uint32_t __fastcall open_file(
    void* file, void*, const char* path, std::uint16_t mode) noexcept {
  event(std::string("open:") + path + ":" + hex(mode, 4));
  store_u32(file, 0, 0x80000000U);
  return 1;
}

std::uint32_t __fastcall read_file(
    void* file, void*, void* output, std::uint32_t byte_count) noexcept {
  const auto row = runtime.read_index / 2U;
  const auto vector = *runtime.vector;
  auto* const bytes = static_cast<std::uint8_t*>(output);
  std::memset(bytes, 0, byte_count);
  if (byte_count == 0x31U) {
    std::array<char, 8> label{};
    std::snprintf(label.data(), label.size(), "A%02u", row);
    const auto mode = vector.modes[row];
    bytes[0] = mode;
    if (mode != 0) {
      bytes[1] = static_cast<std::uint8_t>(row + 1U);
      bytes[2] = vector.types[row];
      bytes[4] = static_cast<std::uint8_t>(vector.indexes[row]);
      std::memcpy(bytes + 5, label.data(), std::strlen(label.data()) + 1U);
      label[0] = 'B';
      std::memcpy(bytes + 0x1B, label.data(), std::strlen(label.data()) + 1U);
    }
    event("read:31:" + hex(mode, 2) + hex(vector.types[row], 2) +
          hex(vector.indexes[row], 2));
  } else if (byte_count == 0x32U) {
    for (std::size_t index = 0; index < byte_count; ++index) {
      bytes[index] = static_cast<std::uint8_t>(row + index);
    }
    bytes[2] = vector.rounds[row];
    event("read:32:" + hex(bytes[2], 2));
  } else {
    event("read-other:" + hex(byte_count, 8));
  }
  if (load_u32(file, 0) == 0U) store_u32(file, 0, 0x80000000U);
  ++runtime.read_index;
  return static_cast<std::uint32_t>(byte_count);
}

std::uint32_t __fastcall close_file(void* file, void*) noexcept {
  event("close:" + hex(load_u32(file, 0), 8));
  store_u32(file, 0, 0);
  return 1;
}

void __cdecl load_record(void* output, std::uint32_t record_index) noexcept {
  event("record:" + hex(record_index, 8));
  auto* const bytes = static_cast<std::uint8_t*>(output);
  for (std::size_t index = 0; index < 201; ++index) {
    bytes[index] = static_cast<std::uint8_t>(record_index + index);
  }
}

int __cdecl format_text(char* output, const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  if (std::strcmp(format, kUnusedSaveText) == 0) {
    event("format:unused");
    std::memcpy(output, "U", 2);
  } else if (std::strcmp(format, kRoundFormat) == 0) {
    const auto* const first = va_arg(arguments, const char*);
    const auto* const second = va_arg(arguments, const char*);
    const auto round = va_arg(arguments, std::uint32_t);
    event(std::string("format:round:") + first + ":" + second + ":" +
          hex(round, 8));
    std::memcpy(output, "R", 2);
  } else if (std::strcmp(format, kBattleFormat) == 0) {
    const auto* const first = va_arg(arguments, const char*);
    const auto* const second = va_arg(arguments, const char*);
    event(std::string("format:battle:") + first + ":" + second);
    std::memcpy(output, "B", 2);
  } else {
    const auto* const first = va_arg(arguments, const char*);
    const auto* const second = va_arg(arguments, const char*);
    event(std::string("format:generic:") + first + ":" + second);
    std::memcpy(output, "G", 2);
  }
  va_end(arguments);
  return 1;
}

void __fastcall initialize_image_list(void*, void*) noexcept {
  event("image-list");
}

std::intptr_t __fastcall notify_list_updated(void*, void*) noexcept {
  const auto value = std::uint32_t{0x100U + runtime.notify_index};
  event("notify:" + hex(value, 8));
  ++runtime.notify_index;
  return value;
}

bool __fastcall insert_item(
    void*, void*, std::uint32_t item, std::uintptr_t value) noexcept {
  event("insert:" + hex(item, 8) + ":" +
        hex(static_cast<std::uint32_t>(value), 8));
  return true;
}

std::uint32_t __fastcall close_scratch_file(void* file, void*) noexcept {
  event("cleanup:" + hex(load_u32(file, 0), 8));
  store_u32(file, 0, 0);
  return 1;
}

void run_case(const Vector& vector) {
  using namespace caocao::native;
  runtime = {};
  runtime.vector = &vector;
  reset_status_list_initialization_dependencies();
  auto& hooks = status_list_initialization_dependencies();
  hooks.assign_layout = &assign_layout;
  hooks.get_client_rect = &get_client_rect;
  hooks.send_message = &send_message;
  hooks.format_resource_name = &format_stage_resource_name_41a995;
  hooks.open_file = &open_file;
  hooks.read_file = &read_file;
  hooks.close_file = &close_file;
  hooks.load_record = &load_record;
  hooks.format = &format_text;
  hooks.initialize_image_list = &initialize_image_list;
  hooks.notify_list_updated = &notify_list_updated;
  hooks.insert_item = &insert_item;
  hooks.close_scratch_file = &close_scratch_file;

  std::array<std::uint8_t, 0x280> object{};
  object.fill(0xcc);
  store_u32(object.data(), 0x10, 0x1234U);

  initialize_status_list(object.data(), nullptr);

  std::cout << "case=" << vector.name << " object=";
  for (std::size_t index = 0x50; index < 0x26c; ++index) {
    std::cout << hex(object[index], 2);
  }
  std::cout << " trace=" << runtime.trace << " result=00000000\n";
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
