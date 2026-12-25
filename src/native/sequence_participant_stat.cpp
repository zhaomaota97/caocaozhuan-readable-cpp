#include <caocao/native/sequence_participant_stat.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCandidateIndices = 0x0048b350U;

std::array<std::uint32_t, 0x100> candidate_indices_fallback{};

std::array<std::uint32_t, 0x100>& candidate_indices_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 0x100>*>(
        kCandidateIndices);
  }
  return candidate_indices_fallback;
}

}  // namespace

std::array<std::uint32_t, 0x100>&
sequence_candidate_indices() noexcept {
  return candidate_indices_storage();
}

std::uint8_t*
sequence_action_records() noexcept {
  return differential_action_record(0U);
}

std::uint32_t __fastcall calculate_trimmed_participant_stat(
    void* unused_receiver, void* unused_edx) noexcept {
  (void)unused_receiver;
  (void)unused_edx;
  const auto& candidate_indices = candidate_indices_storage();

  std::uint8_t count = 0;
  while (candidate_indices[count] != 0xFFFFU) {
    ++count;
  }

  const std::uint8_t trim = static_cast<std::uint8_t>(count / 4U);
  std::array<std::uint8_t, 0x10> statistics{};
  for (std::uint8_t index = 0; index < count; ++index) {
    const auto record_index = candidate_indices[index];
    statistics[index] =
        sequence_action_records()[
            record_index * 0x48U + 0x2CU];
  }

  for (std::uint8_t outer = 0; outer < count; ++outer) {
    std::uint8_t inner = 0;
    while (inner < static_cast<std::uint8_t>(count - 1U)) {
      if (statistics[inner] < statistics[inner + 1U]) {
        const auto temporary = statistics[inner];
        statistics[inner] = statistics[inner + 1U];
        statistics[inner + 1U] = temporary;
      }
      ++inner;
    }
  }

  std::uint32_t sum = 0;
  std::uint8_t index = trim;
  const auto end = static_cast<std::uint8_t>(count - trim);
  while (index < end) {
    sum += statistics[index];
    ++index;
  }
  return sum / static_cast<std::uint8_t>(count - trim * 2U);
}

}  // namespace caocao::native
