#pragma once

#include <windows.h>
#include <commctrl.h>
#include <mmsystem.h>
#include <shellapi.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <intrin.h>

#include <native_audio_mute_c.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u24;
typedef uint32_t u32;
typedef uint64_t u64;
typedef u8 byte;
typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef long double float10;
typedef void code;
typedef u32 (__cdecl *NativeFunction)();

typedef HRESULT (WINAPI *GhidraDdeClientTransactionFunction)(
    LPBYTE, DWORD, void *, void *, UINT, UINT, DWORD, DWORD *);
typedef void (WINAPI *GhidraRtlUnwindFunction)(
    PVOID, PVOID, PEXCEPTION_RECORD, PVOID);

static const char GhidraUser32Name[] = {
    0x55, 0x53, 0x45, 0x52, 0x33, 0x32, 0x2e, 0x64, 0x6c, 0x6c, 0
};
static const char GhidraDdeClientTransactionName[] = {
    0x44, 0x64, 0x65, 0x43, 0x6c, 0x69, 0x65, 0x6e, 0x74,
    0x54, 0x72, 0x61, 0x6e, 0x73, 0x61, 0x63, 0x74, 0x69, 0x6f, 0x6e, 0
};
static const char GhidraKernel32Name[] = {
    0x4b, 0x45, 0x52, 0x4e, 0x45, 0x4c, 0x33, 0x32, 0x2e, 0x64, 0x6c, 0x6c, 0
};
static const char GhidraRtlUnwindName[] = {
    0x52, 0x74, 0x6c, 0x55, 0x6e, 0x77, 0x69, 0x6e, 0x64, 0
};

typedef u8 CAtlWinModule;
typedef u8 CPane;
typedef u8 CCommandManager;
typedef u8 CMiniDockFrameWnd;
typedef u8 CRichEditView;
typedef u8 CCmdUI;
typedef u8 _ATL_WIN_MODULE70;

static void* ExceptionList = NULL;
static u32 GhidraUnresolvedStackWord = 0;
static void* GhidraImageBase = (void *)(uintptr_t)0x00400000u;
static const uintptr_t GhidraPreferredImageBase = 0x00400000u;
static HMODULE GhidraNativeResourceModule = NULL;
static int GhidraTraceEnabled = 0;
static volatile uintptr_t GhidraProbeAddress = 0;

void GhidraSetNativeTrace(int enabled)
{
    GhidraTraceEnabled = enabled;
}

static __forceinline void GhidraTrace(u32 address)
{
    if (GhidraTraceEnabled) {
        fprintf(stderr, "native-trace %08lx\n", (unsigned long)address);
        fflush(stderr);
    }
}

static __forceinline void GhidraTraceMessage(HWND window, UINT message,
                                              WPARAM wparam, LPARAM lparam)
{
    if (GhidraTraceEnabled) {
        fprintf(stderr,
                "native-message hwnd=%p message=%04lx wparam=%08lx lparam=%08lx\n",
                (void *)window, (unsigned long)message,
                (unsigned long)wparam, (unsigned long)lparam);
        fflush(stderr);
    }
}

static __forceinline void GhidraTraceCString(const char *label,
                                              const void *value)
{
    const unsigned char *bytes = (const unsigned char *)value;
    size_t index;
    if (!GhidraTraceEnabled) return;
    fprintf(stderr, "native-string %s pointer=%p bytes=", label, value);
    if (bytes != NULL) {
        for (index = 0; index < 96 && bytes[index] != 0; ++index) {
            fprintf(stderr, "%02x", (unsigned)bytes[index]);
        }
    }
    fputc('\n', stderr);
    fflush(stderr);
}

static __forceinline int GhidraMessageBoxA(HWND window, LPCSTR text,
                                            LPCSTR caption, UINT type)
{
    if (GhidraTraceEnabled) {
        fprintf(stderr, "native-messagebox caller=%p window=%p text=%p caption=%p type=%08x\n",
                _ReturnAddress(), (void *)window, (const void *)text,
                (const void *)caption, (unsigned)type);
        GhidraTraceCString("messagebox-text", text);
        GhidraTraceCString("messagebox-caption", caption);
    }
    return MessageBoxA(window, text, caption, type);
}

static __forceinline INT_PTR GhidraDialogBoxParamA(HINSTANCE instance,
                                                    LPCSTR template_name,
                                                    HWND parent,
                                                    DLGPROC procedure,
                                                    LPARAM parameter)
{
    if (GhidraTraceEnabled) {
        fprintf(stderr,
                "native-dialogbox caller=%p instance=%p template=%p procedure=%p parent=%p parameter=%08lx\n",
                _ReturnAddress(), (void *)instance, (const void *)template_name,
                (void *)procedure, (void *)parent, (unsigned long)parameter);
        fflush(stderr);
    }
    return DialogBoxParamA(instance, template_name, parent, procedure, parameter);
}

