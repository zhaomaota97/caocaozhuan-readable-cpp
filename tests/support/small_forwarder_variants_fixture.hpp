#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/scene_persistence.hpp>
#include <caocao/native/sequence_candidate_selection.hpp>
#include <caocao/native/sequence_control_flow.hpp>
#include <caocao/native/sequence_object_lifecycle.hpp>
#include <caocao/native/sequence_participant_stat.hpp>
#include <caocao/native/sequence_transition.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/status_flag_helpers.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace small_forwarder_variants_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t argument0;
  std::uint32_t argument1;
  std::uint32_t argument2;
  std::uint32_t callee_result;
  std::uint32_t memory_value;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t attempts = 0;
  const void* object_base = nullptr;
  const void* packed_input_base = nullptr;
  std::uint32_t pointer_array = 0;
  std::uint32_t field_20 = 0;
  std::size_t sequence_read_index = 0;
  std::size_t scan_marker_calls = 0;
  std::size_t scan_state_calls = 0;
  std::array<std::size_t, 4> scan_state_counts{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::uint16_t load_u16(const void* object, std::size_t offset) {
  std::uint16_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7])});
  }
  return vectors;
}

inline void append_method_event(
    const char* method, void* receiver, const char* suffix = ";") {
  const auto raw = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto normalized = raw - static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object_base));
  context().events += "method=";
  context().events += method;
  context().events += ":object=";
  context().events += context().object_base != nullptr &&
                              raw >= static_cast<std::uint32_t>(
                                         reinterpret_cast<std::uintptr_t>(
                                             context().object_base))
                          ? hex32(context().vector->receiver + normalized)
                          : hex32(raw);
  context().events += suffix;
}

