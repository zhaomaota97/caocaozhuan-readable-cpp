#pragma once

#include <caocao/native/exception_handler_cleanup.hpp>
#include <caocao/native/exception_translation.hpp>
#include <caocao/native/ranged_record_lookup.hpp>

#include <cstdint>

namespace caocao::native {

struct ExceptionCatchHandlerDescriptor {
  std::uint32_t flags;
  const void* type_info;
  std::uint32_t object_offset;
  std::uint32_t handler_address;
};

static_assert(sizeof(ExceptionCatchHandlerDescriptor) == 0x10);

struct ExceptionCatchType {
  std::uint32_t flags;
  const void* type_info;
};

struct ExceptionCatchTypeList {
  std::int32_t count;
};

struct ExceptionCatchMetadata {
  std::uint32_t flags;
  std::uint32_t unknown4;
  std::uint32_t unknown8;
  const ExceptionCatchTypeList* catch_types;
};

struct ExceptionCatchChainRecord {
  std::int32_t state_lower;
  std::int32_t state_upper;
  std::int32_t unknown8;
  std::int32_t handler_count;
  const ExceptionCatchHandlerDescriptor* handlers;
};

static_assert(sizeof(ExceptionCatchChainRecord) == 0x14);

using ExceptionCatchSearchTranslationEntry = std::uint32_t(__cdecl*)(
    void*, void*, uintptr_t, uintptr_t, RangedRecordTable*, void*, void*);

struct ExceptionCatchSearchDependencies {
  void (__cdecl* terminate)();
  std::uint32_t (__cdecl* abort_unexpected)();
  std::uint32_t (__cdecl* destruct_exception)(void*);
  std::int32_t (__cdecl* is_readable)(const void*, std::uintptr_t);
  ExceptionHandlerGlobals (__cdecl* handler_globals)();
  RangedRecord* (__cdecl* find_chain)(
      RangedRecordTable*, std::int32_t, std::int32_t, std::int32_t*,
      std::int32_t*);
  void (__cdecl* dispatch_catch)(
      void*, void*, void*, void*, const void*, const void*, const void*,
      const std::int32_t*, std::uint32_t, void*);
  void (__cdecl* dispatch_secondary)(void*, void*, uintptr_t, uintptr_t,
                                     RangedRecordTable*, std::int32_t, void*,
                                     void*);
  ExceptionCatchSearchTranslationEntry translation_entry;
  ExceptionCatchSearchTranslationEntry (__cdecl* translation_entry_provider)();
  std::uint32_t (__cdecl* run_translation)(
      void*, void*, uintptr_t, uintptr_t, RangedRecordTable*, void*, void*);
};

ExceptionCatchSearchDependencies&
exception_catch_search_dependencies() noexcept;
void reset_exception_catch_search_dependencies() noexcept;

// Recover 0x00481DF0. Validate the current frame-chain index, substitute the
// active runtime C++ exception when requested, walk matching chain records,
// compare thrown and catch type names and flags, dispatch the matching catch,
// otherwise destroy an uncaught exception or invoke 0x004820A0.
void __cdecl search_exception_catches(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unwind_data, RangedRecordTable* table,
    std::uint8_t exceptional_flag, void* handler_state, void* unwind_frame);

// Recover 0x004820A0. Optional 0x00480D10 translation precedes a chain walk;
// each matching record dispatches its final descriptor only when that
// descriptor is catch-all (null or empty type name).
void __cdecl search_secondary_exception_catches(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unwind_data, RangedRecordTable* table, std::int32_t frame_index,
    void* handler_state, void* unwind_frame);

}  // namespace caocao::native