static __forceinline HWND GhidraCreateDialogParamA(HINSTANCE instance,
                                                    LPCSTR template_name,
                                                    HWND parent,
                                                    DLGPROC procedure,
                                                    LPARAM parameter)
{
    if (GhidraTraceEnabled) {
        fprintf(stderr,
                "native-createdialog caller=%p instance=%p template=%p procedure=%p parent=%p parameter=%08lx\n",
                _ReturnAddress(), (void *)instance, (const void *)template_name,
                (void *)procedure, (void *)parent, (unsigned long)parameter);
        fflush(stderr);
    }
    return CreateDialogParamA(instance, template_name, parent, procedure,
                              parameter);
}

static __forceinline HCURSOR GhidraLoadCursorA(HINSTANCE instance,
                                                LPCSTR name)
{
    HCURSOR cursor;
    DWORD error;
    if (GhidraTraceEnabled) {
        fprintf(stderr, "native-load-cursor instance=%p name=%p\n",
                (void *)instance, (const void *)name);
        fflush(stderr);
    }
    SetLastError(ERROR_SUCCESS);
    cursor = LoadCursorA(instance, name);
    error = GetLastError();
    if (GhidraTraceEnabled) {
        fprintf(stderr, "native-load-cursor result=%p error=%lu\n",
                (void *)cursor, (unsigned long)error);
        fflush(stderr);
    }
    return cursor;
}

static __forceinline void GhidraTraceFrame(u32 address, const char *phase)
{
    void *slot = _AddressOfReturnAddress();
    void *return_address = _ReturnAddress();
    u32 frame_pointer;
    u32 stack_pointer;
    __asm mov frame_pointer, ebp
    __asm mov stack_pointer, esp
    if (GhidraTraceEnabled) {
        fprintf(stderr,
                "native-frame %08lx %s return=%p slot=%p value=%08lx "
                "ebp=%08lx esp=%08lx\n",
                (unsigned long)address, phase, return_address, slot,
                (unsigned long)*(uintptr_t *)slot,
                (unsigned long)frame_pointer,
                (unsigned long)stack_pointer);
        fflush(stderr);
    }
}

static __forceinline void GhidraTraceProbe(const char *phase)
{
    if (GhidraTraceEnabled) {
        fprintf(stderr, "native-probe %s address=%08lx value=%08lx\n",
                phase, (unsigned long)GhidraProbeAddress,
                (unsigned long)*(volatile uintptr_t *)GhidraProbeAddress);
        fflush(stderr);
    }
}

void GhidraSetNativeImageBase(void *base)
{
    GhidraImageBase = base;
}

void GhidraSetNativeResourceModule(HMODULE module)
{
    GhidraNativeResourceModule = module;
}

void GhidraSetNativeModulePath(const char *module_path)
{
    (void)module_path;
}

static __forceinline HMODULE GhidraGetModuleHandleA(LPCSTR name)
{
    HMODULE module = GetModuleHandleA(name);
    if (name == NULL && GhidraNativeResourceModule != NULL) {
        return GhidraNativeResourceModule;
    }
    return module;
}

typedef u32 (__fastcall *GhidraThiscall0)(void *);
typedef u32 (__fastcall *GhidraThiscall1)(void *,u32);
typedef u32 (__fastcall *GhidraThiscall2)(void *,u32,u32);
typedef u32 (__fastcall *GhidraThiscall3)(void *,u32,u32,u32);

static __forceinline u32 GhidraVirtualCall0(void *object, u32 offset)
{
    u32 vtable = *(const u32 *)object;
    return (*(GhidraThiscall0 *)(vtable + offset))(object);
}

static __forceinline u32 GhidraVirtualCall1(void *object, u32 offset, u32 arg1)
{
    u32 vtable = *(const u32 *)object;
    return (*(GhidraThiscall1 *)(vtable + offset))(object,arg1);
}

static __forceinline u32 GhidraVirtualCall2(void *object, u32 offset,
                                             u32 arg1, u32 arg2)
{
    u32 vtable = *(const u32 *)object;
    return (*(GhidraThiscall2 *)(vtable + offset))(object,arg1,arg2);
}

static __forceinline u32 GhidraVirtualCall3(void *object, u32 offset,
                                             u32 arg1, u32 arg2, u32 arg3)
{
    u32 vtable = *(const u32 *)object;
    return (*(GhidraThiscall3 *)(vtable + offset))(object,arg1,arg2,arg3);
}

static __forceinline void *GhidraImageAddress(uintptr_t virtual_address)
{
    return (u8 *)GhidraImageBase + (virtual_address - GhidraPreferredImageBase);
}

