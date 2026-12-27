#include <caocao/native/unit_class_attack_editor.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitClassTableAddress = 0x004ABFA0U;
constexpr int kEditorListControl = 0xC201;
constexpr int kEditorRangeControl = 0xC202;
constexpr int kEditorClassLabelControl = 0xC203;
constexpr int kEditorHelpControl = 0xC204;
constexpr char kApplicationWindowClass[] = "CaocaoUnitClassEditor";
constexpr char kEditorTitle[] = {
    '\xB1', '\xE0', '\xBC', '\xAD', '\xC6', '\xF7', 0};
constexpr char kClassLabel[] = {
    '\xB1', '\xF8', '\xD6', '\xD6', 0};
constexpr char kRangeLabel[] = {
    '\xB9', '\xA5', '\xBB', '\xF7', '\xB7', '\xB6', '\xCE', '\xA7',
    '\xCD', '\xBC', '\xD1', '\xF9', '\xA3', '\xA8', '0', '-', '1', '5',
    '\xA3', '\xA9', 0};
constexpr char kHelpText[] = {
    '\xD1', '\xA1', '\xD4', '\xF1', '\xB1', '\xF8', '\xD6', '\xD6',
    '\xBA', '\xF3', '\xC9', '\xE8', '\xD6', '\xC3', '\xB9', '\xA5',
    '\xBB', '\xF7', '\xB7', '\xB6', '\xCE', '\xA7', '\xCD', '\xBC',
    '\xD1', '\xF9', '\xA3', '\xBB', '\xC8', '\xB7', '\xB6', '\xA8',
    '\xBA', '\xF3', '\xC1', '\xA2', '\xBC', '\xB4', '\xC9', '\xFA',
    '\xD0', '\xA7', '\xA1', '\xA3', 0};
constexpr char kOkText[] = {
    '\xC8', '\xB7', '\xB6', '\xA8', 0};
constexpr char kCancelText[] = {
    '\xC8', '\xA1', '\xCF', '\xFB', 0};

constexpr const char* kClassNames[kUnitClassCount] = {
    "\xC8\xBA\xD0\xDB",             "\xD3\xA2\xD0\xDB",
    "\xB0\xD4\xCD\xF5",             "\xC7\xE1\xB2\xBD\xB1\xF8",
    "\xD6\xD8\xB2\xBD\xB1\xF8",     "\xBD\xF8\xCE\xC0\xB1\xF8",
    "\xB9\xAD\xB1\xF8",             "\xE5\xF3\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xB1\xF8",     "\xC7\xE1\xC6\xEF\xB1\xF8",
    "\xD6\xD8\xC6\xEF\xB1\xF8",     "\xC7\xD7\xCE\xC0\xB6\xD3",
    "\xB9\xAD\xC6\xEF\xB1\xF8",     "\xE5\xF3\xC6\xEF\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xC6\xEF\xB1\xF8", "\xC7\xE1\xC5\xDA\xB3\xB5",
    "\xD6\xD8\xC5\xDA\xB3\xB5",     "\xC5\xF9\xF6\xA8\xB3\xB5",
    "\xCE\xE4\xCA\xF5\xBC\xD2",     "\xC8\xAD\xCA\xBF",
    "\xC8\xAD\xCA\xA5",             "\xD4\xF2\xB1\xF8",
    "\xD2\xE5\xD4\xF2",             "\xBA\xC0\xBD\xDC",
    "\xB2\xDF\xCA\xBF",             "\xB2\xCE\xCE\xC4\xB1",
    "\xBE\xFC\xCA\xA6",             "\xB7\xE7\xCB\xAE\xCA\xBF",
    "\xB7\xBD\xCA\xF5\xCA\xBF",     "\xCF\xC9\xCA\xF5\xCA\xBF",
    "\xB5\xC0\xCA\xBF",             "\xBB\xC3\xCA\xF5\xCA\xBF",
    "\xD1\xFD\xCA\xF5\xCA\xBF",     "\xC6\xEF\xC2\xED\xB2\xDF\xCA\xBF",
    "\xC6\xEF\xC2\xED\xB2\xCE\xCE\xC4\xB1", "\xC6\xEF\xC2\xED\xBE\xFC\xCA\xA6",
    "\xCE\xE8\xC4\xEF",             "\xCE\xE8\xBC\xA7",
    "\xCE\xD7\xC5\xAE",             "\xCE\xF7\xC1\xB9\xC6\xEF\xB1\xF8",
    "\xBB\xC6\xBD\xED\xBE\xFC",     "\xBA\xA3\xB5\xC1",
    "\xD1\xB1\xD0\xDC\xCA\xA6",     "\xD1\xB1\xBB\xA2\xCA\xA6",
    "\xB6\xBC\xB6\xBD",             "\xD6\xE3\xCA\xF5\xCA\xBF",
    "\xCF\xC9\xC8\xCB",             "\xEA\xA2\xD6\xD8\xB6\xD3",
    "\xC1\xB8\xB2\xDD\xB6\xD3",     "\xC4\xBE\xC8\xCB",
    "\xCD\xC1\xC5\xBC",             "\xBB\xCA\xB5\xDB",
    "\xB0\xD9\xD0\xD3",
};

