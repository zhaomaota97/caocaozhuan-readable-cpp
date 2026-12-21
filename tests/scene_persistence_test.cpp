#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_persistence.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

struct Access {
  std::size_t offset = 0;
  std::uint32_t size = 0;
};

struct Fake {
  std::uint32_t open_result = 1;
  std::uint32_t write_result = 10;
  std::vector<Access> reads;
  std::vector<Access> writes;
  std::vector<int> trace;
  std::array<std::uint8_t, 0x4000> object{};
  std::uint16_t trailer_size = 10;
  std::uint32_t path_calls = 0;
  std::uint32_t create_calls = 0;
};

Fake fake;

void check(bool condition, int code) {
  if (!condition) std::exit(code);
}

std::size_t object_offset(const void* address) {
  const auto value = reinterpret_cast<std::uintptr_t>(address);
  const auto begin = reinterpret_cast<std::uintptr_t>(fake.object.data());
  const auto end = begin + fake.object.size();
  if (value < begin || value >= end) return fake.object.size();
  return static_cast<std::size_t>(value - begin);
}

std::uint32_t open_file(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  fake.trace.push_back(1);
  check(path != nullptr && std::strcmp(path, "SAVE.DAT") == 0, 10);
  check(mode == 2U || mode == 1U, 11);
  *static_cast<std::uint32_t*>(handle) =
      fake.open_result != 0U ? 0x1234U : 0U;
  return fake.open_result;
}

std::uint32_t create_file(void* handle, const char* path) noexcept {
  fake.trace.push_back(2);
  ++fake.create_calls;
  check(std::strcmp(path, "CUR/SAVE.DAT") == 0, 12);
  *static_cast<std::uint32_t*>(handle) = 0x5678U;
  return 1;
}

char* current_path(const char* path) noexcept {
  fake.trace.push_back(3);
  ++fake.path_calls;
  check(std::strcmp(path, "SAVE.DAT") == 0, 13);
  return const_cast<char*>("CUR/SAVE.DAT");
}

std::uint32_t read_file(
    void*, void* destination, std::uint32_t size) noexcept {
  const auto offset = object_offset(destination);
  fake.reads.push_back({offset, size});
  std::memset(destination, static_cast<int>(fake.reads.size() & 0xFFU), size);
  return size;
}

std::uint32_t write_file(
    void*, const void* source, std::uint32_t size) noexcept {
  fake.writes.push_back({object_offset(source), size});
  return fake.write_result;
}

std::uint32_t import_fields(
    void* object, const std::int16_t* fields) noexcept {
  fake.trace.push_back(4);
  return caocao::native::import_short_fields_410506(object, fields);
}

std::uint32_t export_fields(
    const void* object, std::uint16_t* fields) noexcept {
  fake.trace.push_back(5);
  return caocao::native::export_short_fields_410470(object, fields);
}

std::uint32_t close_handle(void*) noexcept {
  fake.trace.push_back(6);
  return 1;
}

std::uint32_t release_handle(void*) noexcept {
  fake.trace.push_back(7);
  return 1;
}

void install() {
  fake = {};
  std::fill(fake.object.begin(), fake.object.end(), std::uint8_t{0x5A});
  caocao::native::scene_persistence_dependencies() = {
      &open_file,
      &create_file,
      &current_path,
      &read_file,
      &write_file,
      &import_fields,
      &export_fields,
      &close_handle,
      &release_handle,
  };
}

void test_load() {
  install();
  const auto result = caocao::native::load_scene_persistence_417a54(
      fake.object.data(), nullptr, "SAVE.DAT");
  check(result == 10U, 20);
  check(fake.reads.size() == 2975U, 21);
  check(fake.reads.front().offset == 0x2044U &&
            fake.reads.front().size == 4U, 22);
  check(fake.reads[919].offset == 0x3CD5U &&
            fake.reads[919].size == 1U, 23);
  check(fake.reads[920].offset == 0x3D10U &&
            fake.reads[920].size == 0x181U, 24);
  check(fake.reads[924].offset == 0x38U &&
            fake.reads[925].offset == 0x3CU, 25);
  check(fake.reads[2971].offset == 0x2034U &&
            fake.reads[2972].offset == 0x2038U, 26);
  check(fake.reads[2972].offset == 0x2038U &&
            fake.reads[2973].offset == 0x203CU &&
            fake.reads[2974].offset == 0x4000U &&
            fake.reads[2974].size == 10U, 27);
  check(fake.trace == std::vector<int>({1, 4, 6, 7}), 28);
}

void test_save_existing() {
  install();
  const auto result = caocao::native::save_scene_persistence_417c84(
      fake.object.data(), nullptr, "SAVE.DAT");
  check(result == 10U, 30);
  check(fake.writes.size() == 2975U, 31);
  check(fake.writes.front().offset == 0x2044U &&
            fake.writes.front().size == 4U, 32);
  check(fake.writes[919].offset == 0x3CD5U &&
            fake.writes[919].size == 1U, 33);
  check(fake.writes[920].offset == 0x3D10U &&
            fake.writes[920].size == 0x181U, 34);
  check(fake.writes[2972].offset == 0x2038U &&
            fake.writes[2973].offset == 0x203CU &&
            fake.writes[2974].offset == 0x4000U &&
            fake.writes[2974].size == 10U, 35);
  check(fake.trace == std::vector<int>({1, 5, 6, 7}), 36);
  check(fake.path_calls == 0U && fake.create_calls == 0U, 37);
}

void test_save_fallback() {
  install();
  fake.open_result = 0U;
  const auto result = caocao::native::save_scene_persistence_417c84(
      fake.object.data(), nullptr, "SAVE.DAT");
  check(result == 10U, 40);
  check(fake.trace == std::vector<int>({1, 3, 2, 5, 6, 7}), 41);
  check(fake.path_calls == 1U && fake.create_calls == 1U, 42);
}

}  // namespace

int main() {
  test_load();
  test_save_existing();
  test_save_fallback();
  caocao::native::reset_scene_persistence_dependencies();
  return 0;
}
