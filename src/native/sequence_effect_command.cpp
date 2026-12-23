#include <caocao/native/sequence_effect_command.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kEffectReceiver = 0x004B3C80U;
constexpr std::uintptr_t kCommandModeZero = 0x0044620BU;
constexpr std::uintptr_t kCommandModeOne = 0x0044620BU;
constexpr std::uintptr_t kCommandModeTwo = 0x00446613U;
constexpr std::uintptr_t kCommandModeThree = 0x004469EBU;
constexpr std::uintptr_t kCommandModeFour = 0x00446DB6U;
constexpr std::uintptr_t kClearModeZero = 0x0044711FU;
constexpr std::uintptr_t kClearModeOne = 0x004475BEU;
constexpr std::uintptr_t kClearModeTwo = 0x00448004U;
constexpr std::uintptr_t kEffectResourceContainer = 0x004AE4C8U;
constexpr std::uintptr_t kAttackResourceName = 0x0048BBC0U;

void* __fastcall default_initialize_resource_state(
    void* state, void*) noexcept {
  return clear_first_u32_and_return(state);
}

std::uint8_t __fastcall default_action_icon(
    const std::uint32_t* record, void*,
    std::uint32_t ignored) noexcept {
  return record_action_icon(record, nullptr, ignored);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      container, offset, first_index, count);
}

std::uint32_t __cdecl default_decode_resource(
    void* resource, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource(resource, index, output);
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* resource) noexcept {
  return close_owned_handle(resource);
}

void __cdecl default_reverse_rows(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept {
  reverse_dialog_rows(width, rows, source, destination);
}

void __cdecl default_magnify(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  magnify_blend_palette_bitmap(pixels, output, width, height);
}

std::uint32_t __fastcall default_release_resource_state(
    std::uint32_t* state) noexcept {
  return release_owned_handle(state);
}

void __fastcall default_reset_effect_target(
    void* receiver, void*, void* target) noexcept {
  reset_sequence_effect_target(receiver, nullptr, target);
}

void __fastcall default_command_mode_zero(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  using RawEntry = void(__thiscall*)(
      void*, void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(kCommandModeZero))(
      receiver, first, second, value, 0U);
}

void __fastcall default_command_mode_one(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  using RawEntry = void(__thiscall*)(
      void*, void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(kCommandModeOne))(
      receiver, first, second, value, 1U);
}

template <std::uintptr_t Address>
void __fastcall default_command_value_mode(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  using RawEntry = void(__thiscall*)(
      void*, void*, void*, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(Address))(
      receiver, first, second, value);
}

template <std::uintptr_t Address>
void __fastcall default_clear_value_mode(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  using RawEntry = void(__thiscall*)(
      void*, void*, void*, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(Address))(
      receiver, first, second, value);
}

void __fastcall default_clear_pair_mode(
    void* receiver, void*, void* first, void* second) noexcept {
  using RawEntry = void(__thiscall*)(void*, void*, void*);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(kClearModeTwo))(
      receiver, first, second);
}

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value(
      command_stream, unused_edx, selector);
}

void __fastcall default_apply_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  apply_sequence_effect_command(
      receiver, nullptr, side, static_cast<std::uint8_t>(action), value);
}

void __fastcall default_apply_clear_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  apply_sequence_effect_clear_command(
      receiver, nullptr, side, static_cast<std::uint8_t>(action), value);
}

constexpr SequenceEffectCommandDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_apply_command,
    &default_apply_clear_command,
};

SequenceEffectCommandDependencies dependencies = kDefaultDependencies;

constexpr SequenceEffectMutationDependencies kDefaultMutationDependencies = {
    &default_reset_effect_target,
    &default_command_mode_zero,
    &default_command_mode_one,
    &default_command_value_mode<kCommandModeTwo>,
    &default_command_value_mode<kCommandModeThree>,
    &default_command_value_mode<kCommandModeFour>,
    &default_clear_value_mode<kClearModeZero>,
    &default_clear_value_mode<kClearModeOne>,
    &default_clear_pair_mode,
};

const SequenceEffectTargetResetDependencies
    kDefaultTargetResetDependencies = {
        &default_initialize_resource_state,
        &default_action_icon,
        &default_open_resource,
        &default_container,
        &default_decode_resource,
        &default_close_resource,
        &default_reverse_rows,
        &default_magnify,
        &default_release_resource_state,
        reinterpret_cast<void*>(kEffectResourceContainer),
        reinterpret_cast<const char*>(kAttackResourceName),
};

SequenceEffectMutationDependencies mutation_dependencies =
    kDefaultMutationDependencies;
SequenceEffectTargetResetDependencies target_reset_dependencies =
    kDefaultTargetResetDependencies;

struct EffectTargets {
  void* first;
  void* second;
};

EffectTargets effect_targets(void* receiver, std::uint32_t side) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  void* const base = bytes + 4;
  void* const opposite = bytes + 4 + 0x2CU;
  return side != 0U
      ? EffectTargets{opposite, base}
      : EffectTargets{base, opposite};
}

