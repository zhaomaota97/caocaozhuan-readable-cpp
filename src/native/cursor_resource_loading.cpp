#include <caocao/native/cursor_resource_loading.hpp>

#include <caocao/native/window_module_state.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCursorTableAddress497ff0 = 0x00497FF0U;

struct CursorResource {
  std::uint16_t identifier;
  bool use_program_instance;
};

constexpr std::array<CursorResource, 24> kCursorResources = {{
    {0x007B, true},  {0x007F, true},  {0x0079, true},  {0x0078, true},
    {0x007A, true},  {0x0075, true},  {0x0076, true},  {0x0074, true},
    {0x0073, true},  {0x0077, true},  {0x007D, true},  {0x007E, true},
    {0x7F00, false}, {0x7F01, false}, {0x7F02, false}, {0x7F03, false},
    {0x7F04, false}, {0x7F82, false}, {0x7F83, false}, {0x7F84, false},
    {0x7F85, false}, {0x7F86, false}, {0x7F88, false}, {0x7F8A, false},
}};

void* __stdcall default_load_cursor(
    void* instance, const void* cursor_name) noexcept {
  const auto entry = get_load_cursor_entry();
  return entry == nullptr ? nullptr : entry(instance, cursor_name);
}

const CursorResourceLoadingDependencies kDefaultDependencies = {
    reinterpret_cast<void**>(kCursorTableAddress497ff0),
    &default_load_cursor,
};

CursorResourceLoadingDependencies dependencies = kDefaultDependencies;

}  // namespace

CursorResourceLoadingDependencies&
cursor_resource_loading_dependencies() noexcept {
  return dependencies;
}

void reset_cursor_resource_loading_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall load_cursor_resources_425c60(
    void*, void*) noexcept {
  auto& access = cursor_resource_loading_dependencies();
  auto* const instance = reinterpret_cast<void*>(program_instance_handle_4b6a60());
  for (std::size_t index = 0; index < kCursorResources.size(); ++index) {
    const auto& resource = kCursorResources[index];
    void* const cursor = access.load_cursor_4863b0(
        resource.use_program_instance ? instance : nullptr,
        reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(resource.identifier)));
    access.cursor_table[index] = cursor;
    if (cursor == nullptr) return 0U;
  }
  return 1U;
}

}  // namespace caocao::native