inline std::uint32_t __stdcall end_dialog(
    void* window, std::uint32_t result) noexcept {
  context().events += "end-dialog:window=";
  context().events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window)));
  context().events += ":result=";
  context().events += hex32(result);
  context().events += ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_1(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  append_method_event("00419102", receiver,
      (":first=" + hex32(first) + ":second=" + hex32(second) + ";").c_str());
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_2(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  append_method_event("004191af", receiver,
      (":first=" + hex32(first) + ":second=" + hex32(second) + ";").c_str());
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_3(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  append_method_event("0041923c", receiver,
      (":first=" + hex32(first) + ":second=" + hex32(second) + ";").c_str());
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_4(
    void* receiver, void*, std::uint32_t mode,
    const std::uint32_t* arguments, std::uint32_t byte_count) noexcept {
  const auto argument0 = byte_count >= 4U ? arguments[0] : 0U;
  const auto argument1 = byte_count >= 8U ? arguments[1] : 0U;
  const auto argument2 = byte_count >= 12U ? arguments[2] : 0U;
  context().events += "method=00410077:object=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":mode=" + hex32(mode) + ":arguments=" + hex32(argument0) +
      "/" + hex32(argument1) + "/" + hex32(argument2) +
      ":bytes=" + hex32(byte_count) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_5(
    void* receiver, void*) noexcept {
  append_method_event("004100a1", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall control_reload_install_dependencies(
    void*, void*) noexcept {
  context().events += "control=reload;";
  return context().vector->argument0 & 0xffU;
}

inline std::uint32_t __fastcall control_read_install_dependencies(
    void*, void*, std::uint32_t terminal_scan,
    std::int32_t entry_index) noexcept {
  context().events += "control=read:terminal=" + hex32(terminal_scan) +
      ":entry=" + hex32(static_cast<std::uint32_t>(entry_index)) + ";";
  const auto shift = static_cast<unsigned>(
      (context().sequence_read_index++ & 3U) * 8U);
  return (context().vector->argument1 >> shift) & 0xffU;
}

inline std::uint32_t control_state_install_dependencies(const void*) noexcept {
  context().events += "control=state;";
  return (context().vector->argument0 >> 8U) & 0xffU;
}

inline std::uint16_t control_marker_install_dependencies(const void* object) noexcept {
  ++context().scan_marker_calls;
  return load_u16(object, 0x28U);
}

inline std::uint16_t control_record_state_install_dependencies(
    const void* object) noexcept {
  ++context().scan_state_calls;
  const auto value = load_u16(object, 0x30U);
  if (value < context().scan_state_counts.size()) {
    ++context().scan_state_counts[value];
  }
  return value;
}

inline std::uint32_t __cdecl control_refresh_install_dependencies() noexcept {
  context().events += "control=refresh;";
  return 0;
}

inline void control_increment_install_dependencies(void* object) noexcept {
  context().events += "control=increment;";
  auto* const byte = static_cast<std::uint8_t*>(object) + 7U;
  *byte = static_cast<std::uint8_t>(*byte + 1U);
}

inline void control_virtual_0(void*) noexcept {
  context().events += "control=virtual;";
}

inline std::uint32_t __fastcall control_begin_install_dependencies(void*, void*) noexcept {
  context().events += "control=begin;";
  return 0;
}

inline std::uint32_t __fastcall control_commit_install_dependencies(void*, void*) noexcept {
  context().events += "control=commit;";
  return 0;
}

inline std::array<std::uint8_t, 0x100> transition_buffer{};

inline void* __stdcall file_open_create_file(
    const char* path, std::uint32_t access, std::uint32_t share,
    void*, std::uint32_t disposition, std::uint32_t flags, void*) noexcept {
  context().events += "file-open-create:create:path=" + std::string(path) +
      ":access=" + hex32(access) + ":share=" + hex32(share) +
      ":disposition=" + hex32(disposition) + ":flags=" + hex32(flags) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->argument1));
}

inline void* __stdcall file_size_find_first(
    const char* path, caocao::native::NativeFindData* data) noexcept {
  const auto scenario = context().vector->receiver;
  const auto kind = scenario & 0xFFU;
  const auto handle = kind == 1U ? 0xFFFFFFFFU
      : kind == 2U ? 0U : context().vector->argument1;
  const auto high = context().vector->argument2;
  const auto low = context().vector->callee_result;
  data->file_size_high = high;
  data->file_size_low = low;
  context().events += "find-size:first:path=" + std::string(path) +
      ":high=" + hex32(high) + ":low=" + hex32(low) +
      ":result=" + hex32(handle) + ";";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(handle));
}

inline std::int32_t __stdcall file_size_find_close(void* handle) noexcept {
  context().events += "find-size:close:handle=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handle))) + ";";
  return 1;
}

inline std::string hex_bytes(const char* text) noexcept {
  std::string result;
  constexpr char digits[] = "0123456789abcdef";
  while (*text != '\0') {
    const auto value = static_cast<std::uint8_t>(*text++);
    result.push_back(digits[value >> 4U]);
    result.push_back(digits[value & 0x0FU]);
  }
  return result;
}

inline int __cdecl format_native_error(
    char* destination, const char* pattern, const char* message) noexcept {
  const auto length = std::strlen(message);
  std::memcpy(destination, message, length + 1U);
  context().events += "native-error:format:pattern=" + std::string(pattern) +
      ":message=" + std::string(message) + ":result=" + hex32(
          static_cast<std::uint32_t>(length)) + ";";
  return static_cast<int>(length);
}

inline int __stdcall show_native_error_message(
    void* parent, const char* text, const char* caption,
    std::uint32_t flags) noexcept {
  context().events += "native-error:message:parent=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) +
      ":caption=" + hex_bytes(caption) + ":text=" + std::string(text) +
      ":flags=" + hex32(flags) + ";";
  return 1;
}

inline void __cdecl after_native_error() noexcept {
  context().events += "native-error:after;";
}

inline std::uint32_t scene_persistence_hash = 2166136261U;
inline std::uint32_t scene_persistence_reads = 0;
inline std::uint32_t scene_persistence_writes = 0;
inline const std::uint8_t* scene_persistence_base = nullptr;

inline std::uint32_t scene_persistence_mix(
    std::uint32_t hash, std::uint32_t value) noexcept {
  for (int shift = 0; shift < 32; shift += 8) {
    hash ^= (value >> shift) & 0xFFU;
    hash *= 16777619U;
  }
  return hash;
}

inline std::uint32_t scene_persistence_offset(const void* address) noexcept {
  const auto value = reinterpret_cast<std::uintptr_t>(address);
  const auto begin = reinterpret_cast<std::uintptr_t>(scene_persistence_base);
  if (value >= begin && value < begin + 0x4000U) {
    return static_cast<std::uint32_t>(value - begin);
  }
  return 0x4000U;
}

inline std::uint32_t scene_persistence_open(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  const auto success = (context().vector->receiver & 0x100U) != 0U;
  *static_cast<std::uint32_t*>(handle) = success ? 0x1234U : 0U;
  context().events += "scene-persist:open:path=" + std::string(path) +
      ":mode=" + hex32(mode) + ":result=" + hex32(success ? 1U : 0U) + ";";
  return success ? 1U : 0U;
}

inline std::uint32_t scene_persistence_create(
    void* handle, const char* path) noexcept {
  *static_cast<std::uint32_t*>(handle) = 0x5678U;
  context().events += "scene-persist:create:path=" + std::string(path) + ";";
  return 1;
}

inline char* scene_persistence_current_path(const char* path) noexcept {
  context().events += "scene-persist:path=" + std::string(path) + ";";
  static std::string result;
  result = "CUR/" + std::string(path);
  return result.data();
}

inline std::uint32_t scene_persistence_read(
    void*, void* destination, std::uint32_t size) noexcept {
  const auto offset = scene_persistence_offset(destination);
  scene_persistence_hash = scene_persistence_mix(
      scene_persistence_hash, offset);
  scene_persistence_hash = scene_persistence_mix(
      scene_persistence_hash, size);
  ++scene_persistence_reads;
  return context().vector->argument1;
}

inline std::uint32_t scene_persistence_write(
    void*, const void* source, std::uint32_t size) noexcept {
  const auto offset = scene_persistence_offset(source);
  scene_persistence_hash = scene_persistence_mix(
      scene_persistence_hash, offset);
  scene_persistence_hash = scene_persistence_mix(
      scene_persistence_hash, size);
  const auto* const bytes = static_cast<const std::uint8_t*>(source);
  for (std::uint32_t index = 0; index < size; ++index) {
    scene_persistence_hash = scene_persistence_mix(
        scene_persistence_hash, bytes[index]);
  }
  ++scene_persistence_writes;
  return context().vector->argument1;
}

inline std::uint32_t scene_persistence_import(
    void*, const std::int16_t*) noexcept {
  context().events += "scene-persist:import;";
  return context().vector->argument2;
}

inline std::uint32_t scene_persistence_export(
    const void*, std::uint16_t*) noexcept {
  context().events += "scene-persist:export;";
  return context().vector->argument2;
}

inline std::uint32_t scene_persistence_close(void*) noexcept {
  context().events += "scene-persist:close;";
  return 1;
}

inline std::uint32_t scene_persistence_release(void*) noexcept {
  context().events += "scene-persist:release;";
  return 1;
}

inline void transition_event(const std::string& value) {
  context().events += "transition=" + value + ";";
}

inline std::uint32_t transition_open_file(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  *static_cast<std::uint32_t*>(handle) = 0x1234U;
  transition_event("open:path=" + std::string(path) + ":mode=" +
                   hex32(mode));
  return (context().vector->receiver & 0x100U) == 0U ? 1U : 0U;
}

inline std::uint32_t transition_file_size(void*) noexcept {
  transition_event("size:value=" + hex32(context().vector->argument0));
  return context().vector->argument0;
}

inline std::uint32_t transition_swap_retry(std::uint32_t value) noexcept {
  const auto returned = value == 0U
                            ? context().vector->argument2
                            : 0U;
  transition_event("swap:input=" + hex32(value) +
                   ":return=" + hex32(returned));
  return returned;
}

inline std::uint32_t transition_allocate(std::uint32_t size) noexcept {
  const auto succeeds = (context().vector->receiver & 0x200U) == 0U;
  transition_event("allocate:size=" + hex32(size) + ":result=" +
                   (succeeds ? "ok" : "fail"));
  return succeeds
             ? static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(transition_buffer.data()))
             : 0U;
}

inline std::uint32_t transition_read_file(
    void*, std::uint32_t offset, void*, std::uint32_t size) noexcept {
  transition_event("read:offset=" + hex32(offset) + ":size=" +
                   hex32(size) + ":result=" +
                   hex32(context().vector->argument1));
  return context().vector->argument1;
}

inline std::uint32_t transition_close_handle(void*) noexcept {
  transition_event("close");
  return 1;
}

inline std::uint32_t transition_load_sequence(
    std::uint8_t*, const std::uint8_t*) noexcept {
  const auto succeeds = (context().vector->receiver & 0x400U) == 0U;
  transition_event("load:result=" + hex32(succeeds ? 1U : 0U));
  return succeeds ? 1U : 0U;
}

inline std::uint32_t transition_release_handle(void*) noexcept {
  transition_event("release");
  return 1;
}

inline void transition_free_block(std::uint32_t) noexcept {
  transition_event("free");
}

inline void transition_show_error(
    const char* text, const char* filename) noexcept {
  const auto allocation_error =
      static_cast<std::uint8_t>(text[0]) == 0xC4U;
  transition_event(
      allocation_error
          ? "error=allocation"
          : "error=read:path=" + std::string(filename));
}

inline std::uint32_t __fastcall method_install_dependencies_slot_6(
    void* receiver, void*, std::uint32_t argument) noexcept {
  const auto object =
      receiver == caocao::native::fixed_scene_state().data()
          ? 0x00492F90U
          : static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(receiver));
  context().events += "call=004180c1:object=" +
      hex32(object) +
      ":argument=" + hex32(argument) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl sequence_candidate_is_clear(
    std::uint32_t index) noexcept {
  const auto* const record =
      caocao::native::differential_action_record(index);
  return record != nullptr && record[0x2A] == 0U ? 1U : 0U;
}

inline std::uint16_t sequence_candidate_id(
    const std::uint8_t* record) noexcept {
  return caocao::native::record_word_mask_0fff(record);
}

inline void* __cdecl pass_through_candidate_order(
    void* records, std::uint32_t, std::int32_t) noexcept {
  return records;
}

inline void __cdecl sequence_storage_free_install_dependencies(
    std::uint32_t block) noexcept {
  if (context().vector->operation == 0x00417ED2U) {
    transition_event("free");
    return;
  }
  std::string label = hex32(block);
  if (block == context().pointer_array) label = "array";
  if (block == context().field_20) label = "field20";
  context().events += "free-heap:value=" + label + ";";
}

inline void __fastcall sequence_storage_tail_install_dependencies(
    void* object, void*) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object) -
      reinterpret_cast<std::uintptr_t>(context().object_base));
  context().events += "tail-42b510:offset=" + hex32(offset) + ";";
}

