#pragma once

#include <windows.h>
#include <commctrl.h>
#include <mmsystem.h>
#include <shellapi.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <intrin.h>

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

static void GhidraSetNativeImageBase(void *base)
{
    GhidraImageBase = base;
}

static __forceinline void *GhidraImageAddress(uintptr_t virtual_address)
{
    return (u8 *)GhidraImageBase + (virtual_address - GhidraPreferredImageBase);
}

#define GHIDRA_UNRESOLVED_LABEL_POINTER ((void *)(uintptr_t)0u)
#define GHIDRA_UNRESOLVED_STACK_POINTER (&GhidraUnresolvedStackWord)
#define GHIDRA_IMAGE_ADDRESS(value) GhidraImageAddress((uintptr_t)(value))

static __forceinline void GhidraTrap(void)
{
    __debugbreak();
}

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
