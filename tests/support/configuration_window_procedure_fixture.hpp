#pragma once

#include <caocao/native/configuration_window_procedure.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace configuration_window_procedure_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam{0};
  std::uint8_t mode_requested{0};
  std::uint8_t mode_previous{0};
  std::uint8_t choice{0};
  std::uint8_t type{0};
  std::uint32_t mask_bits{0};
  std::uint8_t current_mode{0};
};

struct Context {
  const Vector* vector{nullptr};
  const caocao::native::ConfigurationWindowDependencies* hooks{nullptr};
  std::string events;
  std::uint32_t selection{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(
          start, separator == std::string::npos ? std::string::npos
                                                : separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() != 11U) return {};
    result.push_back({fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
                      parse_hex(fields[3]), parse_hex(fields[4]),
                      static_cast<std::uint8_t>(parse_hex(fields[5])),
                      static_cast<std::uint8_t>(parse_hex(fields[6])),
                      static_cast<std::uint8_t>(parse_hex(fields[7])),
                      static_cast<std::uint8_t>(parse_hex(fields[8])),
                      parse_hex(fields[9]),
                      static_cast<std::uint8_t>(parse_hex(fields[10]))});
  }
  return result;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* item_pointer(std::uint32_t identifier) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x1000U + identifier));
}

inline std::uint32_t item_identifier(const void* item) {
  return pointer_value(item) & 0xffffU;
}

inline void* __stdcall get_item(
    void*, std::int32_t identifier) noexcept {
  event("get-item:id=" + fixed(static_cast<std::uint32_t>(identifier)));
  return item_pointer(static_cast<std::uint32_t>(identifier));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  std::string lparam_text = fixed(static_cast<std::uint32_t>(lparam));
  if (message == 0x0143U && lparam != 0) {
    lparam_text = reinterpret_cast<const char*>(lparam);
  }
  event("send:item=" + fixed(item_identifier(window)) +
        ":message=" + fixed(message) +
        ":wparam=" + fixed(static_cast<std::uint32_t>(wparam)) +
        ":lparam=" + lparam_text);
  if (message == 0x0147U) return context().vector->mode_requested;
  return 0;
}

inline std::uint32_t __cdecl query_state_mask(
    const void*, std::uint32_t mask) noexcept {
  event("query-mask:mask=" + fixed(mask));
  return (context().vector->mask_bits & mask) != 0U ? 1U : 0U;
}

inline std::uint8_t __fastcall read_choice(
    const void*, void*) noexcept {
  event("read-choice");
  return context().vector->choice;
}

inline std::uint8_t __fastcall read_type(
    const void*, void*) noexcept {
  event("read-type");
  return context().vector->type;
}

inline std::uint8_t __fastcall read_resource_mode(
    const void*, void*) noexcept {
  event("read-resource-mode");
  return context().vector->current_mode;
}

inline void __cdecl set_session_end(
    void* item, std::int32_t ending) noexcept {
  event("session:item=" + fixed(item_identifier(item)) +
        ":state=" + fixed(static_cast<std::uint32_t>(ending != 0)));
}

inline void __cdecl store_selection(std::uint32_t selection) noexcept {
  context().selection = selection;
}

inline void __cdecl apply_selection(void* parent) noexcept {
  event("apply-selection:parent=" + fixed(pointer_value(parent)));
}

inline void __cdecl run_initialize(
    void* parent,
    const caocao::native::ConfigurationWindowDependencies& hooks);

inline void __cdecl initialize_controls(void* parent) noexcept {
  run_initialize(parent, *context().hooks);
}

inline std::intptr_t __stdcall end_dialog(
    void*, std::intptr_t result) noexcept {
  event("end-dialog:result=" + fixed(static_cast<std::uint32_t>(result)));
  return result;
}

inline std::int32_t __stdcall invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  event("invalidate:window=" + fixed(pointer_value(window)) +
        ":rectangle=" + fixed(pointer_value(rectangle)) +
        ":erase=" + fixed(static_cast<std::uint32_t>(erase)));
  return 1;
}

inline std::int32_t __stdcall update_window(void* window) noexcept {
  event("update:window=" + fixed(pointer_value(window)));
  return 1;
}

inline void __cdecl reparent(void* parent) noexcept {
  event("reparent:parent=" + fixed(pointer_value(parent)));
}

inline void __cdecl repaint(
    void* window, std::uintptr_t ignored) noexcept {
  event("repaint:window=" + fixed(pointer_value(window)) +
        ":ignored=" + fixed(static_cast<std::uint32_t>(ignored)));
}

