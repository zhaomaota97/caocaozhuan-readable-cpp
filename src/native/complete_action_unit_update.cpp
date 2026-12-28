#include <caocao/native/complete_action_unit_update.hpp>

#include <caocao/native/action_area_fill.hpp>
#include <caocao/native/action_move_commit.hpp>
#include <caocao/native/action_neighbor_decision.hpp>
#include <caocao/native/action_panel_update_sequence.hpp>
#include <caocao/native/action_path_search.hpp>
#include <caocao/native/action_range_propagation.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_route_restore.hpp>
#include <caocao/native/action_scope_rebuild.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/select_and_run_neighbor_action.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kAlternateRecord = 0x004B313CU;
constexpr std::uintptr_t kActionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kRouteMarker = 0x004B2C1CU;
constexpr std::uintptr_t kSpecialActionFlag = 0x004B420CU;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint8_t kNoResult = 0xFFU;
constexpr std::uint8_t kSpecialAction = 0x39U;

void* __fastcall default_pointer_self(void* object, void*) noexcept {
  return reinterpret_cast<void*>(pointer_self(object));
}

std::uint32_t __fastcall default_mask_is_set(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(object, mask);
}

std::uint8_t __fastcall default_adjusted_score(
    const std::uint32_t* unit) noexcept {
  return action_record_adjusted_score(unit);
}

void __cdecl default_store_identity(std::uint32_t identity) noexcept {
  store_u32_default_store_slot_4(
      reinterpret_cast<void*>(kActionReceiver), identity);
}

const std::uint8_t* __cdecl default_unit_record(
    std::uint32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kUnitRecordBase + index * kUnitRecordStride);
}

const std::uint8_t* __cdecl default_alternate_record() noexcept {
  return reinterpret_cast<const std::uint8_t*>(kAlternateRecord);
}

std::uint8_t __fastcall default_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_read_status(
    const void* record, void*) noexcept {
  return field_u8_default_unit_status(record);
}

void __fastcall default_store_status(
    void* object, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven(object, value);
}

std::uint32_t __fastcall default_test_status_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(object), mask);
}

std::uint32_t __fastcall default_is_friendly(
    const void* unit, void*) noexcept {
  return record_byte_04_is_below_23(
             static_cast<const std::uint8_t*>(unit))
             ? 1U
             : 0U;
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

std::uint16_t* __cdecl default_copy_word(
    const void* record, std::uint16_t* output) noexcept {
  return copy_word(record, output);
}

void __fastcall default_rebuild_scope(
    void* unit, void*, std::uint32_t ignored_stack_word) noexcept {
  rebuild_action_scope(unit, nullptr, ignored_stack_word);
}

void __fastcall default_restore_route(
    void* unit, void*, std::uint8_t budget) noexcept {
  restore_action_route(unit, nullptr, budget);
}

void __fastcall default_commit_move(void* unit, void*) noexcept {
  commit_selected_action_route(unit, nullptr);
}

std::uint32_t __fastcall default_neighbor_decision(
    void* unit, void*) noexcept {
  return target_neighbor_decision(unit, nullptr);
}

void __fastcall default_select_neighbor(void* unit, void*) noexcept {
  select_and_run_neighbor_action(unit, nullptr);
}

void __fastcall default_update_panel(
    void* unit, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  update_action_panel_run(unit, nullptr, mode, unit_index, selected_index);
}

void __fastcall default_start_field(
    FieldActionState* state, void*, std::uint8_t action) noexcept {
  start_field_action(state, nullptr, action);
}

void __fastcall default_set_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  set_byte_bits(object, bits);
}

void __cdecl default_clear_route_marker() noexcept {
  *reinterpret_cast<std::uint32_t*>(kRouteMarker) = 0U;
}

void __cdecl default_mark_special_action() noexcept {
  *reinterpret_cast<std::uint32_t*>(kSpecialActionFlag) = 1U;
}

constexpr CompleteActionUnitDependencies kDefaultDependencies = {
    &default_pointer_self,
    &default_mask_is_set,
    &default_adjusted_score,
    &default_store_identity,
    &default_unit_record,
    &default_alternate_record,
    &default_configuration,
    &default_read_status,
    &default_store_status,
    &default_test_status_mask,
    &default_is_friendly,
    &default_coordinates,
    &copy_record_prefix,
    &default_copy_word,
    &default_rebuild_scope,
    &action_fill_block_area,
    &propagate_action_range,
    &action_search_path,
    &default_restore_route,
    &default_commit_move,
    &default_neighbor_decision,
    &default_select_neighbor,
    &default_update_panel,
    &default_start_field,
    &default_set_bits,
    &default_clear_route_marker,
    &default_mark_special_action,
    &action_range_selection_state,
};

CompleteActionUnitDependencies dependencies = kDefaultDependencies;

void copy_action_pair(
    CompleteActionUnitDependencies& hooks,
    std::uint8_t* destination,
    const std::uint8_t* source) noexcept {
  (void)hooks.copy_pair(destination, source);
}

