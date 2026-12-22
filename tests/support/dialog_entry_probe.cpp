#include <caocao/native/dialog_entry.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uintptr_t instance;
  std::uintptr_t parent;
  std::uintptr_t return_value;
  std::uintptr_t resource;
};

struct DialogCall {
  void* expected_object = nullptr;
  std::uintptr_t expected_instance = 0;
  std::uintptr_t expected_parent = 0;
  std::uint32_t calls = 0;
  void* received_object = nullptr;
  void* received_instance = nullptr;
  void* received_parent = nullptr;
  std::uintptr_t template_name = 0;
  std::uintptr_t procedure = 0;
  std::uintptr_t parameter = 0;
  std::intptr_t return_value = 0;
};

DialogCall* active_call = nullptr;

std::intptr_t __stdcall record_dialog_call(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept {
  auto& call = *active_call;
  call.calls += 1U;
  call.received_instance = instance;
  call.received_parent = parent;
  call.template_name = reinterpret_cast<std::uintptr_t>(template_name);
  call.procedure = reinterpret_cast<std::uintptr_t>(dialog_procedure);
  call.received_object = reinterpret_cast<void*>(parameter);
  call.parameter = static_cast<std::uintptr_t>(parameter);
  return call.return_value;
}

std::uintptr_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal vector value: " + text);
  }
  return static_cast<std::uintptr_t>(value);
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");

  std::vector<Vector> vectors;
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields;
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
    vectors.push_back({
        fields[0], static_cast<std::uint32_t>(parse_hex(fields[1])),
        parse_hex(fields[2]), parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5])});
  }
  return vectors;
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

