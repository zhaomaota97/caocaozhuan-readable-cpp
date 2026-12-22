#pragma once

#include <caocao/native/dialog_owner_selection.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_owner_selection_test_support {

constexpr std::uint32_t kReceiverLabel = 0x51000000U;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t selection{0};
  std::uint32_t window{0};
  std::int32_t style{0};
  std::uint32_t visible{0};
  std::uint32_t initial_owner{0};
  std::uint32_t initial_probe{0};
  std::vector<std::uint32_t> owner_sequence;
  std::vector<std::uint32_t> node_window_sequence;
  std::vector<std::uint32_t> enum_windows;
  std::vector<std::uint32_t> enum_style;
  std::vector<std::uint32_t> enum_visible;
  std::vector<std::uint32_t> enum_owner;
  std::vector<std::uint32_t> enum_probe;
  std::vector<std::uint32_t> parent_sequence;
  std::vector<std::uint32_t> alloc_sequence;
  std::uint32_t cursor_window{0};
};

struct Output {
  std::string events;
  int result{0};
  std::uint32_t selection{0};
  std::uint32_t cursor{0};
  std::uint32_t linked_child{0};
  std::uint32_t child_window{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::size_t owner_index{0};
  std::size_t node_index{0};
  std::size_t enum_index{0};
  std::size_t parent_index{0};
  std::size_t alloc_index{0};
  bool initial_owner_used{false};
  bool initial_probe_used{false};
  bool enumerating{false};
  std::array<std::array<std::uint8_t, 0x20>, 4> children{};
  const void* receiver{nullptr};
  std::string events;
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

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto separator = line.find('\t', start);
    fields.push_back(line.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start));
    if (separator == std::string::npos) return fields;
    start = separator + 1;
  }
}

inline std::vector<std::uint32_t> parse_list(const std::string& text) {
  std::vector<std::uint32_t> result;
  if (text == "-") return result;
  std::size_t start = 0;
  while (true) {
    const auto separator = text.find(';', start);
    result.push_back(parse_hex(text.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start)));
    if (separator == std::string::npos) return result;
    start = separator + 1;
  }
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
    const auto fields = split_tabs(line);
    if (fields.size() != 18U) return {};
    result.push_back({
        fields[0], fields[1], parse_hex(fields[2]), parse_hex(fields[3]),
        static_cast<std::int32_t>(parse_hex(fields[4])), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_list(fields[8]),
        parse_list(fields[9]), parse_list(fields[10]), parse_list(fields[11]),
        parse_list(fields[12]), parse_list(fields[13]), parse_list(fields[14]),
        parse_list(fields[15]), parse_list(fields[16]), parse_hex(fields[17]),
    });
  }
  return result;
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t pointer_value(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

inline std::uint32_t child_label(const void* object) {
  auto& ctx = context();
  if (object == ctx.receiver) return kReceiverLabel;
  for (std::size_t index = 0; index < ctx.children.size(); ++index) {
    if (object == ctx.children[index].data()) {
      return ctx.vector->alloc_sequence[index];
    }
  }
  return pointer_value(object);
}

inline void* __cdecl find_owner(std::int32_t window) noexcept {
  auto& ctx = context();
  ctx.events += "find:window=" + fixed(static_cast<std::uint32_t>(window)) + ';';
  if (ctx.enumerating) {
    const auto index = ctx.enum_index;
    return pointer(index < ctx.vector->enum_owner.size()
                       ? ctx.vector->enum_owner[index]
                       : 0U);
  }
  if (!ctx.initial_owner_used) {
    ctx.initial_owner_used = true;
    return pointer(ctx.vector->initial_owner);
  }
  const auto index = ctx.owner_index++;
  return pointer(index < ctx.vector->owner_sequence.size()
                     ? ctx.vector->owner_sequence[index]
                     : 0U);
}

inline std::uint32_t __cdecl probe_tracked(void* window) noexcept {
  auto& ctx = context();
  ctx.events += "probe:window=" + fixed(pointer_value(window)) + ';';
  if (ctx.enumerating) {
    const auto index = ctx.enum_index;
    return index < ctx.vector->enum_probe.size()
        ? ctx.vector->enum_probe[index]
        : 0U;
  }
  if (!ctx.initial_probe_used) {
    ctx.initial_probe_used = true;
    return ctx.vector->initial_probe;
  }
  return 0U;
}

inline void __fastcall attach_window(
    void* receiver, void*, void* window) noexcept {
  context().events += "attach:object=" +
      fixed(receiver == nullptr ? 0U : child_label(receiver)) +
      ":window=" + fixed(pointer_value(window)) + ';';
}

inline std::uint32_t __fastcall node_window(const void* node, void*) noexcept {
  auto& ctx = context();
  ctx.events += "nodewindow:object=" + fixed(pointer_value(node)) + ';';
  const auto index = ctx.node_index++;
  return index < ctx.vector->node_window_sequence.size()
      ? ctx.vector->node_window_sequence[index]
      : 0U;
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  auto& ctx = context();
  ctx.events += "style:window=" + fixed(pointer_value(window)) + ":index=" +
      fixed(static_cast<std::uint32_t>(index)) + ';';
  if (!ctx.enumerating) return ctx.vector->style;
  const auto position = ctx.enum_index;
  return static_cast<std::int32_t>(
      position < ctx.vector->enum_style.size() ? ctx.vector->enum_style[position]
                                               : 0U);
}

inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  auto& ctx = context();
  ctx.events += "visible:window=" + fixed(pointer_value(window)) + ';';
  if (!ctx.enumerating) return static_cast<std::int32_t>(ctx.vector->visible);
  const auto position = ctx.enum_index;
  return static_cast<std::int32_t>(position < ctx.vector->enum_visible.size()
                                       ? ctx.vector->enum_visible[position]
                                       : 0U);
}

