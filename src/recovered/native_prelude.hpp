#pragma once

#include <windows.h>
#include <commctrl.h>
#include <mmsystem.h>
#include <shellapi.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <intrin.h>

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u24 = std::uint32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using byte = u8;
using uint = unsigned int;
using ushort = unsigned short;
using ulong = unsigned long;
using longlong = long long;
using ulonglong = unsigned long long;
using float10 = long double;
using code = void;
using NativeFunction = void (*)(void);

struct CAtlWinModule;
struct CPane;
struct CCommandManager;
struct CMiniDockFrameWnd;
struct CRichEditView;
struct CCmdUI;
struct _ATL_WIN_MODULE70;

inline thread_local void* ExceptionList = nullptr;
inline thread_local u32 GhidraUnresolvedStackWord = 0;
inline void* GhidraImageBase = reinterpret_cast<void *>(std::uintptr_t{0x00400000u});
inline constexpr std::uintptr_t GhidraPreferredImageBase = 0x00400000u;
inline HMODULE GhidraNativeResourceModule = nullptr;
inline bool GhidraTraceEnabled = false;

inline void GhidraSetNativeTrace(bool enabled)
{
    GhidraTraceEnabled = enabled;
}

inline void GhidraTrace(u32 address)
{
    if (GhidraTraceEnabled) {
        std::fprintf(stderr, "native-trace %08lx\n",
                     static_cast<unsigned long>(address));
        std::fflush(stderr);
    }
}

inline void GhidraTraceMessage(HWND window, UINT message,
                               WPARAM wparam, LPARAM lparam)
{
    if (GhidraTraceEnabled) {
        std::fprintf(stderr,
                     "native-message hwnd=%p message=%04lx wparam=%08lx lparam=%08lx\n",
                     static_cast<void *>(window),
                     static_cast<unsigned long>(message),
                     static_cast<unsigned long>(wparam),
                     static_cast<unsigned long>(lparam));
        std::fflush(stderr);
    }
}

inline void GhidraTraceCString(const char *label, const void *value)
{
    const auto *bytes = static_cast<const unsigned char *>(value);
    std::fprintf(stderr, "native-string %s pointer=%p bytes=", label, value);
    if (bytes != nullptr) {
        for (std::size_t index = 0; index < 96 && bytes[index] != 0; ++index) {
            std::fprintf(stderr, "%02x", static_cast<unsigned>(bytes[index]));
        }
    }
    std::fputc('\n', stderr);
    std::fflush(stderr);
}

inline int GhidraMessageBoxA(HWND window, LPCSTR text,
                             LPCSTR caption, UINT type)
{
    if (GhidraTraceEnabled) {
        auto caller = _ReturnAddress();
        std::fprintf(stderr, "native-messagebox caller=%p window=%p text=%p caption=%p type=%08x\n",
                     caller, static_cast<void *>(window),
                     static_cast<const void *>(text),
                     static_cast<const void *>(caption),
                     static_cast<unsigned>(type));
        GhidraTraceCString("messagebox-text", text);
        GhidraTraceCString("messagebox-caption", caption);
    }
    return MessageBoxA(window, text, caption, type);
}

inline INT_PTR GhidraDialogBoxParamA(HINSTANCE instance,
                                     LPCSTR template_name,
                                     HWND parent,
                                     DLGPROC procedure,
                                     LPARAM parameter)
{
    if (GhidraTraceEnabled) {
        std::fprintf(stderr,
                     "native-dialogbox caller=%p instance=%p template=%p procedure=%p parent=%p parameter=%08lx\n",
                     _ReturnAddress(), static_cast<void *>(instance),
                     static_cast<const void *>(template_name),
                     reinterpret_cast<void *>(procedure),
                     static_cast<void *>(parent),
                     static_cast<unsigned long>(parameter));
        std::fflush(stderr);
    }
    return DialogBoxParamA(instance, template_name, parent, procedure, parameter);
}

inline HWND GhidraCreateDialogParamA(HINSTANCE instance,
                                     LPCSTR template_name,
                                     HWND parent,
                                     DLGPROC procedure,
                                     LPARAM parameter)
{
    if (GhidraTraceEnabled) {
        std::fprintf(stderr,
                     "native-createdialog caller=%p instance=%p template=%p procedure=%p parent=%p parameter=%08lx\n",
                     _ReturnAddress(), static_cast<void *>(instance),
                     static_cast<const void *>(template_name),
                     reinterpret_cast<void *>(procedure),
                     static_cast<void *>(parent),
                     static_cast<unsigned long>(parameter));
        std::fflush(stderr);
    }
    return CreateDialogParamA(instance, template_name, parent, procedure,
                              parameter);
}

inline void GhidraSetNativeImageBase(void *base)
{
    GhidraImageBase = base;
}

inline void GhidraSetNativeResourceModule(HMODULE module)
{
    GhidraNativeResourceModule = module;
}

inline void GhidraSetNativeModulePath(const char *module_path)
{
    (void)module_path;
}