void run_vector(const Vector& vector) {
  const auto previous = caocao::native::dialog_box_param_a_entry();
  const auto previous_create = caocao::native::create_dialog_param_a_entry();
  const auto previous_instance = caocao::native::dialog_instance();
  const auto previous_parent = caocao::native::dialog_parent();
  caocao::native::set_dialog_box_param_a_entry(&record_dialog_call);
  caocao::native::set_create_dialog_param_a_entry(&record_dialog_call);
  caocao::native::set_dialog_instance(
      reinterpret_cast<void*>(vector.instance));
  caocao::native::set_dialog_parent(reinterpret_cast<void*>(vector.parent));

  std::array<std::uint8_t, 0x2100> object{};
  DialogCall call;
  call.expected_object = object.data();
  call.expected_instance = vector.instance;
  call.expected_parent = vector.parent;
  call.return_value = static_cast<std::intptr_t>(vector.return_value);
  active_call = &call;
  const auto instance = reinterpret_cast<void*>(vector.instance);
  const auto parent = reinterpret_cast<void*>(vector.parent);
  std::intptr_t result = 0;
  if (vector.function == 0x004680b2U) {
    result = caocao::native::open_configuration_dialog(
        object.data(), nullptr, instance, parent);
  } else if (vector.function == 0x0046a9cdU) {
    result = caocao::native::open_alternative_dialog(
        object.data(), nullptr, instance, parent);
  } else if (vector.function == 0x00479f5fU) {
    result = caocao::native::open_dialog_default_open_dialog_panel(
        object.data(), nullptr, instance, parent);
  } else if (vector.function == 0x0046b799U) {
    result = caocao::native::open_dialog_default_open_high_mode_dialog(
        object.data(), nullptr, instance, parent);
  } else if (vector.function == 0x0046c030U) {
    result = caocao::native::open_dialog_default_open_primary_dialog(
        object.data(), nullptr, instance, parent);
  } else if (vector.function == 0x0046d098U) {
    result = caocao::native::open_dynamic_dialog(
        object.data(), nullptr, static_cast<std::uint32_t>(vector.resource),
        parent);
  } else if (vector.function == 0x0046eafcU) {
    result = caocao::native::open_dialog_default_open_dialog_11a(
        object.data(), nullptr, parent);
  } else if (vector.function == 0x0046eba9U) {
    result = caocao::native::open_dialog_default_open_dialog_f2(
        object.data(), nullptr, parent);
  } else if (vector.function == 0x0046ee76U) {
    result = caocao::native::open_dialog_main_slot_1(object.data(), nullptr);
  } else if (vector.function == 0x0045bc05U) {
    result = caocao::native::open_dialog_main_slot_2(object.data(), nullptr);
  } else if (vector.function == 0x0046d3d2U) {
    result = caocao::native::open_dialog_default_create(
        object.data(), nullptr, parent,
        reinterpret_cast<void*>(vector.resource));
  } else if (vector.function == 0x0046efdcU) {
    result = caocao::native::open_dialog_default_open(
        object.data(), nullptr, static_cast<std::uint32_t>(vector.resource));
  } else if (vector.function == 0x0046f982U) {
    result = caocao::native::open_dialog_show_fixed_dialog(
        object.data(), nullptr, parent, 0x10203040U, 0x50607080U,
        static_cast<std::uint32_t>(vector.resource), 0x90a0b0c0U);
  } else if (vector.function == 0x00471080U) {
    result = caocao::native::open_dialog_main_slot_3(object.data(), nullptr);
  } else if (vector.function == 0x0047008dU) {
    result = caocao::native::open_dialog_main_slot_4(
        object.data(), nullptr, parent,
        static_cast<std::uint32_t>(vector.resource));
  } else if (vector.function == 0x004700c4U) {
    result = caocao::native::open_dialog_default_open_dialog(
        object.data(), nullptr, parent,
        static_cast<std::uint32_t>(vector.resource), 0xaaU, 0xbbU);
  } else if (vector.function == 0x004701fbU) {
    result = caocao::native::open_dialog_system_open_item(
        object.data(), nullptr, 0x10203040U, 0x50607080U, parent);
  } else if (vector.function == 0x0046d0c8U) {
    result = caocao::native::create_dynamic_dialog(
        object.data(), nullptr, static_cast<std::uint32_t>(vector.resource),
        parent);
  } else if (vector.function == 0x0041bf43U) {
    result = caocao::native::open_kankyou_dialog();
  } else {
    throw std::runtime_error("unknown vector function: " + vector.name);
  }
  active_call = nullptr;
  caocao::native::set_dialog_box_param_a_entry(previous);
  caocao::native::set_create_dialog_param_a_entry(previous_create);
  caocao::native::set_dialog_instance(previous_instance);
  caocao::native::set_dialog_parent(previous_parent);

  const auto field_offset = vector.function == 0x004680b2U ? 0x54U :
      vector.function == 0x00479f5fU ? 0x50U :
      vector.function == 0x0046d3d2U ? 0x24U :
      vector.function == 0x0046efdcU ? 0x278U :
      vector.function == 0x0046f982U ? 0x0cU :
      vector.function == 0x0047008dU ? 0x2024U :
      vector.function == 0x004700c4U ? 0x24U : 0x04U;
  std::uintptr_t stored_parent = 0;
  std::memcpy(&stored_parent, object.data() + field_offset,
              sizeof(stored_parent));
  std::uint32_t expected_template = 0;
  std::uint32_t expected_procedure = 0;
  switch (vector.function) {
    case 0x004680b2U: expected_template = 0x145U; expected_procedure = 0x0046d00bU; break;
    case 0x0046a9cdU: expected_template = 0x147U; expected_procedure = 0x0046ce1cU; break;
    case 0x00479f5fU: expected_template = 0x0baU; expected_procedure = 0x0047ae9cU; break;
    case 0x0046b799U: expected_template = 0x149U; expected_procedure = 0x0046cea9U; break;
    case 0x0046c030U: expected_template = 0x148U; expected_procedure = 0x0046cf36U; break;
    case 0x0046d098U:
    case 0x0046d0c8U:
      expected_template = static_cast<std::uint32_t>(vector.resource) & 0xffffU;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0046eafcU:
      expected_template = 0x011aU;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0046eba9U:
      expected_template = 0x00f2U;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0046ee76U:
      expected_template = 0x014fU;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0045bc05U:
      expected_template = 0x0117U;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0046d3d2U:
      expected_template = 0x0159U;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0046efdcU:
      expected_template = static_cast<std::uint32_t>(vector.resource) == 0U
                              ? 0x0151U : 0x0152U;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0046f982U:
      expected_template = static_cast<std::uint32_t>(vector.resource);
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x00471080U:
      expected_template = 0x014dU;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0047008dU:
      expected_template = 0x011dU;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x004700c4U:
      expected_template = 0x00a7U;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x004701fbU:
      expected_template = 0x014eU;
      expected_procedure = 0x0046d0f8U;
      break;
    case 0x0041bf43U:
      expected_template = 0x0048b600U;
      expected_procedure = 0x0041baddU;
      break;
    default: break;
  }

  std::cout << "name=" << vector.name << " result=";
  print_hex(static_cast<std::uint32_t>(result));
  std::cout << " expected=";
  print_hex(static_cast<std::uint32_t>(vector.return_value));
  std::cout << " field=";
  print_hex(static_cast<std::uint32_t>(stored_parent));
  std::cout << " calls=" << call.calls << " instance="
            << (reinterpret_cast<std::uintptr_t>(call.received_instance) ==
                        call.expected_instance ? 1 : 0)
            << " parent="
            << (reinterpret_cast<std::uintptr_t>(call.received_parent) ==
                        call.expected_parent ? 1 : 0)
            << " object=" << (call.received_object == call.expected_object ? 1 : 0)
            << " lparam="
            << (call.parameter ==
                        reinterpret_cast<std::uintptr_t>(call.expected_object)
                    ? 1 : 0)
            << " template=";
  print_hex(static_cast<std::uint32_t>(call.template_name));
  std::cout << " expected=";
  print_hex(expected_template);
  std::cout << " procedure=";
  print_hex(static_cast<std::uint32_t>(call.procedure));
  std::cout << " expected=";
  print_hex(expected_procedure);
  std::cout << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector : load_vectors(argv[1])) run_vector(vector);
  return 0;
}