inline std::uint32_t __stdcall get_thread_process_id(
    void* window, std::uint32_t* process_id) noexcept {
  context().events += "thread:window=" + fixed(pointer_value(window)) + ';';
  if (process_id != nullptr) *process_id = 0U;
  return 0x1234U;
}

inline int __stdcall enumerate_thread_windows(
    std::uint32_t thread, caocao::native::DialogOwnerEnumerationCallback callback,
    void* parameter) noexcept {
  auto& ctx = context();
  ctx.events += "enum:thread=" + fixed(thread) + ';';
  ctx.enumerating = true;
  for (const auto window : ctx.vector->enum_windows) {
    callback(pointer(window), parameter);
    ++ctx.enum_index;
  }
  ctx.enumerating = false;
  return 1;
}

inline void* __stdcall get_parent(void* window) noexcept {
  auto& ctx = context();
  ctx.events += "parent:window=" + fixed(pointer_value(window)) + ';';
  const auto index = ctx.parent_index++;
  return pointer(index < ctx.vector->parent_sequence.size()
                     ? ctx.vector->parent_sequence[index]
                     : 0U);
}

inline std::uint32_t __cdecl allocate_node(std::uint32_t size) noexcept {
  auto& ctx = context();
  ctx.events += "allocate:size=" + fixed(size) + ';';
  if (ctx.alloc_index >= ctx.children.size()) return 0U;
  return pointer_value(ctx.children[ctx.alloc_index++].data());
}

inline void* __cdecl construct_node(void* object) noexcept {
  context().events += "construct:object=" + fixed(child_label(object)) + ';';
  return object;
}

inline void reset_context(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.owner_index = 0;
  ctx.node_index = 0;
  ctx.enum_index = 0;
  ctx.parent_index = 0;
  ctx.alloc_index = 0;
  ctx.initial_owner_used = false;
  ctx.initial_probe_used = false;
  ctx.enumerating = false;
  ctx.receiver = nullptr;
  ctx.events.clear();
  for (auto& child : ctx.children) child.fill(0xA5U);
}

inline Output run(const Vector& vector) {
  reset_context(vector);
  using namespace caocao::native;
  dialog_owner_selection_dependencies() = {
      &find_owner, &probe_tracked, &attach_window, &node_window, &get_parent,
      &get_window_long, &is_window_visible, &get_thread_process_id,
      &enumerate_thread_windows, &allocate_node, &construct_node,
  };

  Output output;
  if (vector.operation == "e523") {
    std::array<std::uint8_t, 0x30> receiver;
    receiver.fill(0xA5U);
    context().receiver = receiver.data();
    store_u32(receiver.data(), 0x10U, 0xDEADBEEFU);
    select_dialog_owner_46e523(
        receiver.data(), nullptr, pointer(vector.selection), pointer(vector.window));
    output.selection = load_u32(receiver.data(), 0x10U);
  } else {
    std::array<std::uint8_t, 0x30> receiver;
    receiver.fill(0xA5U);
    context().receiver = receiver.data();
    store_u32(receiver.data(), 0x0CU, 0xDEADBEEFU);
    store_u32(receiver.data(), 0x10U, vector.cursor_window);
    void* cursor = receiver.data();
    output.result = enumerate_dialog_owner_window_46e5ff(
        pointer(vector.window), &cursor);
    output.cursor = child_label(cursor);
    output.linked_child = child_label(pointer(load_u32(receiver.data(), 0x0CU)));
    output.child_window = output.linked_child == 0xDEADBEEFU
        ? 0xDEADBEEFU
        : load_u32(pointer(load_u32(receiver.data(), 0x0CU)), 0x10U);
  }
  reset_dialog_owner_selection_dependencies();
  output.events = context().events;
  return output;
}

inline std::string format(const Output& output) {
  std::ostringstream stream;
  stream << output.events << "result=" << fixed(static_cast<std::uint32_t>(
      output.result)) << ":selection=" << fixed(output.selection)
         << ":cursor=" << fixed(output.cursor) << ":link="
         << fixed(output.linked_child) << ":inherited="
         << fixed(output.child_window);
  return stream.str();
}

}  // namespace dialog_owner_selection_test_support
