#include <caocao/native/thread_lifecycle.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kStillActive = 0x103U;
constexpr std::uint32_t kCreateSuspended = 4U;
constexpr std::uint32_t kThreadFileBytes = 0x384000U;
constexpr std::uint32_t kThreadFileEntry = 0x47C647U;
constexpr std::uintptr_t kMapResourceObject = 0x004AE4A8U;
std::array<char, 8> map_filename_48e1f0{
    'H', 'M', '0', '0', '.', 'E', '5', '\0'};

template <typename T>
T load(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* load_handle(const void* object) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load<std::uint32_t>(object, 0x00)));
}

void store_handle(void* object, void* handle) noexcept {
  store<std::uint32_t>(
      object, 0x00,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(handle)));
}

bool close_thread_file(ThreadStartDataHost& host, void*& handle) noexcept {
  if (handle == nullptr) return true;
  if (!host.close_thread_data(handle)) return false;
  handle = nullptr;
  return true;
}

}  // namespace

void set_thread_priority_47c2ff(ThreadLifecycleHost& host, void* object,
                                std::int32_t priority) noexcept {
  if (!host.set_thread_priority(load_handle(object), priority)) {
    host.fatal_shutdown(1);
  }
}

void create_thread_object_47c2aa(ThreadLifecycleHost& host, void* object,
                                 ThreadStartRoutine start,
                                 std::int32_t priority) noexcept {
  void* const handle = host.create_thread(
      start, kCreateSuspended,
      reinterpret_cast<std::uint32_t*>(
          static_cast<std::uint8_t*>(object) + 0x04));
  store_handle(object, handle);
  if (handle == nullptr) {
    host.fatal_shutdown(1);
  }
  set_thread_priority_47c2ff(host, object, priority);
  store<std::uint32_t>(object, 0x08, 0);
}

std::uint32_t thread_is_running_47c32a(ThreadLifecycleHost& host,
                                       const void* object) noexcept {
  void* const handle = load_handle(object);
  if (handle == nullptr) return 1;
  std::uint32_t exit_code = 0;
  host.get_exit_code_thread(handle, &exit_code);
  return exit_code == kStillActive ? 0U : 1U;
}

void suspend_thread_object_47c368(ThreadLifecycleHost& host,
                                  void* object) noexcept {
  void* const handle = load_handle(object);
  if (handle != nullptr && load<std::uint32_t>(object, 0x08) != 0) {
    host.suspend_thread(handle);
    store<std::uint32_t>(object, 0x08, 0);
  }
}

void resume_thread_object_47c39a(ThreadLifecycleHost& host,
                                 void* object) noexcept {
  void* const handle = load_handle(object);
  if (handle != nullptr && load<std::uint32_t>(object, 0x08) == 0) {
    host.resume_thread(handle);
    store<std::uint32_t>(object, 0x08, 1);
  }
}

void finish_or_wait_thread_47c3cc(ThreadLifecycleHost& host,
                                  void* object) noexcept {
  if (load<std::uint32_t>(object, 0x0C) != 0) {
    store<std::uint32_t>(object, 0x08, 0);
    store<std::uint32_t>(object, 0x0C, 0);
    store_handle(object, nullptr);
    host.exit_current_thread(0);
    return;
  }
  if (load<std::uint32_t>(object, 0x10) != 0) {
    store<std::uint32_t>(object, 0x14, 1);
    while (load<std::uint32_t>(object, 0x10) != 0) {
      host.pump_messages();
    }
    store<std::uint32_t>(object, 0x14, 0);
  }
}

void terminate_thread_object_47c434(ThreadLifecycleHost& host,
                                    void* object) noexcept {
  void* const handle = load_handle(object);
  if (handle != nullptr) {
    host.terminate_thread(handle, 0);
    store_handle(object, nullptr);
    store<std::uint32_t>(object, 0x08, 0);
  }
}

void wait_and_terminate_thread_47c468(ThreadLifecycleHost& host,
                                      void* object) noexcept {
  if (load_handle(object) == nullptr) return;
  store<std::uint32_t>(object, 0x0C, 1);
  if (load<std::uint32_t>(object, 0x08) == 0) {
    terminate_thread_object_47c434(host, object);
  }
  while (load_handle(object) != nullptr) {
    host.pump_messages();
  }
}