inline std::uint8_t __fastcall apply_mode(
    void*, void*, std::uint8_t value, std::uint32_t mode) noexcept {
  event("apply-mode:value=" + fixed(value) +
        ":mode=" + fixed(mode));
  return context().vector->mode_previous;
}

inline void __cdecl draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  event("draw-border:dc=" + fixed(pointer_value(device_context)) +
        ":window=" + fixed(pointer_value(window)) +
        ":mode=" + fixed(static_cast<std::uint32_t>(mode)) +
        ":rectangle=" + fixed(pointer_value(rectangle)));
}

inline void __cdecl draw_styled(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  event("draw-styled:dc=" + fixed(pointer_value(device_context)) +
        ":window=" + fixed(pointer_value(window)) +
        ":mode=" + fixed(static_cast<std::uint32_t>(mode)) +
        ":rectangle=" + fixed(pointer_value(rectangle)));
}

inline void __cdecl draw_owner(
    void* device_context, void* window, std::int32_t mode,
    void* parameters, std::int32_t* rectangle) noexcept {
  event("draw-owner:dc=" + fixed(pointer_value(device_context)) +
        ":window=" + fixed(pointer_value(window)) +
        ":mode=" + fixed(static_cast<std::uint32_t>(mode)) +
        ":parameters=" + fixed(pointer_value(parameters)) +
        ":rectangle=" + fixed(pointer_value(rectangle)));
}

inline void __cdecl draw_list(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  event("draw-list:item=" + fixed(pointer_value(item)) +
        ":mode=" + fixed(static_cast<std::uint32_t>(mode)) +
        ":point=" + fixed(pointer_value(point)));
}

inline std::uint8_t __cdecl item_count() noexcept {
  event("item-count");
  return 5U;
}

inline std::intptr_t __cdecl item_descriptor(
    std::uint32_t selector) noexcept {
  static constexpr std::array<const char*, 5> texts{{
      "mode-zero", "mode-one", "mode-two", "mode-three", "mode-four",
  }};
  const auto index = selector < texts.size() ? selector : 3U;
  return static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
      texts[index]));
}

inline void __cdecl run_initialize(
    void* parent,
    const caocao::native::ConfigurationWindowDependencies& hooks) {
  caocao::native::initialize_configuration_window_controls_41bdb1_with_dependencies(
      parent, hooks);
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.events.clear();
  ctx.selection = 0xF0F0F0F0U;
  reset_configuration_window_dependencies();
  auto& deps = configuration_window_dependencies();
  deps.get_item = &get_item;
  deps.send_message = &send_message;
  deps.query_state_mask = &query_state_mask;
  deps.read_choice_41c330 = &read_choice;
  deps.read_type_41c310 = &read_type;
  deps.read_resource_mode_40b8b0 = &read_resource_mode;
  deps.set_session_end = &set_session_end;
  deps.apply_selection_41b92d = &apply_selection;
  deps.initialize_controls_41bdb1 = &initialize_controls;
  deps.end_dialog = &end_dialog;
  deps.invalidate_rect = &invalidate_rect;
  deps.update_window = &update_window;
  deps.reparent_47252b = &reparent;
  deps.repaint_47257e = &repaint;
  deps.apply_mode_40af77 = &apply_mode;
  deps.draw_border_7128b = &draw_border;
  deps.draw_styled_border_7158b = &draw_styled;
  deps.draw_owner_button_71981 = &draw_owner;
  deps.draw_list_item_71fde = &draw_list;
  deps.item_count_41c3b0 = &item_count;
  deps.item_descriptor_40af14 = &item_descriptor;
  deps.store_selection_49773c = &store_selection;
  ctx.hooks = &deps;

  const auto parent = item_pointer(0x777U);
  std::uint32_t output = 0U;
  if (vector.function == 0x0041BADD) {
    output = static_cast<std::uint32_t>(configuration_window_procedure_41badd(
        parent, vector.message, vector.wparam,
        static_cast<std::intptr_t>(vector.lparam)));
  } else if (vector.function == 0x0041BDB1) {
    run_initialize(parent, deps);
  } else if (vector.function == 0x0041C069) {
    output = static_cast<std::uint32_t>(selection_window_procedure_41c069(
        parent, vector.message, vector.wparam,
        static_cast<std::intptr_t>(vector.lparam)));
  } else {
    reset_configuration_window_dependencies();
    ctx.hooks = nullptr;
    return "unsupported-function";
  }
  reset_configuration_window_dependencies();
  ctx.hooks = nullptr;
  auto result = ctx.events + "output=" + fixed(output);
  if (vector.function == 0x0041C069) {
    result += ";selection=" + fixed(ctx.selection);
  }
  return result;
}

}  // namespace configuration_window_procedure_test_support
