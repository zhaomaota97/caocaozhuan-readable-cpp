#include <caocao/native/map_resource_loading.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <source_location>
#include <string>
#include <vector>

namespace {

struct Trace {
  std::vector<std::string> calls;
  std::uint8_t selector = 0;
  std::uint32_t decoded_index = 0xFFFFFFFFU;
  std::uint16_t* container = nullptr;
};

Trace trace;

void expect_equal(std::uint32_t actual, std::uint32_t expected,
                  const std::source_location& location =
                      std::source_location::current()) {
  if (actual == expected) return;
  std::fprintf(stderr, "%u %u %u\n", location.line(), expected, actual);
  std::abort();
}

std::uint8_t __fastcall read_selector(const void*, void*) noexcept {
  trace.calls.emplace_back("select");
  return trace.selector;
}

void* __fastcall construct_holder(void* holder, void*) noexcept {
  trace.calls.emplace_back("construct");
  *static_cast<std::uint32_t*>(holder) = 0x11111111U;
  return holder;
}

bool __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  trace.calls.emplace_back(
      std::string("open:") + (path == nullptr ? "" : path));
  return true;
}

std::uint32_t __fastcall probe_container(void*, void*) noexcept {
  trace.calls.emplace_back("probe");
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      trace.container));
}

std::uint32_t __fastcall decode_resource(
    void*, void*, std::uint32_t index, void* output) noexcept {
  trace.calls.emplace_back("decode");
  trace.decoded_index = index;
  return output == trace.container ? 0xCAFEU : 0U;
}

std::uint32_t __fastcall close_holder(std::uint32_t* holder) noexcept {
  trace.calls.emplace_back("close");
  *holder = 0;
  return 1U;
}

std::uint32_t __fastcall query_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  trace.calls.emplace_back("query");
  expect_equal(offset, 0U);
  expect_equal(first_index, 0U);
  expect_equal(count, 4U);
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      trace.container));
}

void __cdecl refresh_display() noexcept {
  trace.calls.emplace_back("refresh");
}

void __cdecl initialize_grid() noexcept {
  trace.calls.emplace_back("grid");
}

std::uint32_t __fastcall destroy_holder(std::uint32_t* holder) noexcept {
  trace.calls.emplace_back("destroy");
  *holder = 0;
  return 1U;
}

void prepare(std::uint8_t selector, std::uint16_t* container) {
  using namespace caocao::native;
  reset_map_resource_load_dependencies();
  trace = {};
  trace.selector = selector;
  trace.container = container;
  auto& hooks = map_resource_load_dependencies();
  hooks.read_selector_44f9a0 = &read_selector;
  hooks.construct_holder_4032b0 = &construct_holder;
  hooks.open_resource_41fb35 = &open_resource;
  hooks.probe_container_40e090 = &probe_container;
  hooks.decode_resource_41fc89 = &decode_resource;
  hooks.close_holder_4192c5 = &close_holder;
  hooks.query_container_47fa40 = &query_container;
  hooks.refresh_display_40bc37 = &refresh_display;
  hooks.initialize_grid_4276f3 = &initialize_grid;
  hooks.destroy_holder_4032d0 = &destroy_holder;
}

void expect_trace(std::size_t count) {
  expect_equal(trace.calls.size(), count);
  expect_equal(trace.calls[0] == "construct", 1);
  expect_equal(trace.calls[1] == "select", 1);
  expect_equal(trace.calls[2] == "open:PMAP.E5", 1);
  expect_equal(trace.calls[3] == "probe", 1);
  expect_equal(trace.calls[4] == "decode", 1);
  expect_equal(trace.calls[5] == "close", 1);
  expect_equal(trace.calls[6] == "query", 1);
  expect_equal(trace.calls[7] == "refresh", 1);
  expect_equal(trace.calls[8] == "grid", 1);
  expect_equal(trace.calls[9] == "destroy", 1);
}

}  // namespace

int main() {
  using namespace caocao::native;
  std::array<std::uint16_t, 2> container{0xCCCCU, 0xDDDDU};

  prepare(0x00U, container.data());
  container[0] = 0xCCCCU;
  load_map_resource_428857();
  expect_trace(10);
  expect_equal(trace.decoded_index, 0U);
  expect_equal(container[0], 0x28U);
  expect_equal(container[1], 0xDDDDU);

  prepare(0x49U, container.data());
  load_map_resource_428857();
  expect_trace(10);
  expect_equal(trace.decoded_index, 0x49U);
  expect_equal(container[0], 0x71U);

  prepare(0x4AU, container.data());
  load_map_resource_428857();
  expect_trace(10);
  expect_equal(trace.decoded_index, 0xFFD8U);
  expect_equal(container[0], 0U);

  prepare(0x78U, container.data());
  load_map_resource_428857();
  expect_trace(10);
  expect_equal(trace.decoded_index, 0U);
  expect_equal(container[0], 0x28U);

  const auto& table = map_resource_selector_table_48b8d0();
  expect_equal(table[0x00], 0x28U);
  expect_equal(table[0x49], 0x71U);
  expect_equal(table[0x78], 0xFFU);
  expect_equal(table[0xFF], 0x00U);
  return 0;
}