constexpr char kEditorOpenTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'e', 'd', 'i', 't', 'o', 'r', ':', 'o',
    'p', 'e', 'n', 0};
constexpr char kEditorApplyTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'e', 'd', 'i', 't', 'o', 'r', ':', 'a',
    'p', 'p', 'l', 'y', ':', '5', '3', 0};
constexpr char kEditorReadbackTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'e', 'd', 'i', 't', 'o', 'r', ':', 'c',
    'l', 'a', 's', 's', '=', 0};
constexpr char kEditorCloseTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'e', 'd', 'i', 't', 'o', 'r', ':', 'c',
    'l', 'o', 's', 'e', 0};

std::array<std::uint8_t, kUnitClassCount * kUnitClassRecordStride>
    fallback_class_table{};

void trace_line(const char* text) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  (void)std::fputs(text, stderr);
  (void)std::fputc('\n', stderr);
  (void)std::fflush(stderr);
}

std::uint8_t* class_record(std::uint8_t class_index) noexcept {
  auto* const table = native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(kUnitClassTableAddress)
      : fallback_class_table.data();
  return table + static_cast<std::size_t>(class_index) *
                     kUnitClassRecordStride;
}

struct EditorState {
  HWND owner = nullptr;
  HWND window = nullptr;
  HWND blocked_window = nullptr;
  HWND class_list = nullptr;
  HWND range_choice = nullptr;
  std::array<std::uint8_t, kUnitClassCount> ranges{};
  int selected_class = 0;
  bool applied = false;
};

void set_editor_font(HWND window) noexcept {
  (void)::SendMessageA(
      window, WM_SETFONT,
      reinterpret_cast<WPARAM>(::GetStockObject(DEFAULT_GUI_FONT)),
      TRUE);
}

HWND create_child(
    HWND parent, const char* class_name, const char* text,
    DWORD style, DWORD extended_style, int identifier) noexcept {
  auto* const child = ::CreateWindowExA(
      extended_style, class_name, text, style, 0, 0, 0, 0, parent,
      reinterpret_cast<HMENU>(static_cast<INT_PTR>(identifier)),
      ::GetModuleHandleA(nullptr), nullptr);
  if (child != nullptr) set_editor_font(child);
  return child;
}

void load_selected_class(EditorState& state, int class_index) noexcept {
  if (class_index < 0 ||
      static_cast<std::size_t>(class_index) >= kUnitClassCount) {
    return;
  }
  state.selected_class = class_index;
  (void)::SendMessageA(
      state.class_list, LB_SETCURSEL,
      static_cast<WPARAM>(class_index), 0);
  (void)::SendMessageA(
      state.range_choice, CB_SETCURSEL,
      static_cast<WPARAM>(state.ranges[static_cast<std::size_t>(class_index)]),
      0);
}

void keep_current_range(EditorState& state) noexcept {
  if (state.selected_class < 0 ||
      static_cast<std::size_t>(state.selected_class) >= kUnitClassCount) {
    return;
  }
  const auto selected = static_cast<int>(::SendMessageA(
      state.range_choice, CB_GETCURSEL, 0, 0));
  if (selected >= 0 &&
      selected <= static_cast<int>(kUnitClassMaximumAttackRange)) {
    state.ranges[static_cast<std::size_t>(state.selected_class)] =
        static_cast<std::uint8_t>(selected);
  }
}

void apply_editor(EditorState& state) noexcept {
  keep_current_range(state);
  for (std::size_t index = 0; index < kUnitClassCount; ++index) {
    const auto class_index = static_cast<std::uint8_t>(index);
    if (!set_unit_class_attack_range(class_index, state.ranges[index]) ||
        unit_class_attack_range(class_index) != state.ranges[index]) {
      return;
    }
  }
  state.applied = true;
  trace_line(kEditorApplyTrace);
  if (readable_runtime_trace_enabled()) {
    (void)std::fputs(kEditorReadbackTrace, stderr);
    (void)std::fprintf(
        stderr, "%d:range=%u\n", state.selected_class,
        static_cast<unsigned int>(
            unit_class_attack_range(
                static_cast<std::uint8_t>(state.selected_class))));
    (void)std::fflush(stderr);
  }
}

