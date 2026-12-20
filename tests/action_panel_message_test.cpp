#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_message.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

enum Event {
  Get,
  Child,
  Set40,
  Set0,
  Palette,
  Paint,
  Format40,
  Format,
  Activate,
  Refresh,
  Draw135,
  Draw136,
  Draw138,
  V28,
  V40,
  V44,
  V2c,
  V30,
  V3c,
  Send
};

struct Trace {
  std::vector<int> events;
  void* get_dialog_window = nullptr;
  std::int32_t get_dialog_id = 0;
  void* palette_device_context = nullptr;
  void* child = nullptr;
  void* object_pointer = nullptr;
  void* row_pointer = nullptr;
  std::uint32_t paint_result = 0;
  std::intptr_t send_result = 0;
  std::vector<std::array<std::uintptr_t, 5>> sends;
  std::array<std::uintptr_t, 3> virtual_30{};
  std::array<std::uintptr_t, 3> virtual_3c{};
  std::array<std::uintptr_t, 5> draw135{};
  std::array<std::uintptr_t, 4> draw136{};
  std::array<std::uintptr_t, 4> draw138{};
};

Trace trace;

void reset_trace() {
  trace = {};
}

void expect(bool condition) {
  if (!condition) std::exit(1);
}

// TEST_HELPERS
void* __stdcall get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  trace.get_dialog_window = dialog;
  trace.get_dialog_id = identifier;
  trace.events.push_back(Get);
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x5100U));
}

void* __cdecl find_child_at_origin(void* parent) noexcept {
  expect(parent == reinterpret_cast<void*>(0x5100U));
  trace.events.push_back(Child);
  return trace.child;
}

void __fastcall set_control_window(
    void* object, void*, void* window) noexcept {
  const auto selection =
      static_cast<std::uint8_t*>(trace.object_pointer) + 0x40U;
  trace.events.push_back(
      object == selection ? Set40 : Set0);
  (void)window;
}

void __cdecl install_palette(void* device_context) noexcept {
  trace.palette_device_context = device_context;
  trace.events.push_back(Palette);
}

std::uint32_t __cdecl paint_unmatched_row(
    void* rectangle, std::uint32_t mode, void* clip) noexcept {
  expect(rectangle == trace.row_pointer);
  expect(mode == 1U && clip == nullptr);
  trace.events.push_back(Paint);
  return trace.paint_result;
}

void __fastcall format_action_selection(void* object, void*) noexcept {
  const auto selection =
      static_cast<std::uint8_t*>(trace.object_pointer) + 0x40U;
  trace.events.push_back(
      object == selection ? Format40 : Format);
}

void __cdecl activate_window(void* window) noexcept {
  expect(window == reinterpret_cast<void*>(0x1000U));
  trace.events.push_back(Activate);
}

void __cdecl refresh_window(void* window) noexcept {
  expect(window == reinterpret_cast<void*>(0x1000U));
  trace.events.push_back(Refresh);
}

void __cdecl draw_control_135(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* parameters, void* clip) noexcept {
  trace.draw135 = {
      reinterpret_cast<std::uintptr_t>(device_context),
      reinterpret_cast<std::uintptr_t>(rectangle), mode,
      reinterpret_cast<std::uintptr_t>(parameters),
      reinterpret_cast<std::uintptr_t>(clip)};
  trace.events.push_back(Draw135);
}

