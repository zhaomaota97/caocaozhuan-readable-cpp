#pragma once

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_flow.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace caocao::test_support {

struct FlowVector {
  std::string name;
  std::vector<std::uint32_t> selections;
  std::uint32_t action_status = 0;
  std::uint32_t check_result = 0;
  std::uint32_t dialog_return = 0;
};

struct FlowResult {
  std::int32_t result = 0;
  std::string order;
  std::uint32_t dialog_count = 0;
  caocao::native::DialogFlowState state{};
  std::uint32_t extent = 0;
  bool clear_is_zero = false;
  bool arguments_are_valid = false;
};

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) throw 0;
  return static_cast<std::uint32_t>(value);
}

inline std::vector<FlowVector> load_flow_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw 0;
  std::vector<FlowVector> vectors;
  std::string line;
  if (!std::getline(stream, line)) throw 0;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      if (index + 1U != fields.size()) {
        if (separator == std::string::npos) throw 0;
        start = separator + 1U;
      }
    }
    FlowVector vector{fields[0], {}, parse_hex(fields[2]),
                      parse_hex(fields[3]), parse_hex(fields[4])};
    start = 0;
    for (;;) {
      const auto separator = fields[1].find(',', start);
      vector.selections.push_back(parse_hex(fields[1].substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start)));
      if (separator == std::string::npos) break;
      start = separator + 1U;
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

class FlowHarness {
 public:
  explicit FlowHarness(const FlowVector& vector) : vector_(vector) {}

  FlowResult run() {
    auto& state = caocao::native::dialog_flow_state();
    state = {};
    state.end_marker_48bad8 = 0xDEADBEEFU;
    state.container_result_496f60 = 0x13572468U;
    clear_.fill(0xa5U);
    order_.clear();
    dialog_count_ = 0;
    arguments_are_valid_ = true;
    selection_index_ = 0;
    caocao::native::reset_dialog_flow_dependencies();
    auto& hooks = caocao::native::dialog_flow_dependencies();
    hooks.container_extent = &container_extent;
    hooks.fill_bytes = &fill_bytes;
    hooks.initialize_modules = &initialize_modules;
    hooks.initialize_action_record = &initialize_action_record;
    hooks.initialize_window = &initialize_window;
    hooks.choose_new_game = &choose_new_game;
    hooks.open_kankyou = &open_kankyou;
    hooks.check_selection = &check_selection;
    hooks.show_error = &show_error;
    hooks.hide_windows = &hide_windows;
    hooks.reset_status = &reset_status;

    const auto previous_entry = caocao::native::dialog_box_param_a_entry();
    const auto previous_instance = caocao::native::dialog_instance();
    const auto previous_parent = caocao::native::dialog_parent();
    caocao::native::set_dialog_box_param_a_entry(&record_dialog);
    caocao::native::set_dialog_instance(
        reinterpret_cast<void*>(0x00400000U));
    caocao::native::set_dialog_parent(
        reinterpret_cast<void*>(0x45670000U));
    active_ = this;
    const auto result = caocao::native::run_start_dialog_flow_41bf67();
    active_ = nullptr;
    caocao::native::set_dialog_box_param_a_entry(previous_entry);
    caocao::native::set_dialog_instance(previous_instance);
    caocao::native::set_dialog_parent(previous_parent);
    caocao::native::reset_dialog_flow_dependencies();

    FlowResult output;
    output.result = result;
    output.order = order_;
    output.dialog_count = dialog_count_;
    output.state = state;
    output.extent = state.container_result_496f60;
    output.clear_is_zero = std::all_of(
        clear_.begin(), clear_.end(), [](std::uint8_t value) {
          return value == 0;
        });
    output.arguments_are_valid = arguments_are_valid_;
    return output;
  }

 private:
  static FlowHarness& active() {
    if (active_ == nullptr) throw 0;
    return *active_;
  }

  void event(char value) { order_.push_back(value); }

  static std::uint32_t __fastcall container_extent(
      void* object, void*, std::uint32_t offset, std::uint32_t first_index,
      std::uint32_t count) noexcept {
    auto& self = active();
    self.event('c');
    self.arguments_are_valid_ &= object ==
            reinterpret_cast<void*>(0x004aab68U) &&
        offset == 0 && first_index == 0 && count == 4;
    return 0x22223333U;
  }