void initialize_editor_controls(EditorState& state, HWND window) noexcept {
  RECT client{};
  (void)::GetClientRect(window, &client);
  const int width = client.right - client.left;
  const int height = client.bottom - client.top;

  auto* const class_label = create_child(
      window, "STATIC", kClassLabel, WS_CHILD | WS_VISIBLE | SS_LEFT,
      0, kEditorClassLabelControl);
  (void)::MoveWindow(class_label, 12, 12, 250, 20, TRUE);

  state.class_list = create_child(
      window, "LISTBOX", nullptr,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | WS_VSCROLL |
          LBS_NOINTEGRALHEIGHT | LBS_NOTIFY,
      WS_EX_CLIENTEDGE, kEditorListControl);
  (void)::MoveWindow(state.class_list, 12, 35, 280, height - 88, TRUE);
  for (std::size_t index = 0; index < kUnitClassCount; ++index) {
    (void)::SendMessageA(
        state.class_list, LB_ADDSTRING, 0,
        reinterpret_cast<LPARAM>(kClassNames[index]));
  }

  auto* const range_label = create_child(
      window, "STATIC", kRangeLabel, WS_CHILD | WS_VISIBLE | SS_LEFT,
      0, kEditorRangeControl + 3);
  (void)::MoveWindow(range_label, 310, 35, width - 322, 20, TRUE);

  state.range_choice = create_child(
      window, "COMBOBOX", nullptr,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL |
          CBS_DROPDOWNLIST,
      WS_EX_CLIENTEDGE, kEditorRangeControl);
  (void)::MoveWindow(state.range_choice, 310, 58, 180, 220, TRUE);
  for (std::uint8_t range = 0;
       range <= kUnitClassMaximumAttackRange; ++range) {
    char label[4] = {
        static_cast<char>('0' + range / 10U),
        static_cast<char>('0' + range % 10U), 0, 0};
    const char* displayed = range < 10U ? label + 1 : label;
    (void)::SendMessageA(
        state.range_choice, CB_ADDSTRING, 0,
        reinterpret_cast<LPARAM>(displayed));
  }

  auto* const help = create_child(
      window, "STATIC", kHelpText, WS_CHILD | WS_VISIBLE | SS_LEFT,
      0, kEditorHelpControl);
  (void)::MoveWindow(help, 310, 95, width - 322, 80, TRUE);

  auto* const ok = create_child(
      window, "BUTTON", kOkText,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
      0, IDOK);
  (void)::MoveWindow(ok, width - 190, height - 40, 80, 26, TRUE);
  auto* const cancel = create_child(
      window, "BUTTON", kCancelText,
      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
      0, IDCANCEL);
  (void)::MoveWindow(cancel, width - 100, height - 40, 80, 26, TRUE);

  load_selected_class(state, 0);
}

LRESULT CALLBACK editor_window_procedure(
    HWND window, UINT message, WPARAM wparam, LPARAM lparam) noexcept {
  auto* const state = reinterpret_cast<EditorState*>(
      ::GetWindowLongPtrA(window, GWLP_USERDATA));
  if (message == WM_NCCREATE) {
    const auto* const create = reinterpret_cast<const CREATESTRUCTA*>(lparam);
    ::SetWindowLongPtrA(
        window, GWLP_USERDATA,
        reinterpret_cast<LONG_PTR>(create->lpCreateParams));
  }
  if (state == nullptr) return ::DefWindowProcA(window, message, wparam, lparam);

  switch (message) {
    case WM_CREATE:
      state->window = window;
      initialize_editor_controls(*state, window);
      return 0;
    case WM_COMMAND: {
      const auto identifier = LOWORD(wparam);
      const auto notification = HIWORD(wparam);
      if (identifier == kEditorListControl && notification == LBN_SELCHANGE) {
        keep_current_range(*state);
        const auto selected = static_cast<int>(::SendMessageA(
            state->class_list, LB_GETCURSEL, 0, 0));
        load_selected_class(*state, selected);
        return 0;
      }
      if (identifier == kEditorRangeControl && notification == CBN_SELCHANGE) {
        keep_current_range(*state);
        return 0;
      }
      if (identifier == IDOK) {
        apply_editor(*state);
        (void)::DestroyWindow(window);
        return 0;
      }
      if (identifier == IDCANCEL) {
        (void)::DestroyWindow(window);
        return 0;
      }
      break;
    }
    case WM_KEYDOWN:
      if (wparam == VK_ESCAPE) {
        (void)::DestroyWindow(window);
        return 0;
      }
      break;
    case WM_CLOSE:
      (void)::DestroyWindow(window);
      return 0;
    case WM_DESTROY:
      state->window = nullptr;
      if (state->blocked_window != nullptr &&
          ::IsWindow(state->blocked_window)) {
        (void)::EnableWindow(state->blocked_window, TRUE);
        (void)::SetActiveWindow(state->blocked_window);
      }
      trace_line(kEditorCloseTrace);
      return 0;
    default:
      break;
  }
  return ::DefWindowProcA(window, message, wparam, lparam);
}

