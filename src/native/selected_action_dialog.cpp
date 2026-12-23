#include <caocao/native/selected_action_dialog.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/dialog_entry.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x0cU;
constexpr std::size_t kTemporaryObjectSize = 0x2048U;

constexpr SelectedActionDialogDependencies kDefaultDependencies = {
    &construct_text_window_run,
    &lookup_action_record,
    &open_dialog_main_slot_4,
    &destroy_window_base,
};

SelectedActionDialogDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

class TemporaryObjectGuard {
 public:
  TemporaryObjectGuard(const SelectedActionDialogDependencies& hooks,
                       void* object) noexcept
      : hooks_(hooks), object_(object) {}

  TemporaryObjectGuard(const TemporaryObjectGuard&) = delete;
  TemporaryObjectGuard& operator=(const TemporaryObjectGuard&) = delete;

  ~TemporaryObjectGuard() {
    hooks_.destroy_temporary(object_, nullptr);
  }

 private:
  const SelectedActionDialogDependencies& hooks_;
  void* object_;
};

}  // namespace

SelectedActionDialogDependencies&
selected_action_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_selected_action_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall open_selected_action_dialog(
    void* receiver, void*, std::int32_t selection) noexcept {
  if (selection < 0) return;

  auto& hooks = dependencies;
  std::array<std::uint8_t, kTemporaryObjectSize> temporary;
  void* const object = temporary.data();
  (void)hooks.construct_temporary(object, nullptr);
  TemporaryObjectGuard guard(hooks, object);
  const auto action = hooks.lookup_action(receiver, nullptr, selection);
  (void)hooks.open_dialog(
      object, nullptr, load_pointer(receiver, kWindowOffset), action);
}

}  // namespace caocao::native