  static void __cdecl fill_bytes(
      std::uint8_t* output, std::uint32_t count,
      std::uint32_t value) noexcept {
    auto& self = active();
    self.event('f');
    self.arguments_are_valid_ &= output ==
            reinterpret_cast<std::uint8_t*>(0x004a1128U) &&
        count == 0x16U && value == 0;
    std::fill(self.clear_.begin(), self.clear_.end(),
              static_cast<std::uint8_t>(value));
  }

  static void __cdecl initialize_modules() noexcept { active().event('m'); }

  static void __fastcall initialize_action_record(void* object) noexcept {
    auto& self = active();
    self.event('a');
    self.arguments_are_valid_ &= object ==
        reinterpret_cast<void*>(0x004b0770U);
  }

  static void __fastcall initialize_window(
      void* object, void*, std::uint32_t mode) noexcept {
    auto& self = active();
    self.event('w');
    self.arguments_are_valid_ &= object ==
            reinterpret_cast<void*>(0x004b69b8U) && mode == 0x12U;
  }

  static void __cdecl choose_new_game() noexcept {
    auto& self = active();
    self.event('h');
    caocao::native::dialog_flow_state().status_48b4c8 =
        static_cast<std::int32_t>(self.vector_.action_status);
  }

  static void __cdecl open_kankyou() noexcept {
    auto& self = active();
    self.event('k');
    caocao::native::dialog_flow_state().status_48b4c8 =
        static_cast<std::int32_t>(self.vector_.action_status);
  }

  static std::uint32_t __cdecl check_selection() noexcept {
    auto& self = active();
    self.event('v');
    return self.vector_.check_result;
  }

  static void __cdecl show_error(const char* format) noexcept {
    auto& self = active();
    self.event('e');
    self.arguments_are_valid_ &= format ==
        reinterpret_cast<const char*>(0x0048b608U);
  }

  static void __cdecl hide_windows() noexcept { active().event('x'); }
  static void __cdecl reset_status() noexcept { active().event('r'); }

  static std::intptr_t __stdcall record_dialog(
      void* instance, const char* template_name, void* parent,
      void* procedure, std::intptr_t parameter) noexcept {
    auto& self = active();
    self.event('d');
    self.arguments_are_valid_ &= instance ==
            reinterpret_cast<void*>(0x00400000U) &&
        parent == reinterpret_cast<void*>(0x45670000U) &&
        template_name == reinterpret_cast<const char*>(0xc1U) &&
        procedure == reinterpret_cast<void*>(0x0041c069U) && parameter == 0;
    std::uint32_t selection = 3;
    if (self.selection_index_ < self.vector_.selections.size()) {
      selection = self.vector_.selections[self.selection_index_++];
    } else {
      self.arguments_are_valid_ = false;
    }
    ++self.dialog_count_;
    caocao::native::dialog_flow_state().selected_option_49773c = selection;
    return static_cast<std::intptr_t>(self.vector_.dialog_return);
  }

  static inline FlowHarness* active_ = nullptr;

  FlowVector vector_;
  std::array<std::uint8_t, 0x16> clear_{};
  std::string order_;
  std::uint32_t dialog_count_ = 0;
  std::size_t selection_index_ = 0;
  bool arguments_are_valid_ = true;
};

inline std::string text(std::initializer_list<char> values) {
  return std::string(values);
}

inline std::string format_flow_result(
    const std::string& name, const FlowResult& result) {
  std::string output = text({'n', 'a', 'm', 'e', '='});
  output += name;
  output += text({' ', 'r', 'e', 's', 'u', 'l', 't', '='});
  output += hex8(static_cast<std::uint32_t>(result.result));
  output += text({' ', 'o', 'r', 'd', 'e', 'r', '='});
  output += result.order;
  output += text({' ', 'd', 'i', 'a', 'l', 'o', 'g', 's', '='});
  output += std::to_string(result.dialog_count);
  output += text({' ', 's', 't', 'a', 't', 'u', 's', '='});
  output += hex8(static_cast<std::uint32_t>(result.state.status_48b4c8));
  output += text({' ', 's', 'e', 'l', 'e', 'c', 't', 'e', 'd', '='});
  output += hex8(result.state.selected_option_49773c);
  output += text({' ', 'e', 'n', 'd', '='});
  output += hex8(result.state.end_marker_48bad8);
  output += text({' ', 'e', 'x', 't', 'e', 'n', 't', '='});
  output += hex8(result.extent);
  output += text({' ', 'c', 'l', 'e', 'a', 'r', '='});
  output += result.clear_is_zero ? '1' : '0';
  output += text({' ', 'a', 'r', 'g', 's', '='});
  output += result.arguments_are_valid ? '1' : '0';
  return output;
}

}  // namespace caocao::test_support
