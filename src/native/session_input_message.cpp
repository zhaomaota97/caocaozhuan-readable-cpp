#include <caocao/native/session_input_message.hpp>

namespace caocao::native {
namespace {

std::uint32_t __stdcall unavailable_window_proc(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0U;
}

void* __stdcall unavailable_capture() noexcept { return nullptr; }
void __fastcall unavailable_point(
    void*, void*, const SessionInputPoint*) noexcept {}
std::uint8_t __fastcall unavailable_hit(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  return 0xFFU;
}
void __fastcall unavailable_selection(void*, void*, std::uint32_t) noexcept {}
void __fastcall unavailable_action(void*, void*) noexcept {}
std::uint8_t __fastcall unavailable_index(void*, void*) noexcept {
  return 0xFFU;
}

void* fixed_session = nullptr;

const SessionInputMessageDependencies kDefaultDependencies = {
    &fixed_session,
    &unavailable_window_proc,
    &unavailable_window_proc,
    &unavailable_capture,
    &unavailable_point,
    &unavailable_point,
    &unavailable_point,
    &unavailable_hit,
    &unavailable_selection,
    &unavailable_action,
    &unavailable_index,
    &unavailable_selection,
    &unavailable_action,
};

SessionInputMessageDependencies dependencies = kDefaultDependencies;

SessionInputPoint unpack_point(std::uint32_t lparam) noexcept {
  return {
      static_cast<std::int32_t>(lparam & 0xFFFFU),
      static_cast<std::int32_t>((lparam >> 16U) & 0xFFFFU),
  };
}

}  // namespace

SessionInputMessageDependencies&
session_input_message_dependencies() noexcept {
  return dependencies;
}

void reset_session_input_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  fixed_session = nullptr;
}

std::uint32_t __stdcall dispatch_session_input_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = session_input_message_dependencies();
  void* session = *hooks.session;

  if (message < 0x201U) {
    if (message == 0x200U) {
      if (session != nullptr) {
        const auto point = unpack_point(lparam);
        if (hooks.get_capture() == window) {
          hooks.track_hover(session, nullptr, &point);
        } else {
          const auto selection = hooks.hit_test(
              session, nullptr, static_cast<std::uint32_t>(point.x),
              static_cast<std::uint32_t>(point.y));
          hooks.apply_selection(session, nullptr, selection);
        }
      }
    } else if (message == 0x111U) {
      return hooks.call_def_window_proc(window, 0x111U, wparam, lparam);
    }
  } else {
    switch (message) {
      case 0x201U: {
        const auto point = unpack_point(lparam);
        hooks.enter_hover(session, nullptr, &point);
        break;
      }
      case 0x202U:
        if (session != nullptr) {
          const auto point = unpack_point(lparam);
          if (hooks.get_capture() == window) {
            hooks.release_hover(session, nullptr, &point);
          } else {
            hooks.prepare_selection(session, nullptr);
            const auto selected = hooks.read_selected_index(session, nullptr);
            if (selected != 0xFFU) {
              const auto selected_again =
                  hooks.read_selected_index(session, nullptr);
              hooks.toggle_selection(session, nullptr, selected_again);
            }
          }
        }
        break;
      case 0x205U:
        if (session != nullptr) {
          hooks.finalize_selection(session, nullptr);
        }
        break;
      case 0x215U: {
        const SessionInputPoint point{-1, -1};
        hooks.release_hover(session, nullptr, &point);
        break;
      }
      default:
        break;
    }
  }

  return hooks.call_default_window_proc(window, message, wparam, lparam);
}

}  // namespace caocao::native
