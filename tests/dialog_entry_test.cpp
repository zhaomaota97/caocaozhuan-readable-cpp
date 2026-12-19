#include <caocao/native/dialog_entry.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <source_location>

namespace {

void expect_equal(std::uintptr_t actual, std::uintptr_t expected,
                  const std::source_location& location =
                      std::source_location::current()) {
  if (actual != expected) {
    std::cerr << location.line() << std::endl << expected << std::endl
              << actual << std::endl;
    std::abort();
  }
}

struct CapturedCall {
  void* instance = nullptr;
  void* parent = nullptr;
  std::uintptr_t template_name = 0;
  std::uintptr_t procedure = 0;
  void* parameter = nullptr;
  std::uint32_t count = 0;
};

CapturedCall captured;

std::intptr_t __stdcall capture_dialog_call(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept {
  captured.instance = instance;
  captured.parent = parent;
  captured.template_name = reinterpret_cast<std::uintptr_t>(template_name);
  captured.procedure = reinterpret_cast<std::uintptr_t>(dialog_procedure);
  captured.parameter = reinterpret_cast<void*>(parameter);
  captured.count += 1U;
  return -1;
}

std::uintptr_t load_pointer(
    const std::array<std::uint8_t, 0x100>& object,
    std::size_t offset) {
  std::uintptr_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto previous = dialog_box_param_a_entry();
  if (previous == nullptr) std::abort();
  set_dialog_box_param_a_entry(&capture_dialog_call);

  alignas(4) std::array<std::uint8_t, 0x100> object{};
  const auto instance = reinterpret_cast<void*>(0x12340000U);
  const auto parent = reinterpret_cast<void*>(0x23450000U);
  open_configuration_dialog_4680b2(object.data(), instance, parent);
  expect_equal(load_pointer(object, 0x54),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(instance));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.template_name, 0x145U);
  expect_equal(captured.procedure, 0x0046d00bU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  captured = {};
  open_alternative_dialog_46a9cd(object.data(), instance, nullptr);
  expect_equal(load_pointer(object, 0x04), 0U);
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(instance));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent), 0U);
  expect_equal(captured.template_name, 0x147U);
  expect_equal(captured.procedure, 0x0046ce1cU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  set_dialog_box_param_a_entry(previous);
  return 0;
}
