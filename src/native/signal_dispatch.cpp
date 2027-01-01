#include <caocao/native/signal_dispatch.hpp>

#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kInvalidResult = 0xffffffffU;
constexpr std::uint32_t kIgnoredHandler = 1U;
constexpr std::uint32_t kSignalContext = 0x8cU;

constexpr SignalDispatchDependencies kDefaultDependencies = {
    &exit_dispatch_run_slot_2,
};

SignalDispatchState dispatch_state;
SignalDispatchDependencies dependencies = kDefaultDependencies;

constexpr std::uintptr_t kNativeActiveSignal = 0x004BCCD4U;
constexpr std::uintptr_t kNativeSignalContext = 0x0048F3CCU;
constexpr std::uintptr_t kNativeRecordFirst = 0x0048F3C0U;
constexpr std::uintptr_t kNativeRecordCount = 0x0048F3C4U;
constexpr std::uintptr_t kNativeFixedHandlers = 0x004BD030U;

std::uint32_t& signal_word(
    std::uintptr_t address, std::uint32_t& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(address);
  }
  return fallback;
}

std::uintptr_t* fixed_handler_slot(std::uint32_t signal) noexcept {
  auto& slots = signal_dispatch_fixed_handlers();
  switch (signal) {
    case 2: return &slots[0];
    case 21: return &slots[1];
    case 22: return &slots[2];
    case 15: return &slots[3];
    default: return nullptr;
  }
}

std::uintptr_t* registered_handler_slot(
    std::uint32_t signal) noexcept {
  auto* const record = find_registered_secondary(signal);
  if (record == nullptr) return nullptr;
  return reinterpret_cast<std::uintptr_t*>(&record->payload);
}

void clear_signal_records() noexcept {
  const auto first = signal_dispatch_record_first();
  const auto end = first + signal_dispatch_record_count();
  if (static_cast<std::int32_t>(first) >=
      static_cast<std::int32_t>(end)) {
    return;
  }
  for (std::uint32_t index = first; index != end; ++index) {
    auto* const record = registered_lookup_record(index);
    if (record != nullptr) record->payload = 0U;
  }
}

}  // namespace

SignalDispatchState& signal_dispatch_state() noexcept {
  return dispatch_state;
}

void reset_signal_dispatch_state() noexcept {
  if (!native_image_is_mapped()) dispatch_state = {};
}

std::uint32_t& signal_dispatch_active_signal() noexcept {
  return signal_word(kNativeActiveSignal, dispatch_state.active_signal);
}

std::uint32_t& signal_dispatch_signal_context() noexcept {
  return signal_word(kNativeSignalContext, dispatch_state.signal_context);
}

std::uint32_t& signal_dispatch_record_first() noexcept {
  return signal_word(kNativeRecordFirst, dispatch_state.handler_record_first);
}

std::uint32_t& signal_dispatch_record_count() noexcept {
  return signal_word(kNativeRecordCount, dispatch_state.handler_record_count);
}

std::array<std::uintptr_t, 4>& signal_dispatch_fixed_handlers() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uintptr_t, 4>*>(
        kNativeFixedHandlers);
  }
  return dispatch_state.fixed_handlers;
}

SignalDispatchDependencies& signal_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_signal_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_signal_handler(
    std::uint32_t signal) noexcept {
  auto* handler_slot = fixed_handler_slot(signal);
  if (signal == 4U || signal == 8U || signal == 11U) {
    handler_slot = registered_handler_slot(signal);
  }
  if (handler_slot == nullptr) {
    return kInvalidResult;
  }

  const auto handler = *handler_slot;
  if (handler == kIgnoredHandler) return 0U;
  if (handler == 0U) {
    (void)signal_dispatch_dependencies().exit_process(3U);
  }

  const bool restores_active_signal =
      signal == 4U || signal == 8U || signal == 11U;
  const auto saved_signal = signal_dispatch_active_signal();
  std::uint32_t saved_context = 0U;
  if (restores_active_signal) {
    signal_dispatch_active_signal() = 0U;
    if (signal == 8U) {
      saved_context = signal_dispatch_signal_context();
      signal_dispatch_signal_context() = kSignalContext;
    }
  }

  if (signal == 8U) {
    clear_signal_records();
  } else {
    *handler_slot = 0U;
  }

  if (signal == 8U) {
    using ContextHandler = std::uint32_t(__cdecl*)(
        std::uint32_t, std::uint32_t);
    const auto callback = reinterpret_cast<ContextHandler>(handler);
    (void)callback(signal, signal_dispatch_signal_context());
  } else {
    using Handler = std::uint32_t(__cdecl*)(std::uint32_t);
    const auto callback = reinterpret_cast<Handler>(handler);
    (void)callback(signal);
  }

  if (restores_active_signal) {
    signal_dispatch_active_signal() = saved_signal;
    if (signal == 8U) signal_dispatch_signal_context() = saved_context;
  }
  return 0U;
}

}  // namespace caocao::native
