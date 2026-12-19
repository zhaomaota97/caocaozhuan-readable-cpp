#pragma once

#include <cstdint>

namespace caocao::native {

using ThreadStartRoutine = std::uint32_t(__stdcall*)(void*);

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
  [[noreturn]] virtual void fatal_shutdown(std::int32_t force) = 0;
};

void create_thread_object_47c2aa(ThreadLifecycleHost& host, void* object,
                                 ThreadStartRoutine start,
                                 std::int32_t priority) noexcept;
void set_thread_priority_47c2ff(ThreadLifecycleHost& host, void* object,
                                std::int32_t priority) noexcept;
std::uint32_t thread_is_running_47c32a(ThreadLifecycleHost& host,
                                       const void* object) noexcept;
void suspend_thread_object_47c368(ThreadLifecycleHost& host,
                                  void* object) noexcept;
void resume_thread_object_47c39a(ThreadLifecycleHost& host,
                                 void* object) noexcept;
void finish_or_wait_thread_47c3cc(ThreadLifecycleHost& host,
                                  void* object) noexcept;
void terminate_thread_object_47c434(ThreadLifecycleHost& host,
                                    void* object) noexcept;
void wait_and_terminate_thread_47c468(ThreadLifecycleHost& host,
                                      void* object) noexcept;
void set_thread_wait_value_47c4a5(ThreadLifecycleHost& host, void* object,
                                  std::int32_t value) noexcept;
void* initialize_thread_vector_47c4da(void* object) noexcept;
std::uint32_t thread_is_running_wrapper_47c521(ThreadLifecycleHost& host,
                                               const void* object) noexcept;

}  // namespace caocao::native
