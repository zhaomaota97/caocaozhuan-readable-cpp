#pragma once

#include <cstdint>

namespace caocao::native {

using SmallForwarderMethodEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using SmallForwarderMethod2Entry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx,
    std::uint32_t first, std::uint32_t second) noexcept;
using SmallForwarderMethodBufferEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mode,
    const std::uint32_t* arguments, std::uint32_t byte_count) noexcept;
using SmallForwarderEndDialogEntry = std::uint32_t(__stdcall*)(
    void* window, std::uint32_t result) noexcept;
using SmallForwarderCdecl3Entry = std::uint32_t(__cdecl*)(
    void* object, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using SmallForwarderCdecl2Entry = std::uint32_t(__cdecl*)(
    void* object, std::uint32_t second) noexcept;
using SmallForwarderCdecl2U32Entry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using SmallForwarderCdecl0Entry = std::uint32_t(__cdecl*)() noexcept;
using SmallForwarderDeleteFileEntry = std::uint32_t(__stdcall*)(
    const char* path) noexcept;
using SmallForwarderGetFileSizeEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle) noexcept;
using SmallForwarderReadFileEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle, void* buffer, std::uint32_t bytes,
    std::uint32_t* bytes_read) noexcept;
using SmallForwarderSetFilePointerEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle, std::int32_t distance, std::int32_t* high,
    std::uint32_t method) noexcept;
using SmallForwarderWriteFileEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle, const void* buffer, std::uint32_t bytes,
    std::uint32_t* bytes_written) noexcept;

struct SmallForwarderVariantDependencies {
  SmallForwarderEndDialogEntry end_dialog;
  SmallForwarderMethod2Entry call_forward_slot_1;
  SmallForwarderMethod2Entry call_forward_slot_2;
  SmallForwarderMethod2Entry call_small_forwarder_variant_dependencies_slot_1;
  SmallForwarderMethodBufferEntry call_forward_slot_3;
  SmallForwarderMethodEntry call_forward_slot_4;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_2;
  SmallForwarderDeleteFileEntry delete_file;
  SmallForwarderGetFileSizeEntry get_file_size;
  SmallForwarderReadFileEntry read_file;
  SmallForwarderSetFilePointerEntry set_file_pointer;
  SmallForwarderWriteFileEntry write_file;
  SmallForwarderCdecl3Entry call_small_forwarder_variant_dependencies_slot_3;
  SmallForwarderMethod2Entry call_small_forwarder_variant_dependencies_slot_4;
  SmallForwarderCdecl2Entry call_small_forwarder_variant_dependencies_slot_5;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_6;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_7;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_8;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_9;
  SmallForwarderMethod2Entry call_small_forwarder_variant_dependencies_slot_10;
  SmallForwarderCdecl2U32Entry call_small_forwarder_variant_dependencies_slot_11;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_12;
  SmallForwarderMethodEntry call_small_forwarder_variant_dependencies_slot_13;
  SmallForwarderCdecl0Entry refresh_small_forwarder_variant_dependencies;
  SmallForwarderCdecl0Entry wait_small_forwarder_variant_dependencies;
  SmallForwarderMethod2Entry call_load_fixed_text_pairs;
};

SmallForwarderVariantDependencies&
small_forwarder_variant_dependencies() noexcept;
void reset_small_forwarder_variant_dependencies() noexcept;
std::uint32_t& fixed_forwarder_global() noexcept;

