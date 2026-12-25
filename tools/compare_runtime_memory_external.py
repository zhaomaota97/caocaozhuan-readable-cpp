#!/usr/bin/env python3
import argparse
import ctypes
import json
from ctypes import wintypes


PROCESS_QUERY_INFORMATION = 0x0400
PROCESS_VM_READ = 0x0010
kernel32 = ctypes.WinDLL('kernel32', use_last_error=True)
kernel32.OpenProcess.argtypes = [
    wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
kernel32.OpenProcess.restype = wintypes.HANDLE
kernel32.ReadProcessMemory.argtypes = [
    wintypes.HANDLE, wintypes.LPCVOID, wintypes.LPVOID,
    ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
kernel32.ReadProcessMemory.restype = wintypes.BOOL
kernel32.CloseHandle.argtypes = [wintypes.HANDLE]
kernel32.CloseHandle.restype = wintypes.BOOL


def read_memory(pid, address, size):
    access = PROCESS_QUERY_INFORMATION | PROCESS_VM_READ
    process = kernel32.OpenProcess(access, False, pid)
    if not process:
        raise ctypes.WinError(ctypes.get_last_error())
    try:
        data = ctypes.create_string_buffer(size)
        read = ctypes.c_size_t()
        if not kernel32.ReadProcessMemory(
                process, ctypes.c_void_p(address), data, size,
                ctypes.byref(read)):
            raise ctypes.WinError(ctypes.get_last_error())
        if read.value != size:
            raise RuntimeError(
                f'partial read: requested {size}, received {read.value}')
        return data.raw
    finally:
        kernel32.CloseHandle(process)


def contiguous_ranges(offsets):
    result = []
    for offset in offsets:
        if result and offset == result[-1][1]:
            result[-1][1] = offset + 1
        else:
            result.append([offset, offset + 1])
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('original_pid', type=int)
    parser.add_argument('readable_pid', type=int)
    parser.add_argument('--address', required=True)
    parser.add_argument('--size', required=True)
    parser.add_argument('--max-details', type=int, default=64)
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args()

    address = int(args.address, 0)
    size = int(args.size, 0)
    original = read_memory(args.original_pid, address, size)
    readable = read_memory(args.readable_pid, address, size)
    offsets = [
        index for index, pair in enumerate(zip(original, readable))
        if pair[0] != pair[1]
    ]
    details = [{
        'offset': offset,
        'absoluteAddress': f'0x{address + offset:08X}',
        'original': original[offset],
        'readable': readable[offset],
    } for offset in offsets[:args.max_details]]
    result = {
        'originalPid': args.original_pid,
        'readablePid': args.readable_pid,
        'address': f'0x{address:08X}',
        'size': size,
        'mismatchedBytes': len(offsets),
        'ranges': contiguous_ranges(offsets),
        'details': details,
        'match': not offsets,
    }
    if args.json or offsets:
        print(json.dumps(result, indent=2))
    else:
        print(f'PASS: {size} bytes at 0x{address:08X} match')
    return 0 if not offsets else 1


if __name__ == '__main__':
    raise SystemExit(main())
