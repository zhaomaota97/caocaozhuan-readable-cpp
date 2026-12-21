#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/thread_lifecycle.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>

namespace {

void check_impl(bool value, int line) {
  if (!value) std::exit(line);
}

#define check(value) check_impl((value), __LINE__)

template <typename T>
T load(const std::array<std::uint8_t, 0x40>& object, std::size_t offset) {
  T value{};
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

template <typename T>
void store(std::array<std::uint8_t, 0x40>& object, std::size_t offset,
           T value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

struct Event {
  std::uint32_t type{};
  std::uint32_t first{};
  std::uint32_t second{};

  friend bool operator==(const Event&, const Event&) = default;
};

class FakeHost final : public caocao::native::ThreadLifecycleHost {
 public:
  void* create_thread(caocao::native::ThreadStartRoutine start,
                      std::uint32_t flags,
                      std::uint32_t* thread_id) override {
    events.push_back({1, static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(start)),
                      flags});
    *thread_id = configured_thread_id;
    return configured_handle;
  }

  bool set_thread_priority(void* handle, std::int32_t priority) override {
    events.push_back({2, pointer_value(handle),
                      static_cast<std::uint32_t>(priority)});
    return priority_result;
  }

  bool get_exit_code_thread(void* handle,
                            std::uint32_t* exit_code) override {
    events.push_back({3, pointer_value(handle), 0});
    *exit_code = exit_code_sequence_index < exit_code_sequence.size()
                     ? exit_code_sequence[exit_code_sequence_index++]
                     : configured_exit_code;
    return true;
  }

  std::uint32_t suspend_thread(void* handle) override {
    events.push_back({4, pointer_value(handle), 0});
    return 0;
  }

  std::uint32_t resume_thread(void* handle) override {
    events.push_back({5, pointer_value(handle), 0});
    return 0;
  }

  bool terminate_thread(void* handle, std::uint32_t exit_code) override {
    events.push_back({6, pointer_value(handle), exit_code});
    return true;
  }

  [[noreturn]] void exit_current_thread(std::uint32_t) override {
    std::abort();
  }

  void pump_messages() override {
    events.push_back({8, 0, 0});
    ++pump_count;
    if (pump_object == nullptr) return;
    if (pump_field_offset == 0x10) {
      auto value = load<std::uint32_t>(*pump_object, 0x10);
      if (value != 0) store<std::uint32_t>(*pump_object, 0x10, value - 1);
    } else if (pump_field_offset == 0x14) {
      if (pump_count >= pump_limit) {
        store<std::uint32_t>(*pump_object, 0x14, 1);
      }
    } else if (pump_field_offset == 0x00) {
      store<std::uint32_t>(*pump_object, 0x00, 0);
    }
  }

  void append_thread_cleanup_task() override {
    events.push_back({9, 0x47C638U, 0});
  }

  [[noreturn]] void fatal_shutdown(std::int32_t) override {
    std::abort();
  }

  static std::uint32_t pointer_value(void* pointer) {
    return static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(pointer));
  }

  void* configured_handle{reinterpret_cast<void*>(0x12345678)};
  std::uint32_t configured_thread_id{0x55667788};
  std::uint32_t configured_exit_code{0x103};
  std::vector<std::uint32_t> exit_code_sequence;
  std::size_t exit_code_sequence_index{0};
  bool priority_result{true};
  std::array<std::uint8_t, 0x40>* pump_object{};
  std::size_t pump_field_offset{};
  std::uint32_t pump_limit{};
  std::uint32_t pump_count{};
  std::vector<Event> events;
};

class FakeFileHost final : public caocao::native::ThreadStartDataHost {
 public:
  bool open_thread_data(std::uint32_t source, void*& file) override {
    events.push_back({10, source, 0});
    file = open_result ? reinterpret_cast<void*>(
                             static_cast<std::uintptr_t>(configured_handle))
                       : nullptr;
    return open_result;
  }

  std::uint32_t read_thread_data(void* file, void* destination,
                                 std::uint32_t bytes) override {
    events.push_back({11, FakeHost::pointer_value(file),
                      static_cast<std::uint32_t>(
                          reinterpret_cast<std::uintptr_t>(destination))});
    return read_result;
  }

  bool close_thread_data(void* file) override {
    events.push_back({12, FakeHost::pointer_value(file), 0});
    return close_result;
  }

  std::uint32_t configured_handle{0x24681357U};
  bool open_result{true};
  std::uint32_t read_result{0x384000U};
  bool close_result{true};
  std::vector<Event> events;
};

std::uint32_t __fastcall test_map_resource_lookup(void*, void*) noexcept {
  return 0x60000000U;
}

}  // namespace