inline std::uint32_t __fastcall method_install_dependencies_slot_7(
    void* receiver, void*) noexcept {
  append_method_event("004192c5", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall delete_file(const char* path) noexcept {
  context().events += "delete-file:path=";
  context().events += path;
  context().events += ";";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall get_file_size(std::uint32_t handle) noexcept {
  context().events += "get-file-size:handle=" + hex32(handle) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall read_file(
    std::uint32_t handle, void*, std::uint32_t bytes,
    std::uint32_t* bytes_read) noexcept {
  const auto attempt = context().attempts++;
  context().events += "read-file:handle=" + hex32(handle) +
      ":bytes=" + hex32(bytes) + ":attempt=" + hex32(attempt) + ";";
  const auto success = attempt >= context().vector->argument0;
  if (success) *bytes_read = context().vector->argument2;
  return success ? 1U : 0U;
}

inline std::uint32_t __stdcall set_file_pointer(
    std::uint32_t handle, std::int32_t distance, std::int32_t*,
    std::uint32_t method) noexcept {
  context().events += "set-file-pointer:handle=" + hex32(handle) +
      ":distance=" + hex32(static_cast<std::uint32_t>(distance)) +
      ":method=" + hex32(method) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall write_file(
    std::uint32_t handle, const void*, std::uint32_t bytes,
    std::uint32_t* bytes_written) noexcept {
  *bytes_written = context().vector->argument1;
  context().events += "write-file:handle=" + hex32(handle) +
      ":bytes=" + hex32(bytes) + ":written=" +
      hex32(context().vector->argument1) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl call_small_forwarder_variant_dependencies_slot_3(
    void* object, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  context().events += "call=0040bef7:object=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ":first=" + hex32(first) + ":second=" + hex32(second & 0xFFU) +
      ":third=" + hex32(third & 0xFFU) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_8(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  append_method_event("004541a9", receiver,
      (":first=" + hex32(first) + ":second=" + hex32(second) + ";").c_str());
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl call_small_forwarder_variant_dependencies_slot_5(
    void* object, std::uint32_t second) noexcept {
  const auto raw = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  const auto normalized = raw - static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object_base));
  const auto object_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object_base));
  const auto normalized_second = context().object_base != nullptr &&
              (second & 0xFFFFFF00U) == (object_base & 0xFFFFFF00U)
          ? (context().vector->receiver & 0xFFFFFF00U) | (second & 0xFFU)
          : second;
  context().events += "call=00435900:object=" +
      (context().object_base != nullptr &&
               raw >= static_cast<std::uint32_t>(
                          reinterpret_cast<std::uintptr_t>(
                              context().object_base))
           ? hex32(context().vector->receiver + normalized)
           : hex32(raw)) +
      ":second=" + hex32(normalized_second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_9(void* receiver, void*) noexcept {
  append_method_event("0045bc05", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_10(void* receiver, void*) noexcept {
  append_method_event("0041c2b0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_11(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  const auto packed_receiver = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto packed_input = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().packed_input_base));
  const auto canonical_high = context().vector->receiver & 0xFFFFFF00U;
  const auto normalized_first = (first & 0xFFFFFF00U) ==
              (packed_input & 0xFFFFFF00U)
          ? canonical_high | (first & 0xFFU)
          : first;
  const auto normalized_second = (second & 0xFFFFFF00U) ==
              (packed_receiver & 0xFFFFFF00U)
          ? canonical_high | (second & 0xFFU)
          : second;
  append_method_event("0044268c", receiver,
      (":first=" + hex32(normalized_first) + ":second=" +
       hex32(normalized_second) + ";").c_str());
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl call_small_forwarder_variant_dependencies_slot_11(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto object_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object_base));
  const auto normalized_second = (second & 0xFFFFFF00U) ==
              (object_base & 0xFFFFFF00U)
          ? (context().vector->receiver & 0xFFFFFF00U) | (second & 0xFFU)
          : second;
  context().events += "call=0047631d:first=" + hex32(first) +
      ":second=" + hex32(normalized_second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_12(void* receiver, void*) noexcept {
  append_method_event("0043fcc9", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_13(void* receiver, void*) noexcept {
  append_method_event("0043327a", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl refresh_small_forwarder_variant_dependencies() noexcept {
  context().events += "call=0040bc37;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl wait_small_forwarder_variant_dependencies() noexcept {
  context().events += "call=0040bba8;";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_14(
    void* receiver, void*, std::uint32_t argument,
    std::uint32_t mode) noexcept {
  append_method_event("0045965d", receiver,
      (":argument=" + hex32(argument) + ":mode=" + hex32(mode) + ";").c_str());
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_15(void*, void*) noexcept {
  context().events += "method=00472e90;";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall method_install_dependencies_slot_16(void*, void*) noexcept {
  context().events += "method=00472f50;";
  return context().vector->callee_result;
}

inline void install_dependencies() {
  caocao::native::small_forwarder_variant_dependencies() = {
      &end_dialog,
      &method_install_dependencies_slot_1,
      &method_install_dependencies_slot_2,
      &method_install_dependencies_slot_3,
      &method_install_dependencies_slot_4,
      &method_install_dependencies_slot_5,
      &method_install_dependencies_slot_7,
      &delete_file,
      &get_file_size,
      &read_file,
      &set_file_pointer,
      &write_file,
      &call_small_forwarder_variant_dependencies_slot_3,
      &method_install_dependencies_slot_8,
      &call_small_forwarder_variant_dependencies_slot_5,
      &method_install_dependencies_slot_15,
      &method_install_dependencies_slot_16,
      &method_install_dependencies_slot_9,
      &method_install_dependencies_slot_10,
      &method_install_dependencies_slot_11,
      &call_small_forwarder_variant_dependencies_slot_11,
      &method_install_dependencies_slot_12,
      &method_install_dependencies_slot_13,
      &refresh_small_forwarder_variant_dependencies,
      &wait_small_forwarder_variant_dependencies,
      &method_install_dependencies_slot_14,
  };
  caocao::native::status_flag_helper_dependencies() = {
      &method_install_dependencies_slot_4,
      &method_install_dependencies_slot_6,
  };
  caocao::native::sequence_storage_lifecycle_dependencies() = {
      &sequence_storage_free_install_dependencies,
      &sequence_storage_tail_install_dependencies,
  };
  caocao::native::sequence_control_flow_dependencies() = {
      &control_reload_install_dependencies,
      &control_read_install_dependencies,
      &control_state_install_dependencies,
      &control_marker_install_dependencies,
      &control_record_state_install_dependencies,
      &control_refresh_install_dependencies,
      &control_increment_install_dependencies,
      &control_virtual_0,
      &control_begin_install_dependencies,
      &control_commit_install_dependencies,
  };
  caocao::native::sequence_transition_dependencies() = {
      &transition_open_file,
      &transition_file_size,
      &transition_swap_retry,
      &transition_allocate,
      &transition_read_file,
      &transition_close_handle,
      &transition_load_sequence,
      &transition_release_handle,
      &transition_free_block,
      &transition_show_error,
  };
  auto& file_open = caocao::native::file_open_dependencies();
  file_open.create_file = &file_open_create_file;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.attempts = 0U;
  current.object_base = nullptr;
  current.packed_input_base = nullptr;
  current.pointer_array = 0U;
  current.field_20 = 0U;
  current.sequence_read_index = 0U;
  current.scan_marker_calls = 0U;
  current.scan_state_calls = 0U;
  current.scan_state_counts.fill(0U);
  scene_persistence_hash = 2166136261U;
  scene_persistence_reads = 0;
  scene_persistence_writes = 0;
  scene_persistence_base = nullptr;
  install_dependencies();
  caocao::native::fixed_forwarder_global() = vector.memory_value;
  const auto has_status_state =
      vector.operation == 0x00418194U ||
      vector.operation == 0x004181DDU ||
      vector.operation == 0x00418238U;
  if (has_status_state) {
    caocao::native::write_global_set_status_flag_write_and_restore(
        static_cast<std::uint16_t>(vector.memory_value));
  }
  if (vector.operation == 0x004180C1U) {
    caocao::native::write_global_set_status_flag_write_and_restore(0U);
    caocao::native::global_state()[7] =
        static_cast<std::uint8_t>(vector.argument0 >> 16U);
  }
  if (vector.operation == 0x004182A4U) {
    caocao::native::write_global_set_status_flag_write_and_restore(0U);
    caocao::native::global_state()[7] =
        static_cast<std::uint8_t>(vector.argument0 >> 16U);
    for (std::uint16_t record_index = 0; record_index < 0x80U;
         ++record_index) {
      auto* const record = caocao::native::status_record_object(
          record_index);
      std::fill_n(static_cast<std::uint8_t*>(record), 0x40U, 0U);
    }
    const auto scenario = vector.receiver & 0xffU;
    const auto marker = (vector.receiver & 0x100U) != 0U ? 0x7FFFU : 0x8000U;
    if (scenario == 1U) {
      const std::array<std::uint32_t, 3> entries = {
          vector.argument2, vector.callee_result, vector.memory_value};
      for (const auto entry : entries) {
        const auto record_index = static_cast<std::uint16_t>(entry);
        if (record_index == 0xffffU || record_index >= 0x80U) continue;
        auto* const record = caocao::native::status_record_object(
            record_index);
        store_u32(record, 0x28U, marker);
        store_u32(record, 0x30U, entry >> 16U);
      }
    } else if (scenario == 2U) {
      for (std::uint16_t record_index = 0; record_index < 0x80U;
           ++record_index) {
        auto* const record = caocao::native::status_record_object(
            record_index);
        store_u32(record, 0x28U, marker);
        store_u32(record, 0x30U, vector.receiver >> 16U);
      }
    }
  }
  if (vector.operation == 0x00417ED2U) {
    caocao::native::write_global_set_status_flag_write_and_restore(0U);
    caocao::native::global_state()[7] =
        static_cast<std::uint8_t>(vector.receiver);
    caocao::native::sequence_transition_even_name() = {
        'R', '_', 'x', 'x', '.', 'E', 'E', 'X', 0};
    caocao::native::sequence_transition_odd_name() = {
        'S', '_', 'x', 'x', '.', 'E', 'E', 'X', 0};
  }

  using namespace caocao::native;
  auto* receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.receiver));
  std::array<std::uint32_t, 2> dialog_object{0U, vector.argument0};
  std::uint32_t vtable_object = vector.memory_value;
  std::uint32_t result = 0;
  std::string extra;
  switch (vector.operation) {
    case 0x0040E2F0U:
      result = end_dialog_ff(&dialog_object, nullptr);
      break;
    case 0x00472E70U:
      result = end_dialog_zero(&dialog_object, nullptr);
      break;
    case 0x00419167U:
      result = forward_default_read_file(receiver, nullptr,
                              vector.argument0, vector.argument1);
      break;
    case 0x0041921FU:
      result = forward_run_slot_5(receiver, nullptr,
                              vector.argument0, vector.argument1);
      break;
    case 0x0041927DU:
      result = forward_default_write_file(receiver, nullptr,
                              vector.argument0, vector.argument1);
      break;
    case 0x0045B910U:
      result = forward_run_slot_6(receiver, nullptr, vector.argument0,
                              vector.argument1, vector.argument2);
      break;
    case 0x00418174U:
      result = forward_run_slot_7(receiver, nullptr);
      break;
    case 0x00418194U:
      result = clear_status_flag_and_write(receiver, nullptr);
      break;
    case 0x004181DDU:
      result = set_status_flag_write_and_restore(
          receiver, nullptr, vector.argument0);
      break;
    case 0x00418238U:
      result = pulse_status_mask(
          receiver, nullptr, vector.argument0, vector.argument1);
      break;
    case 0x004180C1U: {
      std::array<std::uint8_t, 0x30> object{};
      store_u32(object.data(), 0x28U,
                (vector.argument0 >> 8U) & 0xffU);
      result = process_sequence_control(object.data(), nullptr);
      break;
    }
    case 0x004182A4U: {
      std::array<std::uint8_t, 0x30> object{};
      store_u32(object.data(), 0x28U,
                (vector.argument0 >> 8U) & 0xffU);
      result = process_sequence_status(object.data(), nullptr);
      break;
    }
    case 0x00417ED2U:
      result = refresh_sequence_record();
      break;
    case 0x004190BBU: {
      caocao::native::NativeFileHandle handle{
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              vector.receiver))};
      const auto filename = "PERSIST-" + hex32(vector.argument0) + ".SAV";
      result = handle.open_or_create_file(filename.c_str());
      extra = " final=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handle.handle)));
      break;
    }
    case 0x00417A54U:
    case 0x00417C84U: {
      std::array<std::uint8_t, 0x4000> object{};
      object.fill(static_cast<std::uint8_t>(vector.memory_value));
      scene_persistence_base = object.data();
      caocao::native::scene_persistence_dependencies() = {
          &scene_persistence_open,
          &scene_persistence_create,
          &scene_persistence_current_path,
          &scene_persistence_read,
          &scene_persistence_write,
          &scene_persistence_import,
          &scene_persistence_export,
          &scene_persistence_close,
          &scene_persistence_release,
      };
      const auto path = "SCENE-" + hex32(vector.argument0) + ".DAT";
      result = vector.operation == 0x00417A54U
          ? caocao::native::load_scene_persistence(
                object.data(), nullptr, path.c_str())
          : caocao::native::save_scene_persistence(
                object.data(), nullptr, path.c_str());
      extra = " reads=" + hex32(scene_persistence_reads) +
          " writes=" + hex32(scene_persistence_writes) +
          " hash=" + hex32(scene_persistence_hash);
      break;
    }
    case 0x00419330U: {
      caocao::native::reset_file_find_dependencies();
      caocao::native::file_find_dependencies() = {
          &file_size_find_first,
          &file_size_find_close,
      };
      const auto path = "SIZE-" + hex32(vector.argument0) + ".BIN";
      result = caocao::native::query_file_size(path.c_str());
      break;
    }
    case 0x00419529U: {
      caocao::native::set_game_window_handle(vector.memory_value);
      caocao::native::native_error_dependencies() = {
          &format_native_error,
          &show_native_error_message,
          &after_native_error,
      };
      const auto message = "ERROR-" + hex32(vector.argument0) + ".MSG";
      caocao::native::show_execution_error(message.c_str());
      break;
    }
    case 0x00418A30U: {
      std::array<std::uint8_t, 0x3D04> object{};
      object.fill(static_cast<std::uint8_t>(vector.memory_value));
      const auto returned = initialize_sequence_storage(
          object.data(), nullptr);
      result = returned == object.data() ? 1U : 0U;
      constexpr std::array<std::size_t, 11> offsets = {
          0x04U, 0x08U, 0x0CU, 0x10U, 0x14U, 0x18U,
          0x1CU, 0x20U, 0x24U, 0x28U, 0x2CU};
      extra = " vtable=" + hex32(load_u32(object.data(), 0U)) +
          " fields=";
      for (std::size_t index = 0; index < offsets.size(); ++index) {
        if (index != 0U) extra += "/";
        extra += hex32(load_u32(object.data(), offsets[index]));
      }
      break;
    }
    case 0x00418B40U: {
      std::array<std::uint8_t, 0x30> object{};
      std::array<std::uint32_t, 2> pointers = {
          vector.argument1, vector.argument2};
      store_u32(object.data(), 0x18U, vector.argument0);
      store_u32(object.data(), 0x1CU,
                static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(pointers.data())));
      store_u32(object.data(), 0x20U, vector.memory_value);
      current.object_base = object.data();
      current.pointer_array = static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(pointers.data()));
      current.field_20 = vector.memory_value;
      destroy_sequence_storage(object.data(), nullptr);
      extra = " vtable=" + hex32(load_u32(object.data(), 0U));
      break;
    }
    case 0x0041856AU: {
      auto* const records = sequence_action_records();
      std::fill_n(records, 0x200U * 0x48U, 0U);
      const std::array<std::uint32_t, 5> excluded = {
          vector.receiver & 0xFFU,
          (vector.receiver >> 8U) & 0xFFU,
          (vector.receiver >> 16U) & 0xFFU,
          (vector.receiver >> 24U) & 0xFFU,
          vector.argument1 & 0xFFU,
      };
      const std::array<std::uint32_t, 5> preferred = {
          vector.argument2 & 0xFFU,
          (vector.argument2 >> 8U) & 0xFFU,
          (vector.argument2 >> 16U) & 0xFFU,
          (vector.argument2 >> 24U) & 0xFFU,
          vector.callee_result & 0xFFU,
      };
      sequence_excluded_candidates() = excluded;
      sequence_preferred_candidates() = preferred;
      sequence_candidate_records().fill(nullptr);
      sequence_candidate_limit() =
          static_cast<std::uint8_t>(vector.argument0);
      const auto period = static_cast<std::uint8_t>(vector.argument0 >> 8U);
      const auto span = static_cast<std::uint8_t>(vector.argument0 >> 16U);
      const auto modifier = static_cast<std::uint8_t>(vector.argument0 >> 24U);
      const auto multiplier = static_cast<std::uint16_t>(vector.memory_value);
      const auto bias = static_cast<std::uint16_t>(vector.memory_value >> 16U);
      for (std::uint32_t record_index = 0; record_index < 0x200U;
           ++record_index) {
        auto* const record = records + record_index * 0x48U;
        const bool eligible = period != 0U && record_index < period &&
            ((record_index + modifier) & 0xFFU) % period < span;
        record[0x2A] = eligible ? 0U : 1U;
        const auto id = static_cast<std::uint16_t>(
            record_index * multiplier + bias);
        record[0] = static_cast<std::uint8_t>(id);
        record[1] = static_cast<std::uint8_t>(id >> 8U);
      }
      sequence_candidate_indices().fill(0xFFFFU);
      sequence_candidate_selection_dependencies() = {
          &sequence_candidate_is_clear,
          &sequence_candidate_id,
          &pass_through_candidate_order,
      };
      result = collect_sequence_candidates(nullptr, nullptr) ? 1U : 0U;
      std::string candidate_values;
      const auto& published = sequence_candidate_indices();
      for (std::size_t candidate_index = 0;
           candidate_index < 16U &&
           published[candidate_index] != 0xFFFFU; ++candidate_index) {
        if (candidate_index != 0U) candidate_values += "/";
        candidate_values += hex32(published[candidate_index]);
      }
      std::string record_values;
      const auto& selected_records = sequence_candidate_records();
      for (std::size_t record_index = 0;
           record_index < 16U &&
           selected_records[record_index] != nullptr; ++record_index) {
        if (record_index != 0U) record_values += "/";
        record_values += hex32(sequence_candidate_id(
            selected_records[record_index]));
      }
      extra = " capacity=" + hex32(sequence_candidate_limit()) +
          " candidates=" + candidate_values + " records=" + record_values;
      break;
    }
    case 0x0041885AU: {
      auto& candidates = sequence_candidate_indices();
      auto* const records = sequence_action_records();
      candidates.fill(0xFFFFU);
      std::fill_n(records, 0x200U * 0x48U, 0U);
      const std::array<std::uint32_t, 4> packed = {
          vector.receiver, vector.argument1,
          vector.argument2, vector.memory_value};
      const auto count = static_cast<std::uint8_t>(vector.argument0);
      for (std::uint8_t index = 0; index < count; ++index) {
        const auto id = static_cast<std::uint8_t>(
            packed[index / 4U] >> ((index % 4U) * 8U));
        candidates[index] = id;
        records[static_cast<std::size_t>(id) * 0x48U + 0x2CU] =
            static_cast<std::uint8_t>(vector.callee_result + index * 0x31U);
      }
      result = calculate_trimmed_participant_stat(nullptr, nullptr);
      break;
    }
    case 0x00418545U:
      forward_run_slot_8(receiver, nullptr, vector.argument0);
      break;
    case 0x00419301U: {
      const auto path = "delete-" + hex32(vector.argument0) + ".tmp";
      result = remove_file(receiver, nullptr, path.c_str());
      break;
    }
    case 0x004193A5U: {
      std::uint32_t handle = vector.memory_value;
      result = file_size(&handle, nullptr);
      break;
    }
    case 0x00419102U: {
      std::uint32_t handle = vector.memory_value;
      std::array<std::uint8_t, 32> buffer{};
      result = read_file_default_read_file(
          &handle, nullptr, buffer.data(), vector.argument1);
      break;
    }
    case 0x004191AFU: {
      std::uint32_t handle = vector.memory_value;
      seek_file(
          &handle, nullptr, static_cast<std::int32_t>(vector.argument0),
          vector.argument1);
      break;
    }
    case 0x0041923CU: {
      std::uint32_t handle = vector.memory_value;
      std::array<std::uint8_t, 32> buffer{};
      result = write_file_write_file_at(
          &handle, nullptr, buffer.data(), vector.argument0);
      break;
    }
    case 0x0041929AU: {
      std::uint32_t handle = vector.memory_value;
      std::array<std::uint8_t, 32> buffer{};
      result = write_file_at(
          &handle, nullptr, static_cast<std::int32_t>(vector.argument0),
          buffer.data(), vector.argument1);
      break;
    }
    case 0x0040BED8U:
      result = forward_run_slot_9(vector.argument0, vector.argument1,
                              vector.argument2);
      break;
    case 0x0045418FU:
      result = forward_run_slot_10(receiver, nullptr);
      break;
    case 0x00442AE4U:
      result = forward_default_refresh_map(receiver, nullptr);
      break;
    case 0x0045E69AU:
      result = open_fixed_dialog();
      break;
    case 0x0045B6D0U: {
      const std::array<std::uint8_t, 2> input{
          static_cast<std::uint8_t>(vector.argument0),
          static_cast<std::uint8_t>(vector.argument1)};
      current.packed_input_base = input.data();
      result = forward_packed_pair(
          receiver, nullptr, input.data());
      break;
    }
    case 0x00449ECAU: {
      std::array<std::uint8_t, 8> object{};
      object.fill(static_cast<std::uint8_t>(vector.memory_value));
      object[2] = static_cast<std::uint8_t>(vector.argument0);
      object[3] = static_cast<std::uint8_t>(vector.argument1);
      current.object_base = object.data();
      result = forward_receiver_pair(object.data(), nullptr);
      break;
    }
    case 0x00442ABBU: {
      std::array<std::uint8_t, 16> object{};
      object.fill(static_cast<std::uint8_t>(vector.memory_value));
      object[4] = static_cast<std::uint8_t>(vector.argument0);
      object[6] = static_cast<std::uint8_t>(vector.argument1);
      object[7] = static_cast<std::uint8_t>(vector.argument2);
      current.object_base = object.data();
      result = refresh_forwarded_record(object.data(), nullptr);
      break;
    }
    case 0x00433310U: {
      std::array<std::uint8_t, 16> object{};
      object.fill(static_cast<std::uint8_t>(vector.memory_value));
      current.object_base = object.data();
      attract_transition_state() = vector.callee_result;
      result = refresh_startup_state(object.data(), nullptr);
      extra = " state=" + hex32(attract_transition_state());
      break;
    }
    case 0x00433512U:
      result = load_fixed_text_pairs();
      break;
    case 0x00472E50U: {
      const auto returned = initialize_vtable_default_initialize_object(&vtable_object, nullptr);
      result = returned == &vtable_object ? 1U : 0U;
      extra = " store=004871f0 memory=" + hex32(vtable_object);
      break;
    }
    case 0x004730D0U: {
      const auto returned = initialize_vtable_initialize(&vtable_object, nullptr);
      result = returned == &vtable_object ? 1U : 0U;
      extra = " store=00487400 memory=" + hex32(vtable_object);
      break;
    }
    default:
      reset_small_forwarder_variant_dependencies();
      caocao::native::reset_status_flag_helper_dependencies();
      caocao::native::reset_sequence_storage_lifecycle_dependencies();
      caocao::native::reset_sequence_candidate_selection_dependencies();
      caocao::native::fixed_forwarder_global() = 0;
      caocao::native::write_global_set_status_flag_write_and_restore(0U);
      return {};
  }

  if (has_status_state) {
    extra += " state=" + hex32(caocao::native::read_global_pulse_status_mask());
  }
  if (vector.operation == 0x004180C1U) {
    extra += " state=" + hex32(caocao::native::read_global_pulse_status_mask());
  }
  if (vector.operation == 0x004182A4U) {
    extra += " state=" + hex32(caocao::native::read_global_pulse_status_mask());
    extra += " scan=" + hex32(static_cast<std::uint32_t>(
        current.scan_marker_calls)) + "/" +
        hex32(static_cast<std::uint32_t>(current.scan_state_calls)) + "/" +
        hex32(static_cast<std::uint32_t>(current.scan_state_counts[0])) +
        "/" + hex32(static_cast<std::uint32_t>(current.scan_state_counts[1])) +
        "/" + hex32(static_cast<std::uint32_t>(current.scan_state_counts[2])) +
        "/" + hex32(static_cast<std::uint32_t>(current.scan_state_counts[3]));
  }
  if (vector.operation == 0x00417ED2U) {
    extra += " names=";
    extra += caocao::native::sequence_transition_even_name().data();
    extra += "/";
    extra += caocao::native::sequence_transition_odd_name().data();
  }
  reset_small_forwarder_variant_dependencies();
  caocao::native::reset_status_flag_helper_dependencies();
  caocao::native::reset_sequence_storage_lifecycle_dependencies();
  caocao::native::reset_sequence_control_flow_dependencies();
  caocao::native::reset_sequence_transition_dependencies();
  caocao::native::reset_file_open_dependencies();
  caocao::native::reset_file_find_dependencies();
  caocao::native::reset_native_error_dependencies();
  caocao::native::set_game_window_handle(0U);
  caocao::native::reset_scene_persistence_dependencies();
  scene_persistence_base = nullptr;
  caocao::native::reset_sequence_candidate_selection_dependencies();
  caocao::native::fixed_forwarder_global() = 0;
  caocao::native::write_global_set_status_flag_write_and_restore(0U);
  caocao::native::attract_transition_state() = 0U;
  return "name=" + vector.name + " result=" + hex32(result) + extra +
         " events=" + current.events;
}

}  // namespace small_forwarder_variants_test_support
