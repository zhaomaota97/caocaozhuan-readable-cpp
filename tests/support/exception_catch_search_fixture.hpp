#pragma once

#include <caocao/native/exception_catch_search.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_catch_search_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::string record_kind;
  std::string handler_kind;
  std::string global_kind;
  std::string translation_kind;
  std::uint32_t exceptional = 0U;
  std::uint32_t translation_result = 0U;
  std::uint32_t translation_short_circuit = 0U;
  std::uint32_t metadata_flags = 0U;
  std::uint32_t catch_type_flags = 0U;
  std::uint32_t handler_flags = 0U;
};

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::array<std::string, 12> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    Vector vector{};
    vector.name = fields[0];
    vector.function = fields[1];
    vector.record_kind = fields[2];
    vector.handler_kind = fields[3];
    vector.global_kind = fields[4];
    vector.translation_kind = fields[5];
    vector.exceptional = parse_word(fields[6]);
    vector.translation_result = parse_word(fields[7]);
    vector.translation_short_circuit = parse_word(fields[8]);
    vector.metadata_flags = parse_word(fields[9]);
    vector.catch_type_flags = parse_word(fields[10]);
    vector.handler_flags = parse_word(fields[11]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string trace;
inline std::uint32_t translation_result = 0U;
inline caocao::native::ExceptionHandlerGlobals globals{};

inline void __cdecl terminate() {
  trace += "terminate;";
}

inline std::uint32_t __cdecl abort_unexpected() {
  trace += "abort;";
  return 0U;
}

inline std::uint32_t __cdecl destruct_exception(void*) {
  trace += "destruct;";
  return 0U;
}

inline std::int32_t __cdecl readable(const void*, std::uintptr_t) {
  trace += "read;";
  return 1U;
}

inline caocao::native::ExceptionHandlerGlobals __cdecl handler_globals() {
  return globals;
}

inline void __cdecl dispatch_catch(
    void*, void*, void*, void*, const void*, const void* handler,
    const void* object, const std::int32_t*, std::uint32_t, void*) {
  const auto* descriptor =
      static_cast<const caocao::native::ExceptionCatchHandlerDescriptor*>(
          handler);
  trace += "catch:" + std::to_string(descriptor->handler_address) + ':' +
           (object == nullptr ? "0" : "T") + ';';
}

inline void __cdecl dispatch_secondary(
    void*, void*, uintptr_t, uintptr_t,
    caocao::native::RangedRecordTable*, std::int32_t, void*, void*) {
  trace += "secondary;";
}

inline std::uint32_t __cdecl run_translation(
    void*, void*, uintptr_t, uintptr_t,
    caocao::native::RangedRecordTable*, void*, void*) {
  trace += "translate:" + std::to_string(translation_result) + ';';
  return translation_result;
}

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint8_t, 0x80> record{};
  alignas(16) std::array<std::uint8_t, 0x80> global_record{};
  alignas(16) std::array<std::uint8_t, 0x80> frame{};
  alignas(16) std::array<std::uint8_t, 0x80> metadata{};
  alignas(16) std::array<std::uint8_t, 0x10> catch_list{};
  alignas(16) std::array<std::uint8_t, 0x40> thrown_type{};
  alignas(16) std::array<std::uint8_t, 0x40> other_type{};
  std::array<caocao::native::ExceptionCatchType, 1> catch_types{};
  std::array<caocao::native::ExceptionCatchHandlerDescriptor, 1> handlers{};
  alignas(16) std::array<std::uint8_t, 0x40> table_storage{};
  std::array<caocao::native::ExceptionCatchChainRecord, 2> chain{};
  std::array<std::uint32_t, 4> call_state{};

  auto* table =
      reinterpret_cast<caocao::native::RangedRecordTable*>(table_storage.data());
  table->unknown1 = 4U;
  table->count = 2U;
  table->records = reinterpret_cast<caocao::native::RangedRecord*>(chain.data());
  chain[0].state_lower = -1;
  chain[0].state_upper = 0;
  chain[0].unknown8 = 1;
  chain[0].handler_count = 0;
  chain[0].handlers = nullptr;
  chain[1].state_lower = -1;
  chain[1].state_upper = 1;
  chain[1].unknown8 = 0;
  chain[1].handler_count = 1;
  chain[1].handlers = handlers.data();
  const auto frame_index = 1;
  std::memcpy(frame.data() + 8, &frame_index, sizeof(frame_index));

  std::memcpy(thrown_type.data() + 8, "CTestType", 10);
  std::memcpy(other_type.data() + 8, "COtherType", 11);
  catch_types[0].flags = vector.catch_type_flags;
  catch_types[0].type_info = thrown_type.data();
  std::memcpy(metadata.data(), &vector.metadata_flags,
              sizeof(vector.metadata_flags));
  const std::int32_t catch_count = 1;
  std::memcpy(catch_list.data(), &catch_count, sizeof(catch_count));
  const auto catch_pointer_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(catch_types.data()));
  std::memcpy(catch_list.data() + 4, &catch_pointer_address,
              sizeof(catch_pointer_address));
  const auto catch_list_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(catch_list.data()));
  std::memcpy(metadata.data() + 0x0C, &catch_list_address,
              sizeof(catch_list_address));

  handlers[0].flags = vector.handler_flags;
  handlers[0].type_info =
      vector.handler_kind == "catch_all"
          ? nullptr
          : vector.handler_kind == "mismatch" ? other_type.data()
                                               : thrown_type.data();
  handlers[0].object_offset = 0x20U;
  handlers[0].handler_address = 0x12345678U;

  const auto initialize_record = [&](std::array<std::uint8_t, 0x80>& target,
                                     bool primary) {
    const std::uint32_t code = primary ? 0xE06D7363U : 0x1234U;
    const std::uint32_t parameters = primary ? 3U : 0U;
    const std::uint32_t version = 0x19930520U;
    std::memcpy(target.data(), &code, sizeof(code));
    std::memcpy(target.data() + 0x10, &parameters, sizeof(parameters));
    std::memcpy(target.data() + 0x14, &version, sizeof(version));
    const auto metadata_address = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(metadata.data()));
    std::memcpy(target.data() + 0x1C, &metadata_address,
                sizeof(metadata_address));
  };
  initialize_record(record, vector.record_kind == "primary");
  initialize_record(global_record, true);
  if (vector.global_kind == "primary") {
    const std::uint32_t no_metadata = 0U;
    std::memcpy(record.data() + 0x1C, &no_metadata, sizeof(no_metadata));
  }
  globals = vector.global_kind == "primary"
                ? caocao::native::ExceptionHandlerGlobals{
                      global_record.data(), call_state.data()}
                : caocao::native::ExceptionHandlerGlobals{};

  trace.clear();
  translation_result = vector.translation_result;
  auto& hooks =
      caocao::native::exception_catch_search_dependencies();
  hooks.terminate = &terminate;
  hooks.abort_unexpected = &abort_unexpected;
  hooks.destruct_exception = &destruct_exception;
  hooks.is_readable = &readable;
  hooks.handler_globals = &handler_globals;
  hooks.dispatch_catch = &dispatch_catch;
  hooks.dispatch_secondary = &dispatch_secondary;
  hooks.translation_entry =
      vector.translation_kind == "present" ? &run_translation : nullptr;
  hooks.run_translation = &run_translation;

  if (vector.function == "search") {
    caocao::native::search_exception_catches(
        record.data(), frame.data(), 0x11111111U, 0x22222222U, table,
        static_cast<std::uint8_t>(vector.exceptional), nullptr,
        frame.data());
  } else {
    caocao::native::search_secondary_exception_catches(
        record.data(), frame.data(), 0x11111111U, 0x22222222U, table,
        frame_index, nullptr, frame.data());
  }
  caocao::native::reset_exception_catch_search_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace;
  return output.str();
}

}  // namespace exception_catch_search_test_support