bool register_editor_window_class() noexcept {
  const auto instance = ::GetModuleHandleA(nullptr);
  WNDCLASSEXA existing{};
  existing.cbSize = sizeof(existing);
  if (::GetClassInfoExA(instance, kApplicationWindowClass, &existing) != FALSE) {
    return true;
  }
  WNDCLASSEXA window_class{};
  window_class.cbSize = sizeof(window_class);
  window_class.lpfnWndProc = &editor_window_procedure;
  window_class.hInstance = instance;
  window_class.hCursor = ::LoadCursorA(nullptr, IDC_ARROW);
  window_class.hbrBackground =
      reinterpret_cast<HBRUSH>(static_cast<INT_PTR>(COLOR_WINDOW + 1));
  window_class.lpszClassName = kApplicationWindowClass;
  return ::RegisterClassExA(&window_class) != 0 ||
      ::GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

RECT centered_window_rectangle(HWND owner) noexcept {
  constexpr int width = 560;
  constexpr int height = 440;
  RECT owner_rectangle{};
  if (owner == nullptr || ::GetWindowRect(owner, &owner_rectangle) == FALSE) {
    (void)::SystemParametersInfoA(SPI_GETWORKAREA, 0, &owner_rectangle, 0);
  }
  const int owner_width = owner_rectangle.right - owner_rectangle.left;
  const int owner_height = owner_rectangle.bottom - owner_rectangle.top;
  const int x = owner_rectangle.left + (owner_width - width) / 2;
  const int y = owner_rectangle.top + (owner_height - height) / 2;
  return RECT{x, y, x + width, y + height};
}

}  // namespace

const char* unit_class_attack_editor_name(std::uint8_t class_index) noexcept {
  return class_index < kUnitClassCount
      ? kClassNames[class_index] : "";
}

std::uint8_t unit_class_attack_range(std::uint8_t class_index) noexcept {
  if (class_index >= kUnitClassCount) return 0xFFU;
  return class_record(class_index)[kUnitClassAttackRangeOffset];
}

bool set_unit_class_attack_range(
    std::uint8_t class_index, std::uint8_t attack_range) noexcept {
  if (class_index >= kUnitClassCount ||
      attack_range > kUnitClassMaximumAttackRange) {
    return false;
  }
  class_record(class_index)[kUnitClassAttackRangeOffset] = attack_range;
  return true;
}

void reset_unit_class_attack_editor_fallback() noexcept {
  fallback_class_table.fill(0U);
}

void show_unit_class_attack_editor(void* owner_window) noexcept {
  trace_line(kEditorOpenTrace);
  if (!register_editor_window_class()) return;

  static EditorState state;
  if (state.window != nullptr && ::IsWindow(state.window)) {
    (void)::SetForegroundWindow(state.window);
    (void)::SetFocus(state.class_list);
    return;
  }

  state = EditorState{};
  state.owner = static_cast<HWND>(owner_window);
  for (std::size_t index = 0; index < kUnitClassCount; ++index) {
    state.ranges[index] = unit_class_attack_range(
        static_cast<std::uint8_t>(index));
  }

  const auto rectangle = centered_window_rectangle(state.owner);
  state.window = ::CreateWindowExA(
      WS_EX_DLGMODALFRAME, kApplicationWindowClass, kEditorTitle,
      WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN,
      rectangle.left, rectangle.top,
      rectangle.right - rectangle.left, rectangle.bottom - rectangle.top,
      state.owner, nullptr, ::GetModuleHandleA(nullptr), &state);
  if (state.window == nullptr) return;

  state.blocked_window = ::GetActiveWindow();
  if (state.blocked_window == nullptr) state.blocked_window = state.owner;
  if (state.blocked_window != nullptr &&
      ::IsWindow(state.blocked_window) &&
      ::IsWindowEnabled(state.blocked_window) != FALSE) {
    (void)::EnableWindow(state.blocked_window, FALSE);
  } else {
    state.blocked_window = nullptr;
  }
  (void)::ShowWindow(state.window, SW_SHOWNORMAL);
  (void)::UpdateWindow(state.window);
  (void)::SetForegroundWindow(state.window);
  (void)::SetFocus(state.class_list);
}

}  // namespace caocao::native
