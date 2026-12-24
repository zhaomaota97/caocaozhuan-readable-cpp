#pragma once

#include <caocao/native/configuration_record_loading.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace configuration_record_loading_test_support {

struct Vector {
  std::string name;
  bool unit;
  std::uint32_t trimmed_statistic;
  std::uint8_t class_bias;
  std::uint8_t seed;
  std::uint32_t pattern;
  std::uint32_t abort_position;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoull(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    result.push_back({
        fields[0],
        fields[1] == "unit",
        parse_hex(fields[2]),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        static_cast<std::uint8_t>(parse_hex(fields[4])),
        parse_hex(fields[5]),
        parse_hex(fields[6]),
    });
  }
  return result;
}

inline std::vector<std::uint32_t> selectors_for(bool unit) {
  if (unit) {
    return {2U, 0x26U, 0x26U, 4U, 4U, 0x2BU, 0x3EU, 0x45U,
            7U, 2U, 4U, 4U};
  }
  return {2U, 0x26U, 4U, 4U, 0x2BU, 0x3EU, 0x45U, 7U, 2U, 4U, 4U};
}

inline std::vector<std::uint32_t> generate_reads(const Vector& vector) {
  static constexpr std::array<std::uint32_t, 7> modes{
      0U, 2U, 3U, 4U, 5U, 6U, 0xFFFFU};
  static constexpr std::array<std::uint32_t, 6> kinds{
      0U, 1U, 2U, 3U, 4U, 0xFFU};
  static constexpr std::array<std::uint32_t, 8> trims{
      0U, 1U, 0x32U, 0x33U, 0x34U, 0xFFU, 0xFFFFU, 0x100U};
  static constexpr std::array<std::uint32_t, 5> switches{
      0U, 1U, 2U, 0xFFFFU, 0x100U};

  const auto selectors = selectors_for(vector.unit);
  const auto records = vector.unit ? 0x50U : 0x14U;
  std::vector<std::uint32_t> reads;
  reads.reserve(selectors.size() * records);
  for (std::uint32_t record = 0; record < records; ++record) {
    for (std::size_t position = 0; position < selectors.size(); ++position) {
      const auto selector = selectors[position];
      std::uint32_t value = 0;
      if (selector == 2U) {
        value = vector.pattern == 4U ? 0xFFFFU : 0x100U + record;
      } else if (selector == 0x26U) {
        if (vector.pattern == 1U) {
          value = 0xFFFFU;
        } else if (vector.pattern == 3U) {
          const auto offsets = vector.unit
              ? std::array<std::uint32_t, 3>{0U, 1U, 0xFFFFU}
              : std::array<std::uint32_t, 3>{0U, 2U, 0xFFFFU};
          value = offsets[(record + position) % offsets.size()];
        } else {
          value = 1U + (record % 3U);
        }
      } else if (selector == 4U) {
        value = 0x11000000U + record * 0x101U +
                static_cast<std::uint32_t>(position);
      } else if (selector == 0x2BU) {
        value = vector.pattern == 3U ? kinds[record % kinds.size()]
                                     : record % 6U;
      } else if (selector == 0x3EU) {
        if (vector.pattern == 1U) {
          value = 0xFFFFU;
        } else if (vector.pattern == 3U) {
          value = trims[record % trims.size()];
        } else {
          value = 0x2CU + (record % 0x10U);
        }
      } else if (selector == 0x45U) {
        if (vector.pattern == 1U) {
          value = 0xFFFFU;
        } else if (vector.pattern == 3U) {
          value = switches[record % switches.size()];
        } else {
          value = record % 8U;
        }
      } else if (selector == 7U) {
        if (vector.pattern == 1U) {
          value = 0xFFFFU;
        } else if (vector.pattern == 2U || vector.pattern == 3U) {
          value = modes[record % modes.size()];
        } else {
          value = record % 7U;
        }
      } else {
        value = 0xA000U + record * 0x10U +
                static_cast<std::uint32_t>(position);
      }
      reads.push_back(value);
    }
  }

  if (vector.abort_position != 0xFFFFFFFFU) {
    if (vector.abort_position >= reads.size()) {
      return {};
    }
    const auto selector =
        selectors[vector.abort_position % selectors.size()];
    reads[vector.abort_position] =
        selector == 4U ? 0x80000000U : 0x8000U;
  }
  return reads;
}

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::uint32_t> reads;
  std::vector<std::uint32_t> selected;
  std::vector<std::uint32_t> bases;
  std::vector<std::uint32_t> indices;
  std::size_t read_index = 0;
  std::array<std::uint8_t, 0x80U * 0x40U> records{};
  std::uint8_t class_bias = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __fastcall read_packed(
    void*, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  state.selected.push_back(selector);
  if (state.read_index >= state.reads.size()) return 0x8000U;
  return state.reads[state.read_index++];
}

inline std::uint32_t __fastcall trimmed_statistic(void*, void*) noexcept {
  return context().vector->trimmed_statistic;
}

inline std::uint8_t* __cdecl record_at(std::uint8_t* base,
                                       std::uint32_t index) noexcept {
  auto& state = context();
  state.bases.push_back(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(base)));
  state.indices.push_back(index);
  return state.records.data() + index * 0x40U;
}

inline std::uint32_t __cdecl kind_flags(std::uint8_t kind) noexcept {
  return caocao::native::kind_flag(kind);
}

inline std::uint32_t __cdecl clamped_add(
    std::uint8_t amount, std::uint8_t value,
    std::uint8_t limit) noexcept {
  return caocao::native::saturating_byte_sum(amount, value, limit);
}

inline std::uint8_t __cdecl saturating_subtract(
    std::uint8_t value, std::uint8_t amount) noexcept {
  return caocao::native::byte_saturating_subtract(value, amount);
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t record_hash(
    const std::array<std::uint8_t, 0x80U * 0x40U>& records) {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : records) {
    hash = (hash ^ byte) * 16777619U;
  }
  return hash;
}

inline std::string join_reads(const std::vector<std::uint32_t>& values) {
  std::string result;
  for (const auto value : values) {
    if (!result.empty()) result += ',';
    result += hex32(value);
  }
  return result;
}

inline std::string join_lookups(
    const std::vector<std::uint32_t>& bases,
    const std::vector<std::uint32_t>& indices) {
  std::string result;
  for (std::size_t index = 0; index < indices.size(); ++index) {
    if (!result.empty()) result += ',';
    result += hex32(bases[index]) + ':' + hex32(indices[index]);
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.reads = generate_reads(vector);
  state.selected.clear();
  state.bases.clear();
  state.indices.clear();
  state.read_index = 0;
  state.class_bias = vector.class_bias;
  for (std::size_t index = 0; index < state.records.size(); ++index) {
    state.records[index] = static_cast<std::uint8_t>(
        vector.seed ^ (index * 0x3DU) ^ (index / 0x40U * 0x9BU));
  }
  caocao::native::configuration_record_loading_dependencies() = {
      &read_packed,
      &trimmed_statistic,
      &record_at,
      &kind_flags,
      &clamped_add,
      &saturating_subtract,
      &state.class_bias,
  };
  std::uint32_t stream = 0xC0DEC0DEU;
  const auto result = vector.unit
      ? caocao::native::load_unit_configuration_records(&stream)
      : caocao::native::load_class_configuration_records(&stream);
  caocao::native::reset_configuration_record_loading_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " reads=" + join_reads(state.selected) +
         " lookups=" + join_lookups(state.bases, state.indices) +
         " records=" + hex32(record_hash(state.records));
}

}  // namespace configuration_record_loading_test_support
