#pragma once

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_session.hpp>
#include <caocao/native/session_dialog_procedure.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace caocao::test_support {

struct DialogSessionVector {
  std::string name;
  bool allocation_succeeds = true;
  std::uint32_t active_count = 0;
  std::int32_t limit = 0;
  std::array<std::uint8_t, 15> selected{};
};

struct DialogSessionResult {
  std::uint32_t allocation_size = 0;
  bool object_slot_matches = false;
  std::array<std::uint32_t, 31> values{};
  std::uint32_t secondary_state = 0;
  std::uint32_t exchange_value = 0;
  std::uint32_t getters = 0;
  std::uint32_t resolvers = 0;
  bool all_getter_objects_match = true;
  bool all_resolver_objects_match = true;
  bool message_called = false;
  bool message_parent_matches = false;
  bool message_text_matches = false;
  bool message_caption_matches = false;
  bool message_type_matches = false;
  bool dialog_called = false;
  bool dialog_instance_matches = false;
  bool dialog_parent_matches = false;
  bool dialog_resource_matches = false;
  bool dialog_procedure_matches = false;
  bool dialog_parameter_matches = false;
  bool initialize_called = false;
  bool initialize_object_matches = false;
  bool initialize_units_matches = false;
  bool initialize_count_matches = false;
  bool initialize_limit_matches = false;
  bool destroy_called = false;
  bool destroy_object_matches = false;
  bool destroy_flags_matches = false;
  bool result_is_table = false;
  std::string order;
};

inline std::string session_hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string format_dialog_session_result(
    const std::string& name, const DialogSessionResult& result) {
  std::ostringstream stream;
  stream << "name=" << name;
  stream << " result=";
  if (result.result_is_table) {
    stream << "table";
  } else {
    stream << "null";
  }
  stream << " order=" << result.order;
  stream << " alloc=" << session_hex8(result.allocation_size);
  stream << " object=";
  if (result.object_slot_matches) {
    stream << '1';
  } else {
    stream << '0';
  }
  stream << " table=";
  for (std::size_t index = 0; index < result.values.size(); ++index) {
    if (index != 0) stream << ',';
    stream << session_hex8(result.values[index]);
  }
  stream << " secondary=" << session_hex8(result.secondary_state);
  stream << " exchange=" << session_hex8(result.exchange_value);
  stream << " msg=" << result.message_called << ','
         << result.message_parent_matches << ','
         << result.message_text_matches << ','
         << result.message_caption_matches << ','
         << result.message_type_matches;
  stream << " dialog=" << result.dialog_called << ','
         << result.dialog_instance_matches << ','
         << result.dialog_parent_matches << ','
         << result.dialog_resource_matches << ','
         << result.dialog_procedure_matches << ','
         << result.dialog_parameter_matches;
  stream << " init=" << result.initialize_called << ','
         << result.initialize_object_matches << ','
         << result.initialize_units_matches << ','
         << result.initialize_count_matches << ','
         << result.initialize_limit_matches;
  stream << " destroy=" << result.destroy_called << ','
         << result.destroy_object_matches << ','
         << result.destroy_flags_matches;
  stream << " gets=" << result.getters;
  stream << " resolves=" << result.resolvers << ','
         << result.all_getter_objects_match << ','
         << result.all_resolver_objects_match;
  return stream.str();
}

inline std::vector<DialogSessionVector> load_dialog_session_vectors(
    const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::vector<DialogSessionVector> vectors;
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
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
        if (separator == std::string::npos) {
          throw std::runtime_error("malformed vector row: " + line);
        }
        start = separator + 1U;
      }
    }
    DialogSessionVector vector;
    vector.name = fields[0];
    vector.allocation_succeeds = std::stoul(fields[1], nullptr, 0) != 0;
    vector.active_count = static_cast<std::uint32_t>(
        std::stoul(fields[2], nullptr, 0));
    vector.limit = static_cast<std::int32_t>(
        std::stoul(fields[3], nullptr, 0));
    std::size_t value_start = 0;
    for (std::size_t index = 0; index < vector.selected.size(); ++index) {
      const auto separator = fields[4].find(',', value_start);
      const auto value = fields[4].substr(
          value_start, separator == std::string::npos
                           ? std::string::npos : separator - value_start);
      vector.selected[index] = static_cast<std::uint8_t>(
          std::stoul(value, nullptr, 16));
      value_start = separator == std::string::npos
                        ? fields[4].size() : separator + 1U;
    }
    vectors.push_back(vector);
  }
  return vectors;
}