int main() {
  using namespace caocao::native;
  std::array<std::uint8_t, 0x40> object{};
  FakeHost host;

  object.fill(0xCC);
  create_thread_object_47c2aa(host, object.data(), nullptr, 7);
  check(load<std::uint32_t>(object, 0x00) == 0x12345678U);
  check(load<std::uint32_t>(object, 0x04) == host.configured_thread_id);
  check(load<std::uint32_t>(object, 0x08) == 0);
  check(host.events == std::vector<Event>({{1, 0, 4}, {2, 0x12345678, 7}}));

  host.events.clear();
  store<std::uint32_t>(object, 0x00, 0);
  check(thread_is_running_47c32a(host, object.data()) == 1);
  check(host.events.empty());
  store<std::uint32_t>(object, 0x00, 0x12345678U);
  check(thread_is_running_47c32a(host, object.data()) == 0);
  host.configured_exit_code = 7;
  check(thread_is_running_47c32a(host, object.data()) == 1);
  check(thread_is_running_wrapper_47c521(host, object.data()) == 1);

  host.events.clear();
  store<std::uint32_t>(object, 0x08, 1);
  suspend_thread_object_47c368(host, object.data());
  check(load<std::uint32_t>(object, 0x08) == 0);
  check(host.events == std::vector<Event>({{4, 0x12345678, 0}}));
  suspend_thread_object_47c368(host, object.data());
  check(host.events.size() == 1);
  host.events.clear();
  resume_thread_object_47c39a(host, object.data());
  check(load<std::uint32_t>(object, 0x08) == 1);
  check(host.events == std::vector<Event>({{5, 0x12345678, 0}}));
  resume_thread_object_47c39a(host, object.data());
  check(host.events.size() == 1);

  host.events.clear();
  store<std::uint32_t>(object, 0x00, 0);
  suspend_thread_object_47c368(host, object.data());
  resume_thread_object_47c39a(host, object.data());
  check(host.events.empty());

  host.events.clear();
  store<std::uint32_t>(object, 0x00, 0x12345678U);
  store<std::uint32_t>(object, 0x08, 1);
  store<std::uint32_t>(object, 0x0C, 0);
  store<std::uint32_t>(object, 0x10, 3);
  store<std::uint32_t>(object, 0x14, 0);
  host.pump_object = &object;
  host.pump_field_offset = 0x10;
  host.pump_count = 0;
  finish_or_wait_thread_47c3cc(host, object.data());
  check(host.pump_count == 3);
  check(load<std::uint32_t>(object, 0x10) == 0);
  check(load<std::uint32_t>(object, 0x14) == 0);

  host.events.clear();
  host.pump_object = nullptr;
  terminate_thread_object_47c434(host, object.data());
  check(load<std::uint32_t>(object, 0x00) == 0);
  check(load<std::uint32_t>(object, 0x08) == 0);
  check(host.events == std::vector<Event>({{6, 0x12345678, 0}}));
  host.events.clear();
  terminate_thread_object_47c434(host, object.data());
  check(host.events.empty());

  host.events.clear();
  store<std::uint32_t>(object, 0x00, 0x12345678U);
  store<std::uint32_t>(object, 0x08, 0);
  wait_and_terminate_thread_47c468(host, object.data());
  check(load<std::uint32_t>(object, 0x0C) == 1);
  check(load<std::uint32_t>(object, 0x00) == 0);
  check(host.events == std::vector<Event>({{6, 0x12345678, 0}}));

  host.events.clear();
  store<std::uint32_t>(object, 0x00, 0x12345678U);
  store<std::uint32_t>(object, 0x08, 1);
  host.pump_object = &object;
  host.pump_field_offset = 0x00;
  host.pump_count = 0;
  wait_and_terminate_thread_47c468(host, object.data());
  check(host.pump_count == 1);
  check(host.events.size() == 1);

  host.events.clear();
  host.pump_object = &object;
  host.pump_field_offset = 0x14;
  host.pump_limit = 2;
  host.pump_count = 0;
  store<std::uint32_t>(object, 0x00, 0x12345678U);
  store<std::uint32_t>(object, 0x08, 1);
  store<std::uint32_t>(object, 0x14, 0);
  set_thread_wait_value_47c4a5(host, object.data(), 9);
  check(load<std::int32_t>(object, 0x10) == 9);
  check(host.pump_count == 2);
  check(load<std::uint32_t>(object, 0x14) == 1);

  object.fill(0xCC);
  check(initialize_thread_vector_47c4da(object.data()) == object.data());
  for (const std::size_t offset : {0x00U, 0x08U, 0x0CU, 0x10U, 0x14U,
                                   0x18U, 0x1CU, 0x20U}) {
    check(load<std::uint32_t>(object, offset) == 0);
  }
  check(load<std::uint32_t>(object, 0x04) == 0xCCCCCCCCU);

  store<std::uint32_t>(object, 0x18, 0x11223344U);
  store<std::uint32_t>(object, 0x1C, 0x55667788U);
  store<std::uint32_t>(object, 0x20, 0x99AABBCCU);
  check(field_u32_47c534(object.data()) == 0x11223344U);
  check(field_u32_47c545(object.data()) == 0x55667788U);
  check(field_u32_47c556(object.data()) == 0x99AABBCCU);
  store_u32_47c567(object.data(), 0xDEADBEEFU);
  store_u32_47c57d(object.data(), 0xCAFEBABEU);
  store_u32_47c593(object.data(), 0x01234567U);
  check(load<std::uint32_t>(object, 0x18) == 0xDEADBEEFU);
  check(load<std::uint32_t>(object, 0x1C) == 0xCAFEBABEU);
  check(load<std::uint32_t>(object, 0x20) == 0x01234567U);

  host.events.clear();
  object.fill(0);
  check(start_thread_after_exit_47c5b4(
            host, object.data(), 0x11223344U, 0x55667788U) == 1);
  check(load<std::uint32_t>(object, 0x18) == 0x11223344U);
  check(load<std::uint32_t>(object, 0x20) == 0x55667788U);
  check(load<std::uint32_t>(object, 0x08) == 1);
  check(host.events == std::vector<Event>({
      {1, 0x47C647U, 4}, {2, 0x12345678U, 1}, {5, 0x12345678U, 0}}));

  object.fill(0xCC);
  host.events.clear();
  initialize_thread_manager_47c608(host, object.data());
  for (const std::size_t offset : {0x00U, 0x08U, 0x0CU, 0x10U, 0x14U,
                                   0x18U, 0x1CU, 0x20U}) {
    check(load<std::uint32_t>(object, offset) == 0);
  }
  check(load<std::uint32_t>(object, 0x04) == 0xCCCCCCCCU);
  check(host.events == std::vector<Event>({{9, 0x47C638U, 0}}));

  host.events.clear();
  host.exit_code_sequence = {0x103U, 0x103U, 0x103U, 0};
  host.exit_code_sequence_index = 0;
  host.pump_count = 0;
  object.fill(0);
  store<std::uint32_t>(object, 0x00, 0x12345678U);
  wait_map_resource_thread_44c36b(host, object.data());
  check(host.pump_count == 3);
  check(host.events == std::vector<Event>({
      {3, 0x12345678U, 0}, {8, 0, 0}, {3, 0x12345678U, 0},
      {8, 0, 0}, {3, 0x12345678U, 0}, {8, 0, 0},
      {3, 0x12345678U, 0}}));

  host.events.clear();
  host.exit_code_sequence.clear();
  reset_map_resource_filename_48e1f0();
  set_map_resource_selection_48baec(0xFFFFFFFFU);
  std::array<std::uint8_t, 0x40> receiver{};
  std::array<std::uint8_t, 0x40> thread_object{};
  set_map_resource_44c2e3(host, receiver.data(), thread_object.data(), 42,
                          &test_map_resource_lookup);
  check(receiver[0] == 42);
  check(std::string(map_resource_filename_48e1f0().data()) == "HM42.E5");
  check(map_resource_selection_48baec() == 42);
  check(load<std::uint32_t>(thread_object, 0x00) == 0x12345678U);
  check(load<std::uint32_t>(thread_object, 0x20) == 0x60000000U);
  check(load<std::uint32_t>(thread_object, 0x08) == 1);
  check(host.events == std::vector<Event>({
      {1, 0x47C647U, 4}, {2, 0x12345678U, 1}, {5, 0x12345678U, 0}}));

  FakeFileHost file_host;
  object.fill(0);
  store<std::uint32_t>(object, 0x18, 0xA1B2C3D4U);
  store<std::uint32_t>(object, 0x20, 0x10203040U);
  check(thread_file_entry_47c647(file_host, object.data()) == 0);
  check(file_host.events == std::vector<Event>({
      {10, 0xA1B2C3D4U, 0}, {11, 0x24681357U, 0x10203040U},
      {12, 0x24681357U, 0}}));

  file_host.events.clear();
  file_host.read_result = 0;
  check(thread_file_entry_47c647(file_host, object.data()) == 0xFFFFFFFFU);
  check(file_host.events == std::vector<Event>({
      {10, 0xA1B2C3D4U, 0}, {11, 0x24681357U, 0x10203040U},
      {12, 0x24681357U, 0}}));

  file_host.events.clear();
  file_host.open_result = false;
  check(load_thread_file_47c66b(file_host, object.data()) == 0);
  check(file_host.events == std::vector<Event>({{10, 0xA1B2C3D4U, 0}}));
  return 0;
}