void __cdecl draw_control_136(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept {
  trace.draw136 = {
      reinterpret_cast<std::uintptr_t>(device_context),
      reinterpret_cast<std::uintptr_t>(rectangle), mode,
      reinterpret_cast<std::uintptr_t>(clip)};
  trace.events.push_back(Draw136);
}

void __cdecl draw_control_138(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept {
  trace.draw138 = {
      reinterpret_cast<std::uintptr_t>(device_context),
      reinterpret_cast<std::uintptr_t>(rectangle), mode,
      reinterpret_cast<std::uintptr_t>(clip)};
  trace.events.push_back(Draw138);
}

void virtual_noargs(void* object, int event) noexcept {
  expect(object == trace.object_pointer);
  trace.events.push_back(event);
}

void virtual_28(void* object) noexcept { virtual_noargs(object, V28); }
void virtual_40(void* object) noexcept { virtual_noargs(object, V40); }
void virtual_44(void* object) noexcept { virtual_noargs(object, V44); }

void virtual_2c(void* object, void* argument) noexcept {
  expect(object == trace.object_pointer);
  expect(argument == trace.row_pointer);
  trace.events.push_back(V2c);
}

void virtual_30(void* object, std::uint32_t argument) noexcept {
  trace.virtual_30 = {
      reinterpret_cast<std::uintptr_t>(object), argument, 0};
  trace.events.push_back(V30);
}

void virtual_3c(void* object, std::uint32_t argument) noexcept {
  trace.virtual_3c = {
      reinterpret_cast<std::uintptr_t>(object), argument, 0};
  trace.events.push_back(V3c);
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  trace.sends.push_back({
      reinterpret_cast<std::uintptr_t>(window), message, wparam,
      static_cast<std::uintptr_t>(lparam), 0});
  trace.events.push_back(Send);
  return trace.send_result;
}

void install_hooks() {
  auto& hooks = caocao::native::action_panel_message_dependencies();
  hooks.get_dialog_item = &get_dialog_item;
  hooks.find_child_at_origin = &find_child_at_origin;
  hooks.set_control_window = &set_control_window;
  hooks.install_palette = &install_palette;
  hooks.paint_unmatched_row = &paint_unmatched_row;
  hooks.format_action_selection = &format_action_selection;
  hooks.activate_window = &activate_window;
  hooks.refresh_window = &refresh_window;
  hooks.draw_control_135 = &draw_control_135;
  hooks.draw_control_136 = &draw_control_136;
  hooks.draw_control_138 = &draw_control_138;
  hooks.virtual_28 = &virtual_28;
  hooks.virtual_2c = &virtual_2c;
  hooks.virtual_30 = &virtual_30;
  hooks.virtual_3c = &virtual_3c;
  hooks.virtual_40 = &virtual_40;
  hooks.virtual_44 = &virtual_44;
  hooks.send_message = &send_message;
}

std::uint32_t dispatch(
    void* object, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) {
  trace.object_pointer = object;
  return caocao::native::dispatch_action_panel_message_464a97(
      object, nullptr, reinterpret_cast<void*>(0x1000U), message, wparam,
      lparam);
}

void test_row_paint_branches() {
  std::array<std::uint8_t, 0x60> object{};
  std::array<std::uint8_t, 0x40> row{};
  const auto object_control = static_cast<std::uintptr_t>(0x2000U);
  const auto row_control = static_cast<std::uintptr_t>(0x2000U);
  const auto draw_dc = static_cast<std::uintptr_t>(0x6000U);
  std::memcpy(object.data() + 0x10U, &object_control,
              sizeof(object_control));
  std::memcpy(row.data() + 0x14U, &row_control, sizeof(row_control));
  std::memcpy(row.data() + 0x18U, &draw_dc, sizeof(draw_dc));

  reset_trace();
  trace.object_pointer = object.data();
  trace.row_pointer = row.data();
  expect(dispatch(object.data(), 0x2bU, 0x6004U,
                  reinterpret_cast<std::uintptr_t>(row.data())) == 1U);
  expect(trace.events == std::vector<int>{Palette, V2c});
  expect(trace.palette_device_context ==
         reinterpret_cast<void*>(0x6000U));

  reset_trace();
  trace.paint_result = 0xdeadbeefU;
  const auto other_control = static_cast<std::uintptr_t>(0x2004U);
  std::memcpy(row.data() + 0x14U, &other_control, sizeof(other_control));
  trace.row_pointer = row.data();
  expect(dispatch(object.data(), 0x2bU, 0x6000U,
                  reinterpret_cast<std::uintptr_t>(row.data())) ==
         0xdeadbeefU);
  expect(trace.events == std::vector<int>{Paint});
}

void test_destroy() {
  std::array<std::uint8_t, 0x80> object{};
  reset_trace();
  expect(dispatch(object.data(), 2U, 0, 0) == 0U);
  expect(trace.events == std::vector<int>{V44});
}

void test_initialize() {
  std::array<std::uint8_t, 0x80> object{};
  reset_trace();
  trace.child = reinterpret_cast<void*>(0x5200U);
  expect(dispatch(object.data(), 0x110U, 0x5100U, 0x402U) == 1U);
  expect(trace.events == std::vector<int>{
                            Get, Child, Set40, Send, Set0, V28, Format40});
  expect(trace.get_dialog_window == reinterpret_cast<void*>(0x1000U));
  expect(trace.get_dialog_id == 0x402);

  std::uintptr_t dialog = 0;
  std::uintptr_t control = 0;
  std::memcpy(&dialog, object.data() + 0x0cU, sizeof(dialog));
  std::memcpy(&control, object.data() + 0x10U, sizeof(control));
  expect(dialog == 0x1000U && control == 0x5100U);
  expect(trace.sends.size() == 1U);
  expect(trace.sends[0] == std::array<std::uintptr_t, 5>{
                             0x5100U, 0x1001U, 0U, 0x1000013U, 0U});

  reset_trace();
  expect(dispatch(object.data(), 0x110U, 0x5104U, 0x402U) == 0U);
}

void test_notifications() {
  std::array<std::uint8_t, 0x80> object{};
  std::array<std::uint8_t, 0x20> notification{};
  const auto control = static_cast<std::uintptr_t>(0x2000U);
  std::memcpy(object.data() + 0x10U, &control, sizeof(control));
  std::memcpy(notification.data(), &control, sizeof(control));

  const std::int32_t code = -0x6c;
  const std::uint32_t code_argument = 0xa1b2c3d4U;
  std::memcpy(notification.data() + 8U, &code, sizeof(code));
  std::memcpy(notification.data() + 0x10U, &code_argument,
              sizeof(code_argument));
  reset_trace();
  expect(dispatch(object.data(), 0x4eU, 0,
                 reinterpret_cast<std::uintptr_t>(notification.data())) ==
         1U);
  expect(trace.events == std::vector<int>{V3c});
  expect(trace.virtual_3c[1] == code_argument);

  const std::int32_t dropdown = -0x65;
  const std::uint32_t item = 7U;
  std::memcpy(notification.data() + 8U, &dropdown, sizeof(dropdown));
  std::memcpy(notification.data() + 0x0cU, &item, sizeof(item));
  reset_trace();
  trace.send_result = 1;
  expect(dispatch(object.data(), 0x4eU, 0,
                 reinterpret_cast<std::uintptr_t>(notification.data())) ==
         1U);
  expect(trace.events == std::vector<int>{Send, V30});
  expect(trace.virtual_30[1] == item);

  reset_trace();
  expect(dispatch(object.data(), 0x4eU, 0,
                 reinterpret_cast<std::uintptr_t>(notification.data())) ==
         1U);
  expect(trace.events == std::vector<int>{Send});

  const std::int32_t close = -8;
  std::memcpy(notification.data() + 8U, &close, sizeof(close));
  reset_trace();
  expect(dispatch(object.data(), 0x4eU, 0,
                 reinterpret_cast<std::uintptr_t>(notification.data())) ==
         1U);
  expect(trace.events == std::vector<int>{V40});

  const auto wrong = static_cast<std::uintptr_t>(0x2004U);
  std::memcpy(notification.data(), &wrong, sizeof(wrong));
  reset_trace();
  expect(dispatch(object.data(), 0x4eU, 0,
                 reinterpret_cast<std::uintptr_t>(notification.data())) ==
         0U);
  expect(trace.events.empty());
}

void test_window_and_draw_messages() {
  std::array<std::uint8_t, 0x20> object{};
  const auto dialog = static_cast<std::uintptr_t>(0x1000U);
  std::memcpy(object.data() + 0x0cU, &dialog, sizeof(dialog));

  reset_trace();
  expect(dispatch(object.data(), 0x30fU, 0, 0) == 0U);
  expect(trace.events == std::vector<int>{Activate});

  reset_trace();
  expect(dispatch(object.data(), 0x311U, 0, 0) == 0U);
  expect(trace.events == std::vector<int>{Refresh});

  reset_trace();
  expect(dispatch(object.data(), 0x135U, 0x6000U, 0x7000U) == 0U);
  expect(trace.draw135 == std::array<std::uintptr_t, 5>{
                             0x6000U, 0x7000U, 1U, 0U, 0U});

  reset_trace();
  expect(dispatch(object.data(), 0x136U, 0x6000U, 0x7000U) == 0U);
  expect(trace.draw136 == std::array<std::uintptr_t, 4>{
                             0x6000U, 0x7000U, 1U, 0U});

  reset_trace();
  expect(dispatch(object.data(), 0x138U, 0x6000U, 0x7000U) == 0U);
  expect(trace.draw138 == std::array<std::uintptr_t, 4>{
                             0x6000U, 0x7000U, 1U, 0U});

  reset_trace();
  expect(dispatch(object.data(), 0x10U, 0x6000U, 0x7000U) == 0U);
  expect(trace.events.empty());
}

void test_default_dialog_dispatch_uses_translation() {
  std::array<std::uint8_t, 0x40> object{};
  std::array<std::uint8_t, 0x20> row{};
  const auto object_control = static_cast<std::uintptr_t>(0x2000U);
  const auto row_control = static_cast<std::uintptr_t>(0x2004U);
  std::memcpy(object.data() + 0x10U, &object_control,
              sizeof(object_control));
  std::memcpy(row.data() + 0x14U, &row_control, sizeof(row_control));
  reset_trace();
  trace.object_pointer = object.data();
  trace.row_pointer = row.data();
  trace.paint_result = 9U;
  auto& dialog = caocao::native::action_list_dialog_dependencies();
  expect(dialog.dispatch_message(
             object.data(), nullptr, reinterpret_cast<void*>(0x1000U), 0x2bU,
             0x6000U,
             static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
                 row.data()))) == 9);
  expect(trace.events == std::vector<int>{Paint});
}

}  // namespace

int main() {
  install_hooks();
  test_row_paint_branches();
  test_destroy();
  test_initialize();
  test_notifications();
  test_window_and_draw_messages();
  test_default_dialog_dispatch_uses_translation();
  caocao::native::reset_action_panel_message_dependencies();
  caocao::native::reset_action_list_dialog_dependencies();
  return 0;
}