// Native function 0x0040E2F0. End the dialog held at receiver + 4 with 0xFF.
std::uint32_t __fastcall end_dialog_ff(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00472E70. End the dialog held at receiver + 4 with zero.
std::uint32_t __fastcall end_dialog_zero(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00419167. Forward receiver and two stack arguments.
std::uint32_t __fastcall forward_default_read_file(
    void* receiver, void* unused_edx,
    std::uint32_t first, std::uint32_t second) noexcept;

// Native function 0x00419184. Call 0x004191AF with the first argument and
// zero, then call 0x00419102 with the remaining two arguments and preserve
// the second call's return value.
std::uint32_t __fastcall forward_default_read_at(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;

// Native function 0x0041921F. Forward receiver and two stack arguments.
std::uint32_t __fastcall forward_run_slot_5(
    void* receiver, void* unused_edx,
    std::uint32_t first, std::uint32_t second) noexcept;

// Native function 0x0041927D. Forward receiver and two stack arguments.
std::uint32_t __fastcall forward_default_write_file(
    void* receiver, void* unused_edx,
    std::uint32_t first, std::uint32_t second) noexcept;

// Native function 0x0045B910. Forward three stack arguments as a 0xC-byte
// buffer with mode three.
std::uint32_t __fastcall forward_run_slot_6(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;

// Native function 0x00418174. Normalize the sequence reload result to a
// canonical zero-or-one boolean.
std::uint32_t __fastcall forward_run_slot_7(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00418545. Copy one stack argument through sequence mode
// zero, then reload the sequence entries.
void __fastcall forward_run_slot_8(
    void* receiver, void* unused_edx, std::uint32_t first) noexcept;

// Native function 0x00419301. Close the stored handle, then remove the supplied
// path and preserve the file-deletion result in EAX.
std::uint32_t __fastcall remove_file(
    void* receiver, void* unused_edx, const char* path) noexcept;

// Native function 0x004193A5. Read the 32-bit file size for a non-null stored
// handle and map the Win32 failure sentinel to zero.
std::uint32_t __fastcall file_size(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00419102. Read through a non-null stored handle, retrying
// failures while the retry counter is at most five, and return the native
// output count after the first success.
std::uint32_t __fastcall read_file_default_read_file(
    void* receiver, void* unused_edx, void* buffer,
    std::uint32_t bytes) noexcept;

// Native function 0x004191AF. Normalize seek mode zero, one and two, defaulting
// every other mode to zero, then seek a non-null stored handle.
void __fastcall seek_file(
    void* receiver, void* unused_edx, std::int32_t distance,
    std::uint32_t method) noexcept;

// Native function 0x0041923C. Write through a non-null stored handle and map a
// failed WriteFile call to a zero-byte result.
std::uint32_t __fastcall write_file_write_file_at(
    void* receiver, void* unused_edx, const void* buffer,
    std::uint32_t bytes) noexcept;

// Native function 0x0041929A. Seek the stored handle to the requested signed
// offset with mode zero, then write the supplied buffer and return its count.
std::uint32_t __fastcall write_file_at(
    void* receiver, void* unused_edx, std::int32_t distance,
    const void* buffer, std::uint32_t bytes) noexcept;

// Native function 0x0040BED8. Prepend global 0x004B6A68 and forward three
// arguments to 0x0040BEF7.
std::uint32_t __cdecl forward_run_slot_9(
    std::uint32_t first, std::uint32_t second, std::uint32_t third) noexcept;

// Native function 0x0045418F. Forward zero and 0xFF as two stack arguments.
std::uint32_t __fastcall forward_run_slot_10(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00442AE4. Forward receiver + 6 and 0xFF to 0x00435900.
std::uint32_t __fastcall forward_default_refresh_map(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00472E50. Run 0x00472E90, install vtable 0x004871F0 and
// return the original receiver.
void* __fastcall initialize_vtable_default_initialize_object(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x004730D0. Run 0x00472F50, install vtable 0x00487400 and
// return the original receiver.
void* __fastcall initialize_vtable_initialize(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0045E69A. Call the fixed dialog object at 0x004B5E98, then
// the fixed secondary object at 0x004B5EBC through 0x0041C2B0 and preserve the
// complete EAX result.
std::uint32_t __cdecl open_fixed_dialog() noexcept;

// Native function 0x0045B6D0. Replace the low bytes of the receiver and input
// pointer registers with the first two input bytes, forward those complete
// register values to 0x0044268C, and preserve that call's complete EAX result.
std::uint32_t __fastcall forward_packed_pair(
    void* receiver, void* unused_edx, const std::uint8_t* input) noexcept;

// Native function 0x00449ECA. Forward a zero-extended byte +2 plus one and a
// receiver-derived byte +3 with its original high register bytes to 0x0047631D,
// then preserve that call's complete EAX result.
std::uint32_t __fastcall forward_receiver_pair(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00442ABB. Forward receiver +6 and a receiver-derived byte
// +4 with its original high register bytes to 0x00435900, then return the
// result of the receiver's 0x0043FCC9 path.
std::uint32_t __fastcall refresh_forwarded_record(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00433310. Reinitialize the receiver, refresh and wait for
// the startup transition, then return the complete fixed 0x004ABF9C state.
std::uint32_t __fastcall refresh_startup_state(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00433512. Invoke the fixed 0x004B5DF0 receiver with the two
// static strings and stored modes zero and 0x9D, preserving the second result.
std::uint32_t __cdecl load_fixed_text_pairs() noexcept;

}  // namespace caocao::native