class DialogSessionHarness {
 public:
  explicit DialogSessionHarness(const DialogSessionVector& vector)
      : vector_(vector) {
    object_slot_ = reinterpret_cast<void*>(0x11111111U);
    values_.fill(0xa5a5a5a5U);
    values_[15] = 0x13572468U;
    dependencies_ = {
        &exchange_global,
        &allocate,
        &construct,
        &initialize,
        &read_indexed_byte,
        &resolve_indexed_value,
        &destroy,
        &message_box,
        &object_slot_,
        values_.data(),
        &values_[15],
    };
    active_ = this;
    previous_dialog_entry_ = caocao::native::dialog_box_param_a_entry();
    previous_instance_ = caocao::native::dialog_instance();
    previous_parent_ = caocao::native::dialog_parent();
    caocao::native::set_dialog_box_param_a_entry(&record_dialog);
    caocao::native::set_dialog_instance(
        reinterpret_cast<void*>(0x00400000U));
    caocao::native::set_dialog_parent(
        reinterpret_cast<void*>(0x45670000U));
  }

  ~DialogSessionHarness() {
    caocao::native::set_dialog_box_param_a_entry(previous_dialog_entry_);
    caocao::native::set_dialog_instance(previous_instance_);
    caocao::native::set_dialog_parent(previous_parent_);
    caocao::native::reset_dialog_session_dependencies();
    active_ = nullptr;
  }

  DialogSessionResult run() {
    auto& dependencies = caocao::native::dialog_session_dependencies();
    dependencies = dependencies_;
    std::uint8_t units[16] = {};
    units_ = units;
    const auto result = caocao::native::run_game_session_dialog(
        units, vector_.active_count, vector_.limit);

    DialogSessionResult output;
    output.allocation_size = allocation_size_;
    output.object_slot_matches =
        object_slot_ == (vector_.allocation_succeeds ? fake_object() : nullptr);
    output.values = values_;
    output.secondary_state = values_[15];
    output.exchange_value = exchange_value_;
    output.getters = getters_;
    output.resolvers = resolvers_;
    output.all_getter_objects_match = getter_objects_match_;
    output.all_resolver_objects_match = resolver_objects_match_;
    output.message_called = message_called_;
    output.message_parent_matches = message_parent_matches_;
    output.message_text_matches = message_text_matches_;
    output.message_caption_matches = message_caption_matches_;
    output.message_type_matches = message_type_matches_;
    output.dialog_called = dialog_called_;
    output.dialog_instance_matches = dialog_instance_matches_;
    output.dialog_parent_matches = dialog_parent_matches_;
    output.dialog_resource_matches = dialog_resource_matches_;
    output.dialog_procedure_matches = dialog_procedure_matches_;
    output.dialog_parameter_matches = dialog_parameter_matches_;
    output.initialize_called = initialize_called_;
    output.initialize_object_matches =
        initialize_called_ && initialize_object_matches_;
    output.initialize_units_matches = initialize_units_matches_;
    output.initialize_count_matches = initialize_count_matches_;
    output.initialize_limit_matches = initialize_limit_matches_;
    output.destroy_called = destroy_called_;
    output.destroy_object_matches = destroy_object_matches_;
    output.destroy_flags_matches = destroy_flags_matches_;
    output.result_is_table = result == values_.data();
    output.order = order_;
    return output;
  }