#define GHIDRA_UNRESOLVED_LABEL_POINTER ((void *)(uintptr_t)0u)
#define GHIDRA_UNRESOLVED_STACK_POINTER (&GhidraUnresolvedStackWord)
#define GHIDRA_STACK_ARGUMENT(offset) \
    ((void *)((u8 *)_AddressOfReturnAddress() + (uintptr_t)(offset)))
#define GHIDRA_IMAGE_ADDRESS(value) GhidraImageAddress((uintptr_t)(value))

static __forceinline void GhidraTrap(void)
{
    __debugbreak();
}

static HRESULT Ghidra_DdeClientTransaction(
    LPBYTE data, DWORD size, void *conversation, void *item,
    UINT format, UINT transaction_type, DWORD timeout, DWORD *result)
{
    static GhidraDdeClientTransactionFunction function;
    if (function == NULL) {
        function = (GhidraDdeClientTransactionFunction)(uintptr_t)
            GetProcAddress(GetModuleHandleA(GhidraUser32Name),
                           GhidraDdeClientTransactionName);
    }
    if (function == NULL) return 0;
    return function(data, size, conversation, item, format,
                    transaction_type, timeout, result);
}

static void Ghidra_RtlUnwind(
    PVOID target_frame, PVOID target_ip,
    PEXCEPTION_RECORD exception_record, PVOID return_value)
{
    static GhidraRtlUnwindFunction function;
    if (function == NULL) {
        function = (GhidraRtlUnwindFunction)(uintptr_t)
            GetProcAddress(GetModuleHandleA(GhidraKernel32Name),
                           GhidraRtlUnwindName);
    }
    if (function != NULL) {
        function(target_frame, target_ip, exception_record, return_value);
    }
}

#define builtin_memcpy memcpy

static __forceinline HWND GhidraChildWindowFromPoint(HWND parent, u32 packed)
{
    POINT point;
    memcpy(&point, &packed, sizeof(point));
    return ChildWindowFromPoint(parent, point);
}

static __forceinline u64 GhidraReadBits(
    const void *base, size_t size, unsigned offset, unsigned width)
{
    u64 value = 0;
    memcpy(&value, base, size < sizeof(value) ? size : sizeof(value));
    return (value >> (offset * 8)) & (~0ULL >> ((4 - width) * 8));
}

static __forceinline u64 GhidraReadMemoryBits(
    const void *base, unsigned offset, unsigned width)
{
    u64 value = 0;
    memcpy(&value, (const u8 *)base + offset, width);
    return value;
}

static __forceinline u64 GhidraWriteBits(
    void *base, size_t size, unsigned offset, unsigned width, u64 value)
{
    u64 current = 0;
    const u64 mask = (~0ULL >> ((4 - width) * 8)) << (offset * 8);
    memcpy(&current, base, size < sizeof(current) ? size : sizeof(current));
    current = (current & ~mask) | ((value << (offset * 8)) & mask);
    memcpy(base, &current, size < sizeof(current) ? size : sizeof(current));
    return current;
}

#define GHIDRA_READ_BITS(value, offset, width) \
    GhidraReadBits(&(value), sizeof(value), (offset), (width))
#define GHIDRA_READ_MEMORY_BITS(base, offset, width) \
    GhidraReadMemoryBits((base), (offset), (width))
#define GHIDRA_WRITE_BITS(base, offset, width, value) \
    GhidraWriteBits(&(base), sizeof(base), (offset), (width), (value))
#define GHIDRA_ASSIGN_BITS(base, offset, width, value) \
    GhidraWriteBits(&(base), sizeof(base), (offset), (width), (value))

#define CONCAT11(a, b) ((u16)(((u16)(a) & 0xff00U) | (u8)(b)))
#define CONCAT12(a, b) ((u32)(((u32)(a) & 0xffff0000U) | (u16)(b)))
#define CONCAT13(a, b) ((u32)(((u32)(a) & 0xff000000U) | (u32)(b)))
#define CONCAT21(a, b) ((u32)(((u32)(a) & 0xffff0000U) | (u16)(b)))
#define CONCAT22(a, b) ((u32)(((u32)(a) & 0xffff0000U) | (u16)(b)))
#define CONCAT31(a, b) ((u32)(((u32)(a) & 0xffffff00U) | (u8)(b)))
#define CONCAT44(a, b) ((u64)(((u64)(a) & 0xffffffff00000000ULL) | (u32)(b)))
#define SUB41(value, offset) ((u8)((u32)(value) >> ((offset) * 8)))
#define SUB42(value, offset) ((u16)((u32)(value) >> ((offset) * 8)))
#define SUB84(value, offset) ((u32)((u64)(value) >> ((offset) * 8)))
#define SEXT14(value) ((u32)(int32_t)(int8_t)(value))
#define SEXT24(value) ((u32)(int32_t)(int16_t)(value))
#define ZEXT14(value) ((u32)(u8)(value))
#define ZEXT24(value) ((u32)(u16)(value))

typedef STARTUPINFOA _STARTUPINFOA;