void post_route_action(
    CompleteActionUnitDependencies& hooks, void* unit) noexcept {
  auto& state = hooks.selection_state();
  if (readable_runtime_trace_enabled()) {
    const auto* const bytes = static_cast<const std::uint8_t*>(unit);
    std::fprintf(stderr,
        "complete-action post-route unit=%u status=%u flags=%u chosen=%u\n",
        static_cast<unsigned int>(bytes[4]),
        static_cast<unsigned int>(hooks.read_status(unit, nullptr)),
        static_cast<unsigned int>(bytes[13]),
        static_cast<unsigned int>(state.chosen_action));
  }
  hooks.commit_move(unit, nullptr);
  (void)hooks.neighbor_decision(unit, nullptr);

  if (hooks.mask_is_set(unit, nullptr, 0x80U) == 0U &&
      hooks.read_status(unit, nullptr) != 4U) {
    const auto chosen = state.chosen_action;
    if (chosen == kNoResult) {
      hooks.select_neighbor_action(unit, nullptr);
    } else {
      hooks.update_panel(
          unit, nullptr, 2U, state.matched_candidate, chosen);
      hooks.start_field(
          reinterpret_cast<FieldActionState*>(unit), nullptr, chosen);
      if (chosen == kSpecialAction) hooks.mark_special_action();
    }
  }

  if (hooks.mask_is_set(unit, nullptr, 0x80U) == 0U &&
      hooks.mask_is_set(unit, nullptr, 4U) != 0U) {
    hooks.set_bits(unit, nullptr, 2U);
  }
}

}  // namespace

CompleteActionUnitDependencies& complete_action_unit_dependencies() noexcept {
  return dependencies;
}

