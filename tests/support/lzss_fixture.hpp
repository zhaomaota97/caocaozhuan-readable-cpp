#pragma once

#include <caocao/native/lzss.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace lzss_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::string operation;
  std::vector<std::uint8_t> payload;
  std::vector<std::int32_t> chunks;
  std::vector<std::int32_t> arguments;
  std::string path;
  std::uint32_t open_result = 0;
  std::uint32_t output_size = 0;
  std::uint32_t index = 0;
  std::vector<std::uint8_t> dictionary;
};

inline std::vector<std::uint8_t> parse_hex(std::string_view text) {
  if (text == "-") return {};
  if ((text.size() & 1U) != 0U) {
    throw std::runtime_error("odd hex length");
  }
  std::vector<std::uint8_t> bytes;
  bytes.reserve(text.size() / 2U);
  for (std::size_t index = 0; index < text.size(); index += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(std::string(text.substr(index, 2U)), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<std::int32_t> parse_numbers(std::string_view text) {
  if (text == "-") return {};
  std::vector<std::int32_t> numbers;
  std::size_t begin = 0;
  while (begin < text.size()) {
    const auto end = text.find(',', begin);
    const auto size = end == std::string_view::npos
                          ? text.size() - begin
                          : end - begin;
    numbers.push_back(std::stoi(std::string(text.substr(begin, size))));
    if (end == std::string_view::npos) break;
    begin = end + 1U;
  }
  return numbers;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open LZSS vectors");
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::array<std::string, 10> fields;
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) {
        throw std::runtime_error("malformed LZSS vector");
      }
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.payload = parse_hex(fields[2]);
    vector.chunks = parse_numbers(fields[3]);
    vector.arguments = parse_numbers(fields[4]);
    vector.path = fields[5];
    vector.open_result = static_cast<std::uint32_t>(
        std::stoul(fields[6], nullptr, 16));
    vector.output_size = static_cast<std::uint32_t>(
        std::stoul(fields[7], nullptr, 0));
    vector.index = static_cast<std::uint32_t>(
        std::stoul(fields[8], nullptr, 0));
    vector.dictionary = parse_hex(fields[9]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("LZSS vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(
    const std::uint8_t* data, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

namespace detail {

inline const Vector* active_vector = nullptr;
inline std::string events;
inline std::uint32_t file_position = 0;
inline std::size_t chunk_index = 0;

inline bool __fastcall open_resource(
    void*, void*, const char* path, std::int32_t mode) noexcept {
  events += "open:" + std::to_string(mode) + ':' + path + ':' +
            hex8(active_vector->open_result) + '/';
  return active_vector->open_result != 0U;
}

inline std::uint32_t __fastcall read_resource(
    void*, void*, void* buffer, std::uint32_t size) noexcept {
  const auto available = active_vector->payload.size() > file_position
                             ? active_vector->payload.size() - file_position
                             : 0U;
  auto count = static_cast<std::uint32_t>(
      std::min<std::size_t>(available, size));
  if (chunk_index < active_vector->chunks.size()) {
    const auto requested = active_vector->chunks[chunk_index++];
    count = std::min<std::uint32_t>(
        count, static_cast<std::uint32_t>(std::max(requested, 0)));
  }
  if (count != 0U) {
    std::copy_n(active_vector->payload.data() + file_position, count,
                static_cast<std::uint8_t*>(buffer));
  }
  file_position += count;
  events += "read:" + std::to_string(size) + ':' + hex8(count) + '/';
  return count;
}

inline void __fastcall seek_resource(
    void*, void*, std::int32_t offset, std::int32_t origin) noexcept {
  const auto base = origin == 0
                        ? 0U
                        : (origin == 1 ? file_position
                                       : active_vector->payload.size());
  file_position = static_cast<std::uint32_t>(
      static_cast<std::int64_t>(base) + offset);
  events += "seek:" + hex8(static_cast<std::uint32_t>(offset)) + ':' +
            std::to_string(origin) + '/';
}

inline std::uint32_t __cdecl diagnostic(
    std::int32_t level, const char* format, const char* path) noexcept {
  events += "diag:" + std::to_string(level) + ':' + format + ':' + path +
            '/';
  return 0;
}

class Session {
 public:
  explicit Session(const Vector& vector)
      : old_open_(get_lzss_open_entry()),
        old_read_(get_lzss_read_entry()),
        old_seek_(get_lzss_seek_entry()),
        old_read_at_(get_lzss_read_at_entry()),
        old_diagnostic_(get_lzss_diagnostic_entry()) {
    active_vector = &vector;
    events.clear();
    file_position = 0;
    chunk_index = 0;
    reset_lzss_input_state_497af0();
    set_lzss_open_entry(&open_resource);
    set_lzss_read_entry(&read_resource);
    set_lzss_seek_entry(&seek_resource);
    set_lzss_read_at_entry(old_read_at_);
    set_lzss_diagnostic_entry(&diagnostic);
  }

  ~Session() {
    set_lzss_open_entry(old_open_);
    set_lzss_read_entry(old_read_);
    set_lzss_seek_entry(old_seek_);
    set_lzss_read_at_entry(old_read_at_);
    set_lzss_diagnostic_entry(old_diagnostic_);
    active_vector = nullptr;
  }

  Session(const Session&) = delete;
  Session& operator=(const Session&) = delete;

 private:
  LzssOpenEntry old_open_;
  LzssReadEntry old_read_;
  LzssSeekEntry old_seek_;
  LzssReadAtEntry old_read_at_;
  LzssDiagnosticEntry old_diagnostic_;
};

inline std::string state_text() {
  const auto& state = lzss_input_state_497af0();
  return "remaining=" + hex8(state.remaining) +
         " cursor=" + hex8(state.cursor) +
         " bit_count=" + hex8(state.bit_count) +
         " bit_cache=" + hex8(state.bit_cache);
}

inline std::string decode_state_text() {
  const auto& state = lzss_input_state_497af0();
  return "remaining=" + hex8(state.remaining) +
         " bit_count=" + hex8(state.bit_count) +
         " bit_cache=" + hex8(state.bit_cache);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::Session session(vector);
  auto resource = std::array<std::uint8_t, 0x120>{};
  resource.fill(0xCC);
  if (!vector.dictionary.empty()) {
    std::copy(vector.dictionary.begin(), vector.dictionary.end(),
              resource.begin() + 4);
  }

  std::ostringstream output;
  output << "name=" << vector.name;
  if (vector.operation == "fill") {
    const auto calls = vector.arguments.empty() ? 0 : vector.arguments[0];
    output << " results=";
    for (std::int32_t index = 0; index < calls; ++index) {
      if (index != 0) output << ',';
      output << hex8(read_lzss_byte_41f9b0(resource.data()));
    }
    output << ' ' << detail::state_text();
  } else if (vector.operation == "bits") {
    output << " results=";
    for (std::size_t index = 0; index < vector.arguments.size(); ++index) {
      if (index != 0) output << ',';
      const auto value = read_lzss_bits_41fa24(
          resource.data(), vector.arguments[index]);
      output << hex8(static_cast<std::uint32_t>(value));
    }
    output << ' ' << detail::state_text();
  } else if (vector.operation == "code") {
    const auto calls = vector.arguments.empty() ? 0 : vector.arguments[0];
    output << " results=";
    for (std::int32_t index = 0; index < calls; ++index) {
      if (index != 0) output << ',';
      output << hex8(static_cast<std::uint32_t>(
          read_lzss_code_41faba(resource.data())));
    }
    output << ' ' << detail::state_text();
  } else if (vector.operation == "decode") {
    std::vector<std::uint8_t> decoded(vector.output_size, 0xCCU);
    decode_lzss_41fbd7(resource.data(), decoded.data(),
                       static_cast<std::int32_t>(vector.output_size));
    output << " output=" << hex_bytes(decoded.data(), decoded.size())
           << ' ' << detail::state_text();
  } else if (vector.operation == "open35" ||
             vector.operation == "open86") {
    const bool result = vector.operation == "open35"
                            ? read_lzss_resource_41fb35(
                                  resource.data(), vector.path.c_str())
                            : load_lzss_window_41fb86(
                                  resource.data(), vector.path.c_str());
    output << " result=" << hex8(result ? 1U : 0U)
           << " dictionary=" << hex_bytes(resource.data() + 4, 0x100);
  } else if (vector.operation == "decompress" ||
             vector.operation == "decompress_null") {
    std::array<std::uint8_t, 7> decoded{};
    decoded.fill(0xCCU);
    auto* destination = vector.operation == "decompress_null"
                            ? nullptr
                            : decoded.data();
    const auto result = decompress_lzss_resource_41fc89(
        resource.data(), static_cast<std::int32_t>(vector.index), destination);
    output << " result=" << hex8(result)
           << " output=" << hex_bytes(decoded.data(), decoded.size())
           << ' ' << detail::decode_state_text();
  } else if (vector.operation == "wrapper_thiscall") {
    std::array<std::uint8_t, 7> decoded{};
    decoded.fill(0xCCU);
    const auto result = decode_lzss_resource_41c350(
        resource.data(), nullptr, static_cast<std::int32_t>(vector.index),
        decoded.data());
    output << " result=" << hex8(result)
           << " output=" << hex_bytes(decoded.data(), decoded.size())
           << ' ' << detail::decode_state_text();
  } else if (vector.operation == "wrapper_unit" ||
             vector.operation == "wrapper_ui") {
    std::array<std::uint8_t, 7> decoded{};
    decoded.fill(0xCCU);
    if (vector.operation == "wrapper_unit") {
      decode_fixed_unit_resource_40bc1a(vector.index, decoded.data());
    } else {
      decode_fixed_ui_resource_41e6e2(vector.index, decoded.data());
    }
    output << " output=" << hex_bytes(decoded.data(), decoded.size())
           << ' ' << detail::decode_state_text();
  } else {
    throw std::runtime_error("unknown LZSS operation");
  }
  output << " events=" << detail::events;
  return output.str();
}

}  // namespace lzss_test_support
