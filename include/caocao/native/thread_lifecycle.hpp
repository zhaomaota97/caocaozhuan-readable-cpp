#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using ThreadStartRoutine = std::uint32_t(__stdcall*)(void*);
using MapResourceLookupEntry = std::uint32_t(__fastcall*)(void* object,
                                                           void* unused_edx);

// Native objects passed to these routines use dword fields at 0x00 (thread
// handle), 0x04 (thread id), 0x08 (running/suspend state), 0x0C (stop flag),
// 0x10 (wait value) and 0x14 (wait completed flag). The host boundary keeps the
// Win32 calls observable and testable without moving platform calls into the
// portable game core.
class ThreadLifecycleHost {
 public:
  virtual ~ThreadLifecycleHost() = default;

  virtual void* create_thread(ThreadStartRoutine start, std::uint32_t flags,
                              std::uint32_t* thread_id) = 0;
  virtual bool set_thread_priority(void* handle, std::int32_t priority) = 0;
  virtual bool get_exit_code_thread(void* handle,
                                    std::uint32_t* exit_code) = 0;
  virtual std::uint32_t suspend_thread(void* handle) = 0;
  virtual std::uint32_t resume_thread(void* handle) = 0;
  virtual bool terminate_thread(void* handle, std::uint32_t exit_code) = 0;
  virtual void exit_current_thread(std::uint32_t exit_code) = 0;
  virtual void pump_messages() = 0;
  virtual void append_thread_cleanup_task() = 0;
  [[noreturn]] virtual void fatal_shutdown(std::int32_t force) = 0;
};

class ThreadStartDataHost {
 public:
  virtual ~ThreadStartDataHost() = default;

  virtual bool open_thread_data(std::uint32_t source, void*& file) = 0;
  virtual std::uint32_t read_thread_data(void* file, void* destination,
                                         std::uint32_t bytes) = 0;
  virtual bool close_thread_data(void* file) = 0;
};

void create_thread_object(ThreadLifecycleHost& host, void* object,
                                 ThreadStartRoutine start,
                                 std::int32_t priority) noexcept;
void set_thread_priority_47c2ff(ThreadLifecycleHost& host, void* object,
                                std::int32_t priority) noexcept;
std::uint32_t thread_is_running(ThreadLifecycleHost& host,
                                       const void* object) noexcept;
void suspend_thread_object(ThreadLifecycleHost& host,
                                  void* object) noexcept;
void resume_thread_object(ThreadLifecycleHost& host,
                                 void* object) noexcept;
void finish_or_wait_thread(ThreadLifecycleHost& host,
                                  void* object) noexcept;
void terminate_thread_object(ThreadLifecycleHost& host,
                                    void* object) noexcept;
void wait_and_terminate_thread(ThreadLifecycleHost& host,
                                      void* object) noexcept;
void set_thread_wait_value(ThreadLifecycleHost& host, void* object,
                                  std::int32_t value) noexcept;
void* initialize_thread_vector(void* object) noexcept;
std::uint32_t thread_is_running_wrapper(ThreadLifecycleHost& host,
                                               const void* object) noexcept;
std::uint32_t start_thread_after_exit(ThreadLifecycleHost& host,
                                             void* object,
                                             std::uint32_t argument0,
                                             std::uint32_t argument1) noexcept;
std::array<char, 8>& map_resource_filename() noexcept;
void reset_map_resource_filename() noexcept;
void set_map_resource(ThreadLifecycleHost& host,
                             std::uint8_t* receiver, void* thread_object,
                             std::uint32_t value,
                             MapResourceLookupEntry lookup_resource) noexcept;
void wait_map_resource_thread(ThreadLifecycleHost& host,
                                     void* object) noexcept;
void initialize_thread_manager(ThreadLifecycleHost& host,
                                      void* global_object) noexcept;
void initialize_thread_global(void* global_object) noexcept;
void append_thread_cleanup(ThreadLifecycleHost& host) noexcept;
std::uint32_t thread_file_entry(ThreadStartDataHost& host,
                                       void* global_object) noexcept;
std::uint32_t load_thread_file(ThreadStartDataHost& host,
                                      void* global_object) noexcept;

}  // namespace caocao::native