 private:
  static void* fake_object() {
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00500000U));
  }

  static std::uint32_t __cdecl exchange_global(
      std::uint32_t value) noexcept {
    auto& self = *active_;
    self.order_ += 'x';
    const auto previous = self.exchange_value_;
    self.exchange_value_ = value;
    return previous;
  }

  static std::uint32_t __cdecl allocate(std::uint32_t size) noexcept {
    auto& self = *active_;
    self.order_ += 'a';
    self.allocation_size_ = size;
    return self.vector_.allocation_succeeds
               ? static_cast<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(fake_object()))
               : 0U;
  }

  static void* __fastcall construct(void* object) noexcept {
    auto& self = *active_;
    self.order_ += 'n';
    self.initialize_object_matches_ = object == fake_object();
    return object;
  }

  static void __fastcall initialize(void* object, void*, void* units,
                                    std::uint32_t active_count,
                                    std::int32_t limit) noexcept {
    auto& self = *active_;
    self.order_ += 's';
    self.initialize_called_ = true;
    self.initialize_object_matches_ =
        self.initialize_object_matches_ && object == fake_object();
    self.initialize_units_matches_ = units == self.units_;
    self.initialize_count_matches_ = active_count == self.vector_.active_count;
    self.initialize_limit_matches_ = limit == self.vector_.limit;
  }

  static std::uint8_t __fastcall read_indexed_byte(
      const void* object, void*, std::uint32_t index) noexcept {
    auto& self = *active_;
    self.order_ += 'g';
    self.getters_ += 1U;
    self.getter_objects_match_ =
        self.getter_objects_match_ && object == fake_object();
    return index < self.vector_.selected.size()
               ? self.vector_.selected[index] : 0xffU;
  }

  static std::uint32_t __fastcall resolve_indexed_value(
      const void* object, void*, std::uint32_t index) noexcept {
    auto& self = *active_;
    self.order_ += 'r';
    self.resolvers_ += 1U;
    self.resolver_objects_match_ =
        self.resolver_objects_match_ && object == fake_object();
    return 0x60000000U + index;
  }

  static void* __fastcall destroy(void* object, void*,
                                  std::uint32_t flags) noexcept {
    auto& self = *active_;
    self.order_ += 'k';
    self.destroy_called_ = true;
    self.destroy_object_matches_ = object == fake_object();
    self.destroy_flags_matches_ = flags == 1U;
    return object;
  }

  static int __stdcall message_box(void* parent, const char* text,
                                   const char* caption,
                                   std::uint32_t type) noexcept {
    auto& self = *active_;
    self.order_ += 'e';
    self.message_called_ = true;
    self.message_parent_matches_ =
        parent == reinterpret_cast<void*>(0x45670000U);
    self.message_text_matches_ =
        reinterpret_cast<std::uintptr_t>(text) == 0x0048e498U;
    self.message_caption_matches_ =
        reinterpret_cast<std::uintptr_t>(caption) == 0x0048e488U;
    self.message_type_matches_ = type == 0x30U;
    return 1;
  }

  static std::intptr_t __stdcall record_dialog(
      void* instance, const char* template_name, void* parent,
      void* procedure, std::intptr_t parameter) noexcept {
    auto& self = *active_;
    self.order_ += 'd';
    self.dialog_called_ = true;
    self.dialog_instance_matches_ =
        instance == reinterpret_cast<void*>(0x00400000U);
    self.dialog_parent_matches_ =
        parent == reinterpret_cast<void*>(0x45670000U);
    self.dialog_resource_matches_ =
        reinterpret_cast<std::uintptr_t>(template_name) == 0xecU;
    self.dialog_procedure_matches_ =
        procedure == reinterpret_cast<void*>(
                         &caocao::native::session_dialog_procedure);
    self.dialog_parameter_matches_ = parameter == 0;
    return 0x12345678;
  }

  inline static DialogSessionHarness* active_ = nullptr;
  const DialogSessionVector& vector_;
  caocao::native::DialogSessionDependencies dependencies_{};
  caocao::native::DialogBoxParamAEntry previous_dialog_entry_ = nullptr;
  void* previous_instance_ = nullptr;
  void* previous_parent_ = nullptr;
  void* object_slot_ = nullptr;
  std::array<std::uint32_t, 31> values_{};
  std::uint32_t exchange_value_ = 0xe3a5c17bU;
  std::uint32_t allocation_size_ = 0;
  std::uint32_t getters_ = 0;
  std::uint32_t resolvers_ = 0;
  bool getter_objects_match_ = true;
  bool resolver_objects_match_ = true;
  bool message_called_ = false;
  bool message_parent_matches_ = false;
  bool message_text_matches_ = false;
  bool message_caption_matches_ = false;
  bool message_type_matches_ = false;
  bool dialog_called_ = false;
  bool dialog_instance_matches_ = false;
  bool dialog_parent_matches_ = false;
  bool dialog_resource_matches_ = false;
  bool dialog_procedure_matches_ = false;
  bool dialog_parameter_matches_ = false;
  bool initialize_called_ = false;
  bool initialize_object_matches_ = false;
  bool initialize_units_matches_ = false;
  bool initialize_count_matches_ = false;
  bool initialize_limit_matches_ = false;
  bool destroy_called_ = false;
  bool destroy_object_matches_ = false;
  bool destroy_flags_matches_ = false;
  void* units_ = nullptr;
  std::string order_;
};

}  // namespace caocao::test_support