inline HMODULE GhidraGetModuleHandleA(LPCSTR name)
{
    HMODULE module = GetModuleHandleA(name);
    if (name == nullptr && GhidraNativeResourceModule != nullptr) {
        return GhidraNativeResourceModule;
    }
    return module;
}

using GhidraThiscall0 = u32 (__fastcall *)(void *);
using GhidraThiscall1 = u32 (__fastcall *)(void *,u32);
using GhidraThiscall2 = u32 (__fastcall *)(void *,u32,u32);
using GhidraThiscall3 = u32 (__fastcall *)(void *,u32,u32,u32);

inline u32 GhidraVirtualCall0(void *object, u32 offset)
{
    u32 vtable = *static_cast<const u32 *>(object);
    return (*reinterpret_cast<GhidraThiscall0 *>(vtable + offset))(object);
}

inline u32 GhidraVirtualCall1(void *object, u32 offset, u32 arg1)
{
    u32 vtable = *static_cast<const u32 *>(object);
    return (*reinterpret_cast<GhidraThiscall1 *>(vtable + offset))(object,arg1);
}

inline u32 GhidraVirtualCall2(void *object, u32 offset, u32 arg1, u32 arg2)
{
    u32 vtable = *static_cast<const u32 *>(object);
    return (*reinterpret_cast<GhidraThiscall2 *>(vtable + offset))(object,arg1,arg2);
}

inline u32 GhidraVirtualCall3(void *object, u32 offset,
                              u32 arg1, u32 arg2, u32 arg3)
{
    u32 vtable = *static_cast<const u32 *>(object);
    return (*reinterpret_cast<GhidraThiscall3 *>(vtable + offset))(
        object,arg1,arg2,arg3);
}

__forceinline void *GhidraImageAddress(std::uintptr_t virtual_address)
{
    return static_cast<u8 *>(GhidraImageBase) +
        (virtual_address - GhidraPreferredImageBase);
}

#define GHIDRA_UNRESOLVED_LABEL_POINTER (static_cast<void *>(nullptr))
#define GHIDRA_UNRESOLVED_STACK_POINTER (&GhidraUnresolvedStackWord)
#define GHIDRA_STACK_ARGUMENT(offset) \
    (reinterpret_cast<void *>(reinterpret_cast<u8 *>(_AddressOfReturnAddress()) + \
                              static_cast<std::uintptr_t>(offset)))
#define GHIDRA_IMAGE_ADDRESS(value) GhidraImageAddress(static_cast<std::uintptr_t>(value))

__forceinline void GhidraTrap() noexcept
{
    __debugbreak();
}

#define GHIDRA_READ_BITS(value, offset, width) \
    static_cast<u64>((static_cast<u64>(value) >> ((offset) * 8)) & \
    (~0ULL >> ((4 - (width)) * 8)))
#define GHIDRA_WRITE_BITS(base, offset, width, value) \
    static_cast<u64>((static_cast<u64>(base) & \
    ~((~0ULL >> ((4 - (width)) * 8)) << ((offset) * 8))) | \
    ((static_cast<u64>(value) & (~0ULL >> ((4 - (width)) * 8))) << ((offset) * 8)))
#define GHIDRA_ASSIGN_BITS(base, offset, width, value) \
    GHIDRA_WRITE_BITS(base, offset, width, value)

#define CONCAT11(a, b) static_cast<u16>((static_cast<u16>(a) & 0xff00U) | static_cast<u8>(b))
#define CONCAT12(a, b) static_cast<u32>((static_cast<u32>(a) & 0xffff0000U) | static_cast<u16>(b))
#define CONCAT13(a, b) static_cast<u32>((static_cast<u32>(a) & 0xff000000U) | static_cast<u32>(b))
#define CONCAT21(a, b) static_cast<u32>((static_cast<u32>(a) & 0xffff0000U) | static_cast<u16>(b))
#define CONCAT22(a, b) static_cast<u32>((static_cast<u32>(a) & 0xffff0000U) | static_cast<u16>(b))
#define CONCAT31(a, b) static_cast<u32>((static_cast<u32>(a) & 0xffffff00U) | static_cast<u8>(b))
#define CONCAT44(a, b) static_cast<u64>((static_cast<u64>(a) & 0xffffffff00000000ULL) | static_cast<u32>(b))
#define SUB41(value, offset) static_cast<u8>(static_cast<u32>(value) >> ((offset) * 8))
#define SUB42(value, offset) static_cast<u16>(static_cast<u32>(value) >> ((offset) * 8))
#define SUB84(value, offset) static_cast<u32>(static_cast<u64>(value) >> ((offset) * 8))
#define SEXT14(value) static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int8_t>(value)))
#define SEXT24(value) static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(value)))
#define ZEXT14(value) static_cast<u32>(static_cast<u8>(value))
#define ZEXT24(value) static_cast<u32>(static_cast<u16>(value))

using _STARTUPINFOA = STARTUPINFOA;