template <typename Apply>
std::uint32_t dispatch_effect_command(
    void* command_stream, std::uint32_t action_selector,
    Apply&& apply) noexcept {
  auto& hooks = sequence_effect_command_dependencies();
  const auto side = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(side) == 0x8000U) return 5U;

  const auto action =
      hooks.read_selector(command_stream, nullptr, action_selector);
  if (static_cast<std::uint16_t>(action) == 0x8000U) return 5U;

  const auto value = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;

  apply(reinterpret_cast<void*>(kEffectReceiver), nullptr,
        static_cast<std::uint16_t>(side),
        static_cast<std::uint8_t>(action),
        static_cast<std::uint16_t>(value));
  return 1U;
}

}  // namespace

SequenceEffectCommandDependencies&
sequence_effect_command_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_effect_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

SequenceEffectMutationDependencies&
sequence_effect_mutation_dependencies() noexcept {
  return mutation_dependencies;
}

void reset_sequence_effect_mutation_dependencies() noexcept {
  mutation_dependencies = kDefaultMutationDependencies;
}

SequenceEffectTargetResetDependencies&
sequence_effect_target_reset_dependencies() noexcept {
  return target_reset_dependencies;
}

void reset_sequence_effect_target_reset_dependencies() noexcept {
  target_reset_dependencies = kDefaultTargetResetDependencies;
}

void __fastcall reset_sequence_effect_target(
    void* unused_receiver, void*, void* target) noexcept {
  (void)unused_receiver;
  auto& hooks = sequence_effect_target_reset_dependencies();
  auto* const target_bytes = static_cast<std::uint8_t*>(target);

  const auto* const action_record_pointer =
      reinterpret_cast<const void* const*>(target_bytes + 4U);
  const auto* const action_record = reinterpret_cast<const std::uint32_t*>(
      *action_record_pointer);
  const auto action_icon = hooks.action_icon(
      action_record, nullptr, target_bytes[0x0DU]);

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  (void)hooks.open_resource(
      &resource, nullptr, hooks.resource_name);
  auto* const decoded = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.container(
          hooks.resource_container, nullptr, 0x37800U, 0U, 4U)));
  (void)hooks.decode_resource(
      &resource, static_cast<std::int32_t>(action_icon), decoded);
  (void)hooks.close_resource(
      reinterpret_cast<std::uint32_t*>(&resource));

  const auto allocated = hooks.container(
      hooks.resource_container, nullptr, 0U, 0U, 4U);
  const auto source_frames = hooks.container(
      hooks.resource_container, nullptr, 0x3F800U, 0U, 4U);
  auto reversed_frame = hooks.container(
      hooks.resource_container, nullptr, 0x43800U, 0U, 4U);

  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    const auto source = source_frames + frame * 0x1000U;
    if (target_bytes[0x0EU] == 1U) {
      hooks.reverse_rows(
          0x40U, 0x40, static_cast<std::uintptr_t>(source),
          static_cast<std::uintptr_t>(reversed_frame));
    } else {
      reversed_frame = source;
    }
    hooks.magnify(
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(reversed_frame)),
        reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
            allocated + frame * 0x4000U)),
        0x40U, 0x40U);
  }

  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_command(
    void* receiver, void*, std::uint32_t side,
    std::uint8_t action, std::uint32_t value) noexcept {
  const auto targets = effect_targets(receiver, side);
  auto& hooks = sequence_effect_mutation_dependencies();
  hooks.reset_target(receiver, nullptr, targets.first);
  switch (action) {
    case 0U:
      hooks.command_mode_zero(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 1U:
      hooks.command_mode_one(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 2U:
      hooks.command_mode_two(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 3U:
      hooks.command_mode_three(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 4U:
      hooks.command_mode_four(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    default:
      break;
  }
}

void __fastcall apply_sequence_effect_clear_command(
    void* receiver, void*, std::uint32_t side,
    std::uint8_t action, std::uint32_t value) noexcept {
  const auto targets = effect_targets(receiver, side);
  auto& hooks = sequence_effect_mutation_dependencies();
  switch (action) {
    case 0U:
      hooks.reset_target(receiver, nullptr, targets.first);
      hooks.clear_mode_zero(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 1U:
      hooks.reset_target(receiver, nullptr, targets.first);
      hooks.clear_mode_one(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 2U:
      hooks.clear_mode_two(
          receiver, nullptr, targets.first, targets.second);
      break;
    default:
      break;
  }
}

std::uint32_t __cdecl dispatch_sequence_effect_command(
    void* command_stream) noexcept {
  return dispatch_effect_command(
      command_stream, 0x4DU,
      sequence_effect_command_dependencies().apply_command);
}

std::uint32_t __cdecl dispatch_sequence_effect_clear_command(
    void* command_stream) noexcept {
  return dispatch_effect_command(
      command_stream, 0x4EU,
      sequence_effect_command_dependencies().apply_clear_command);
}

}  // namespace caocao::native