void set_thread_wait_value_47c4a5(ThreadLifecycleHost& host, void* object,
                                  std::int32_t value) noexcept {
  store<std::int32_t>(object, 0x10, value);
  if (load<std::uint32_t>(object, 0x08) == 0 || value == 0) return;
  while (load<std::uint32_t>(object, 0x14) == 0) {
    host.pump_messages();
  }
}

void* initialize_thread_vector_47c4da(void* object) noexcept {
  clear_u32_5_47c260(object);
  store<std::uint32_t>(object, 0x18, 0);
  store<std::uint32_t>(object, 0x1C, 0);
  store<std::uint32_t>(object, 0x20, 0);
  return object;
}

std::uint32_t thread_is_running_wrapper_47c521(
    ThreadLifecycleHost& host, const void* object) noexcept {
  return thread_is_running_47c32a(host, object);
}

std::uint32_t start_thread_after_exit_47c5b4(ThreadLifecycleHost& host,
                                             void* object,
                                             std::uint32_t argument0,
                                             std::uint32_t argument1) noexcept {
  while (thread_is_running_47c32a(host, object) == 0) {
    host.pump_messages();
  }
  store_u32_47c567(object, argument0);
  store_u32_47c593(object, argument1);
  create_thread_object_47c2aa(
      host, object,
      reinterpret_cast<ThreadStartRoutine>(
          static_cast<std::uintptr_t>(kThreadFileEntry)),
      1);
  resume_thread_object_47c39a(host, object);
  return 1;
}

std::array<char, 8>& map_resource_filename_48e1f0() noexcept {
  return map_filename_48e1f0;
}

void reset_map_resource_filename_48e1f0() noexcept {
  map_filename_48e1f0 = {'H', 'M', '0', '0', '.', 'E', '5', '\0'};
}

void set_map_resource_44c2e3(ThreadLifecycleHost& host,
                             std::uint8_t* receiver, void* thread_object,
                             std::uint32_t value,
                             MapResourceLookupEntry lookup_resource) noexcept {
  const auto number = static_cast<std::uint8_t>(value);
  receiver[0] = number;
  auto& filename = map_resource_filename_48e1f0();
  filename[2] = static_cast<char>(number / 10U + '0');
  filename[3] = static_cast<char>(number % 10U + '0');
  const auto resource = lookup_resource(
      reinterpret_cast<void*>(kMapResourceObject), nullptr);
  (void)start_thread_after_exit_47c5b4(
      host, thread_object,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(filename.data())),
      resource);
  set_map_resource_selection_48baec(number);
}

void wait_map_resource_thread_44c36b(ThreadLifecycleHost& host,
                                     void* object) noexcept {
  while (thread_is_running_wrapper_47c521(host, object) == 0U) {
    host.pump_messages();
  }
}

void initialize_thread_manager_47c608(ThreadLifecycleHost& host,
                                      void* global_object) noexcept {
  initialize_thread_global_47c617(global_object);
  append_thread_cleanup_47c626(host);
}

void initialize_thread_global_47c617(void* global_object) noexcept {
  (void)initialize_thread_vector_47c4da(global_object);
}

void append_thread_cleanup_47c626(ThreadLifecycleHost& host) noexcept {
  host.append_thread_cleanup_task();
}

std::uint32_t thread_file_entry_47c647(ThreadStartDataHost& host,
                                       void* global_object) noexcept {
  return load_thread_file_47c66b(host, global_object) == 0 ? 0xFFFFFFFFU : 0U;
}

std::uint32_t load_thread_file_47c66b(ThreadStartDataHost& host,
                                      void* global_object) noexcept {
  void* file = nullptr;
  const auto source = load<std::uint32_t>(global_object, 0x18);
  auto* const destination = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load<std::uint32_t>(global_object, 0x20)));
  if (!host.open_thread_data(source, file)) {
    (void)close_thread_file(host, file);
    return 0;
  }
  if (host.read_thread_data(file, destination, kThreadFileBytes) == 0) {
    (void)close_thread_file(host, file);
    (void)close_thread_file(host, file);
    return 0;
  }
  (void)close_thread_file(host, file);
  empty_thiscall_47c5a9(global_object);
  (void)close_thread_file(host, file);
  return 1;
}

}  // namespace caocao::native