void reset_complete_action_unit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall complete_action_unit_update(void* unit, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  auto& state = hooks.selection_state();
  std::array<std::uint8_t, 4> coordinate{};
  std::uint8_t completion_result = kNoResult;
  const auto trace = readable_runtime_trace_enabled();
  if (trace) {
    std::fprintf(stderr,
        "complete-action begin unit=%u status=%u flags=%u config=%u "
        "action_state=%u coordinates=%u,%u\n",
        static_cast<unsigned int>(bytes[4]),
        static_cast<unsigned int>(hooks.read_status(unit, nullptr)),
        static_cast<unsigned int>(bytes[13]),
        static_cast<unsigned int>(hooks.configuration(unit, nullptr)),
        static_cast<unsigned int>(bytes[11]),
        static_cast<unsigned int>(bytes[6]), static_cast<unsigned int>(bytes[7]));
  }

  const auto score = hooks.mask_is_set(unit, nullptr, 0x80U) != 0U
                         ? std::uint8_t{0x64U}
                         : hooks.adjusted_score(
                               static_cast<const std::uint32_t*>(unit));
  (void)hooks.pointer_self(coordinate.data(), nullptr);
  state.boundary_coordinate[0] = kNoResult;
  hooks.clear_route_marker();
  hooks.store_identity(*reinterpret_cast<const std::uint32_t*>(unit));

  const auto initial_index = bytes[8];
  if (initial_index != kNoResult &&
      hooks.configuration(hooks.unit_record(bytes[8]), nullptr) != 2U) {
    bytes[8] = kNoResult;
    hooks.store_status(unit, nullptr, 1U);
  }

  if (hooks.configuration(unit, nullptr) != 2U) {
    if (trace) std::fprintf(stderr, "complete-action return-config\n");
    return;
  }
  if (hooks.mask_is_set(unit, nullptr, 2U) != 0U) {
    if (trace) std::fprintf(stderr, "complete-action return-candidate\n");
    return;
  }
  if (hooks.test_status_mask(unit, nullptr, 8U) != 0U) {
    if (trace) std::fprintf(stderr, "complete-action return-status-mask\n");
    return;
  }

  hooks.rebuild_scope(unit, nullptr, kNoResult);

  if ((state.action_scope_flag & 1U) != 0U &&
      hooks.mask_is_set(unit, nullptr, 0x80U) == 0U && bytes[4] != 0x23U) {
    const std::uint8_t* source = nullptr;
    if (hooks.is_friendly(unit, nullptr) != 0U) {
      source = hooks.coordinates(hooks.unit_record(0U), nullptr);
    } else {
      const auto* const alternate = hooks.alternate_record();
      if (hooks.configuration(alternate, nullptr) != 2U) {
        coordinate[0] = kNoResult;
      } else {
        source = hooks.coordinates(alternate, nullptr);
      }
    }
    if (source != nullptr) copy_action_pair(hooks, coordinate.data(), source);

    if (coordinate[0] == kNoResult) {
      hooks.restore_route(unit, nullptr, score);
    } else {
      hooks.fill_area(coordinate.data(), 10, bytes[4]);
      completion_result = hooks.propagate_range(
          unit, nullptr, coordinate.data(), kNoResult, 2U, bytes[6], bytes[7],
          1);
      if (completion_result == 1U) {
        (void)hooks.search_path(
            unit, nullptr, coordinate.data(), bytes + 6, score, 1U);
        (void)hooks.propagate_range(
            unit, nullptr, bytes + 6, score, 4U, kNoResult, kNoResult, 1);
      } else {
        completion_result = hooks.propagate_range(
            unit, nullptr, coordinate.data(), kNoResult, 2U, bytes[6],
            bytes[7], 0);
        if (completion_result == kNoResult) {
          hooks.restore_route(unit, nullptr, score);
        } else {
          (void)hooks.search_path(
              unit, nullptr, coordinate.data(), bytes + 6, score, 1U);
          (void)hooks.propagate_range(
              unit, nullptr, bytes + 6, score, 4U, kNoResult, kNoResult, 1);
        }
      }
    }
    post_route_action(hooks, unit);
    return;
  }

  const auto status = hooks.read_status(unit, nullptr);
  if (status > 4U) {
    post_route_action(hooks, unit);
    return;
  }

  if (status == 0U || status == 4U) {
    if (bytes[8] == kNoResult) {
      copy_action_pair(hooks, coordinate.data(), bytes + 9);
    } else {
      const auto* const selected = hooks.unit_record(bytes[8]);
      copy_action_pair(
          hooks, coordinate.data(), hooks.coordinates(selected, nullptr));
      if (hooks.read_status(selected, nullptr) == 0U ||
          hooks.read_status(selected, nullptr) == 4U) {
        std::uint16_t boundary_word = 0U;
        (void)hooks.copy_word(selected, &boundary_word);
        copy_action_pair(
            hooks, state.boundary_coordinate.data(),
            reinterpret_cast<const std::uint8_t*>(&boundary_word));
      }
    }

    if (hooks.mask_is_set(unit, nullptr, 0x80U) == 0U) {
      completion_result = hooks.propagate_range(
          unit, nullptr, bytes + 6, score, 8U, kNoResult, kNoResult, 1);
      if (bytes[8] == kNoResult || completion_result != bytes[8]) {
        hooks.fill_area(coordinate.data(), 10, bytes[4]);
        completion_result = hooks.propagate_range(
            unit, nullptr, coordinate.data(), kNoResult, 2U, bytes[6],
            bytes[7], 1);
        if (completion_result == 1U) {
          (void)hooks.search_path(
              unit, nullptr, coordinate.data(), bytes + 6, score, 1U);
          (void)hooks.propagate_range(
              unit, nullptr, bytes + 6, score, 4U, kNoResult, kNoResult, 1);
        } else {
          completion_result = hooks.propagate_range(
              unit, nullptr, coordinate.data(), kNoResult, 2U, bytes[6],
              bytes[7], 0);
          if (completion_result == kNoResult) {
            hooks.restore_route(unit, nullptr, score);
          } else {
            (void)hooks.search_path(
                unit, nullptr, coordinate.data(), bytes + 6, score, 1U);
            (void)hooks.propagate_range(
                unit, nullptr, bytes + 6, score, 4U, kNoResult, kNoResult, 1);
          }
        }
      } else {
        hooks.fill_area(coordinate.data(), 0x14, bytes[4]);
        (void)hooks.propagate_range(
            unit, nullptr, bytes + 6, score, 4U, kNoResult, kNoResult, 1);
      }
    } else {
      completion_result = hooks.propagate_range(
          unit, nullptr, bytes + 6, kNoResult, 2U, coordinate[0], coordinate[1],
          1);
      if (completion_result == 1U) {
        copy_action_pair(hooks, state.selected_coordinate.data(), coordinate.data());
      } else {
        completion_result = hooks.propagate_range(
            unit, nullptr, coordinate.data(), kNoResult, 2U, bytes[6], bytes[7],
            0);
        if (completion_result == 0U) {
          copy_action_pair(hooks, state.selected_coordinate.data(), bytes + 6);
          copy_action_pair(hooks, bytes + 9, bytes + 6);
        } else {
          copy_action_pair(
              hooks, state.selected_coordinate.data(), coordinate.data());
        }
      }
    }
  } else if (status == 1U) {
    hooks.restore_route(unit, nullptr, score);
  } else if (status == 2U) {
    (void)hooks.propagate_range(
        unit, nullptr, bytes + 6, 0U, 4U, kNoResult, kNoResult, 1);
    copy_action_pair(hooks, state.selected_coordinate.data(), bytes + 6);
  } else {
    completion_result = hooks.propagate_range(
        unit, nullptr, bytes + 6, score, 8U, kNoResult, kNoResult, 1);
    if (completion_result == kNoResult) {
      copy_action_pair(hooks, state.selected_coordinate.data(), bytes + 6);
    } else {
      (void)hooks.propagate_range(
          unit, nullptr, bytes + 6, score, 4U, kNoResult, kNoResult, 1);
    }
  }

  post_route_action(hooks, unit);
}

}  // namespace caocao::native
