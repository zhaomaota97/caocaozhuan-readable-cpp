#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <tlhelp32.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void GhidraSetNativeImageBase(void *base);
void GhidraSetNativeResourceModule(HMODULE module);
void GhidraSetNativeModulePath(const char *module_path);
void GhidraSetNativeCommandLine(const char *command_line);
void GhidraSetNativeTrace(int enabled);
void GhidraSetAudioMuted(int muted);
void GhidraConfigureAutoDll(const char *native_directory);
void crt_program_entry(void);

#ifdef CAOCAO_RECOVERED_HOST
/* The recovered-draft host links the generated C image rather than the
   readable integration layer. Preserve the shared launcher ABI with no-op
   setup entries that belong only to the readable host. */
void GhidraSetNativeCommandLine(const char *command_line)
{
    (void)command_line;
}

void GhidraConfigureAutoDll(const char *native_directory)
{
    (void)native_directory;
}
#endif

static int host_audio_muted = 0;
static __declspec(thread) int trace_exception_reporting = 0;

static BOOL WINAPI host_muted_snd_play_sound(
    LPCSTR sound, UINT flags)
{
    (void)sound;
    (void)flags;
    return TRUE;
}

static HWND host_muted_mci_overlay = NULL;
static MCIDEVICEID host_muted_mci_device = 0x4d43U;
static const char host_muted_mci_overlay_class[] = {
    'S', 'T', 'A', 'T', 'I', 'C', 0};
static const char host_muted_mci_overlay_title[] = {0};

static BOOL CALLBACK host_find_mci_callback_window(
    HWND window, LPARAM parameter)
{
    uintptr_t *search = (uintptr_t *)parameter;
    if (((uintptr_t)window & 0xffffU) == search[0]) {
        search[1] = (uintptr_t)window;
        return FALSE;
    }
    return TRUE;
}

static HWND host_resolve_mci_callback_window(DWORD_PTR callback)
{
    uintptr_t search[2];
    search[0] = callback & 0xffffU;
    search[1] = 0;
    EnumWindows(host_find_mci_callback_window, (LPARAM)search);
    return search[1] != 0 ? (HWND)search[1] : (HWND)search[0];
}

static HWND host_create_muted_mci_overlay(void)
{
    HWND overlay;
    if (host_muted_mci_overlay != NULL &&
        IsWindow(host_muted_mci_overlay)) {
        return host_muted_mci_overlay;
    }
    overlay = CreateWindowExA(
        0, host_muted_mci_overlay_class, host_muted_mci_overlay_title,
        WS_POPUP, 0, 0, 640, 480, NULL, NULL,
        GetModuleHandleA(NULL), NULL);
    if (overlay != NULL) host_muted_mci_overlay = overlay;
    return overlay;
}

/* Startup movies must not reach WINMM while muted. A synthetic device and a
   hidden overlay preserve the original call sequence, status fields and
   completion callback without opening an AVI or invoking a video/audio
   codec. */
static DWORD WINAPI host_muted_mci_send_command(
    MCIDEVICEID device, UINT message, DWORD_PTR flags,
    DWORD_PTR parameters)
{
    if (message == MCI_OPEN) {
        MCI_OPEN_PARMS *open = (MCI_OPEN_PARMS *)(uintptr_t)parameters;
        if (host_create_muted_mci_overlay() == NULL) return MCIERR_DEVICE_OPEN;
        if (open != NULL) open->wDeviceID = host_muted_mci_device;
        return 0;
    }
    if (message == MCI_STATUS) {
        MCI_STATUS_PARMS *status =
            (MCI_STATUS_PARMS *)(uintptr_t)parameters;
        if (status != NULL) {
            if (status->dwItem == 4U) {
                status->dwReturn = MCI_MODE_STOP;
            } else if (status->dwItem == 0x4001U) {
                status->dwReturn =
                    (DWORD_PTR)(uintptr_t)host_create_muted_mci_overlay();
            } else {
                status->dwReturn = 0;
            }
        }
        return 0;
    }
    if (message == 0x0843U) {
        typedef struct MutedMciRectangleParameters {
            DWORD_PTR callback;
            RECT rectangle;
        } MutedMciRectangleParameters;
        MutedMciRectangleParameters *rectangle =
            (MutedMciRectangleParameters *)(uintptr_t)parameters;
        if (rectangle != NULL) {
            rectangle->rectangle.left = 0;
            rectangle->rectangle.top = 0;
            rectangle->rectangle.right = 640;
            rectangle->rectangle.bottom = 480;
        }
        return 0;
    }
    if (message == MCI_PLAY) {
        if ((flags & MCI_NOTIFY) != 0 && parameters != 0) {
            DWORD_PTR callback = *(const DWORD_PTR *)(uintptr_t)parameters;
            HWND window = host_resolve_mci_callback_window(callback);
            PostMessageA(window, MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL,
                         (LPARAM)device);
        }
        return 0;
    }
    if (message == MCI_CLOSE) {
        if (host_muted_mci_overlay != NULL) {
            DestroyWindow(host_muted_mci_overlay);
            host_muted_mci_overlay = NULL;
        }
        return 0;
    }
    (void)device;
    return 0;
}

/* koeicda.dll is a shim around the separate Mp3SERV.DAT process. These
   imports are bound directly from the original executable, so the recovered
   C++ wrappers alone cannot prevent that helper from starting. */
static int __cdecl host_muted_cd_audio_initialize(void) { return 1; }
static int __cdecl host_muted_cd_audio_get_num_drives(void) { return 1; }
static int __cdecl host_muted_cd_audio_open(int drive)
{
    (void)drive;
    return 0;
}
static int __cdecl host_muted_cd_audio_terminate(void) { return 1; }
static int __cdecl host_muted_cd_audio_get_drive_letter(int device)
{
    (void)device;
    return 1;
}
static int __cdecl host_muted_cd_audio_play_track(
    int device, int track, int parameter)
{
    (void)device;
    (void)track;
    (void)parameter;
    return 1;
}
static int __cdecl host_muted_cd_audio_stop(int device, int parameter)
{
    (void)device;
    (void)parameter;
    return 1;
}
static int __cdecl host_muted_cd_audio_pause(int device)
{
    (void)device;
    return 1;
}
static int __cdecl host_muted_cd_audio_resume(int device)
{
    (void)device;
    return 1;
}
static int __cdecl host_muted_cd_audio_is_playing(int device)
{
    (void)device;
    return 1;
}
static int __cdecl host_muted_cd_audio_get_playing_pos(
    int device, int minutes, int seconds, int frames, int extra)
{
    (void)device;
    (void)minutes;
    (void)seconds;
    (void)frames;
    (void)extra;
    return 1;
}
static int __cdecl host_muted_cd_audio_get_num_tracks(int device)
{
    (void)device;
    return 1;
}

static FARPROC resolve_muted_audio_import(
    const char *dll_name, const char *import_name)
{
    if (import_name == NULL) return NULL;
    if (_stricmp(dll_name, "koeicda.dll") == 0) {
        if (strcmp(import_name, "CDAudioInitialize") == 0)
            return (FARPROC)host_muted_cd_audio_initialize;
        if (strcmp(import_name, "CDAudioGetNumDrives") == 0)
            return (FARPROC)host_muted_cd_audio_get_num_drives;
        if (strcmp(import_name, "CDAudioOpen") == 0)
            return (FARPROC)host_muted_cd_audio_open;
        if (strcmp(import_name, "CDAudioTerminate") == 0)
            return (FARPROC)host_muted_cd_audio_terminate;
        if (strcmp(import_name, "CDAudioGetDriveLetter") == 0)
            return (FARPROC)host_muted_cd_audio_get_drive_letter;
        if (strcmp(import_name, "CDAudioPlayTrack") == 0)
            return (FARPROC)host_muted_cd_audio_play_track;
        if (strcmp(import_name, "CDAudioStop") == 0)
            return (FARPROC)host_muted_cd_audio_stop;
        if (strcmp(import_name, "CDAudioPause") == 0)
            return (FARPROC)host_muted_cd_audio_pause;
        if (strcmp(import_name, "CDAudioResume") == 0)
            return (FARPROC)host_muted_cd_audio_resume;
        if (strcmp(import_name, "CDAudioIsPlaying") == 0)
            return (FARPROC)host_muted_cd_audio_is_playing;
        if (strcmp(import_name, "CDAudioGetPlayingPos") == 0)
            return (FARPROC)host_muted_cd_audio_get_playing_pos;
        if (strcmp(import_name, "CDAudioGetNumTracks") == 0)
            return (FARPROC)host_muted_cd_audio_get_num_tracks;
    }
    if (_stricmp(dll_name, "winmm.dll") == 0 &&
        strcmp(import_name, "sndPlaySoundA") == 0) {
        return (FARPROC)host_muted_snd_play_sound;
    }
    if (_stricmp(dll_name, "winmm.dll") == 0 &&
        strcmp(import_name, "mciSendCommandA") == 0) {
        return (FARPROC)host_muted_mci_send_command;
    }
    return NULL;
}

enum {
    PreferredBase = 0x00400000,
    NativeAddressReservationSize = 0x01000000,
    HostExitOk = 0,
    HostExitUsage = 2,
    HostExitImage = 3,
    HostExitImports = 4,
    HostExitNativeException = 5
};

typedef struct NativeImage {
    BYTE *base;
    DWORD size;
    IMAGE_NT_HEADERS32 *nt;
} NativeImage;

static void report_error(const char *message, const char *detail)
{
    fprintf(stderr, "caocao_remake: %s", message);
    if (detail != NULL) {
        fprintf(stderr, ": %s (error %lu)", detail, GetLastError());
    }
    fputc('\n', stderr);
    fflush(stderr);
}

static void report_native_image_address(
    const char *kind, unsigned index, const void *address)
{
    MEMORY_BASIC_INFORMATION memory = {0};
    char module_path[MAX_PATH] = {0};
    DWORD path_length;
    if (address == NULL ||
        VirtualQuery(address, &memory, sizeof(memory)) == 0 ||
        memory.Type != MEM_IMAGE) {
        return;
    }
    path_length = GetModuleFileNameA(
        (HMODULE)memory.AllocationBase, module_path, sizeof(module_path));
    fprintf(stderr,
            "native-image-address %s=%u base=%p offset=%08lx path=%s\n",
            kind, index, memory.AllocationBase,
            (unsigned long)((uintptr_t)address -
                            (uintptr_t)memory.AllocationBase),
            path_length != 0 && path_length < sizeof(module_path)
                ? module_path : "<?>");
}

static int stack_words_are_readable(const void *address, unsigned count)
{
    MEMORY_BASIC_INFORMATION memory = {0};
    uintptr_t start = (uintptr_t)address;
    uintptr_t length = (uintptr_t)count * sizeof(DWORD);
    uintptr_t end;
    uintptr_t region_end;

    if (address == NULL || count == 0 || length / sizeof(DWORD) != count ||
        start > UINTPTR_MAX - length) {
        return 0;
    }
    end = start + length;
    if (VirtualQuery(address, &memory, sizeof(memory)) != sizeof(memory) ||
        memory.State != MEM_COMMIT ||
        (memory.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
        return 0;
    }
    region_end = (uintptr_t)memory.BaseAddress + memory.RegionSize;
    return end >= start && end <= region_end;
}

static void report_frame_chain(DWORD ebp)
{
    uintptr_t previous = 0;
    unsigned index;

    fputs("native-frame-chain", stderr);
    for (index = 0; index < 32 && ebp != 0; ++index) {
        const DWORD *frame = (const DWORD *)(uintptr_t)ebp;
        uintptr_t next;
        DWORD caller;

        if (!stack_words_are_readable(frame, 2)) {
            break;
        }
        next = (uintptr_t)frame[0];
        caller = frame[1];
        if (next != 0 && (next <= ebp || next <= previous)) {
            break;
        }
        fprintf(stderr, " %08lx:%08lx", (unsigned long)ebp,
                (unsigned long)caller);
        previous = ebp;
        ebp = (DWORD)next;
    }
    fputc('\n', stderr);
}

int report_native_exception(PEXCEPTION_POINTERS exception)
{
    CONTEXT *context;
    MEMORY_BASIC_INFORMATION memory = {0};
    char module_path[MAX_PATH] = {0};
    const DWORD *stack = NULL;
    unsigned index;
    if (exception == NULL || exception->ExceptionRecord == NULL ||
        exception->ContextRecord == NULL) {
        fputs("native-exception <missing context>\n", stderr);
        fflush(stderr);
        return EXCEPTION_EXECUTE_HANDLER;
    }
    context = exception->ContextRecord;
    fprintf(stderr,
            "native-exception code=%08lx address=%p eip=%08lx "
            "eax=%08lx ebx=%08lx ecx=%08lx edx=%08lx "
            "esi=%08lx edi=%08lx ebp=%08lx esp=%08lx\n",
            (unsigned long)exception->ExceptionRecord->ExceptionCode,
            exception->ExceptionRecord->ExceptionAddress,
            (unsigned long)context->Eip, (unsigned long)context->Eax,
            (unsigned long)context->Ebx, (unsigned long)context->Ecx,
            (unsigned long)context->Edx, (unsigned long)context->Esi,
            (unsigned long)context->Edi, (unsigned long)context->Ebp,
            (unsigned long)context->Esp);
    report_native_image_address("exception", 0,
        exception->ExceptionRecord->ExceptionAddress);
    if (VirtualQuery(exception->ExceptionRecord->ExceptionAddress,
                     &memory, sizeof(memory)) != 0 &&
        memory.Type == MEM_IMAGE) {
        DWORD path_length = GetModuleFileNameA(
            (HMODULE)memory.AllocationBase, module_path,
            sizeof(module_path));
        if (path_length != 0 && path_length < sizeof(module_path)) {
            fprintf(stderr, "native-exception-module %s offset=%08lx\n",
                    module_path,
                    (unsigned long)((uintptr_t)
                        exception->ExceptionRecord->ExceptionAddress -
                        (uintptr_t)memory.AllocationBase));
        } else {
            fprintf(stderr, "native-exception-module <?> offset=%08lx\n",
                    (unsigned long)((uintptr_t)
                        exception->ExceptionRecord->ExceptionAddress -
                        (uintptr_t)memory.AllocationBase));
        }
    }
    if (stack_words_are_readable((const void *)(uintptr_t)context->Esp, 32)) {
        stack = (const DWORD *)(uintptr_t)context->Esp;
    }
    fputs("native-stack", stderr);
    for (index = 0; index < 32; ++index) {
        fprintf(stderr, " %08lx",
                (unsigned long)(stack == NULL ? 0 : stack[index]));
    }
    fputc('\n', stderr);
    for (index = 0; stack != NULL && index < 32; ++index) {
        report_native_image_address(
            "stack", index, (const void *)(uintptr_t)stack[index]);
    }
    report_frame_chain(context->Ebp);
    if (context->Ebp != 0) {
        const DWORD *frame = (const DWORD *)(uintptr_t)context->Ebp;
        unsigned frame_index = 0;
        while (frame_index < 32 && stack_words_are_readable(frame, 2)) {
            uintptr_t next = (uintptr_t)frame[0];
            report_native_image_address(
                "frame", frame_index, (const void *)(uintptr_t)frame[1]);
            if (next == 0 || next <= (uintptr_t)frame) {
                break;
            }
            frame = (const DWORD *)next;
            ++frame_index;
        }
    }
    fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}

static LONG CALLBACK trace_vectored_exception(
    PEXCEPTION_POINTERS exception)
{
    if (exception == NULL || exception->ExceptionRecord == NULL) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    /* C++ runtime exceptions are normal control flow in the native UI stack.
       Reporting them caused the diagnostic handler to perturb CoreMessaging. */
    if (exception->ExceptionRecord->ExceptionCode == 0xE06D7363UL ||
        trace_exception_reporting != 0) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    trace_exception_reporting = 1;
    __try {
        (void)report_native_exception(exception);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        fputs("native-exception trace failed safely\n", stderr);
        fflush(stderr);
    }
    trace_exception_reporting = 0;
    return EXCEPTION_CONTINUE_SEARCH;
}

static void report_region(const void *address)
{
    MEMORY_BASIC_INFORMATION information;
    HMODULE module = NULL;
    char mapped_name[MAX_PATH];
    if (VirtualQuery(address, &information, sizeof(information)) == 0) {
        report_error("cannot query native preferred region", NULL);
        return;
    }
    fprintf(stderr,
            "native-region address=%p base=%p allocation=%p size=%08lx "
            "state=%08lx protect=%08lx type=%08lx\n",
            address, information.BaseAddress, information.AllocationBase,
            (unsigned long)information.RegionSize,
            (unsigned long)information.State,
            (unsigned long)information.Protect,
            (unsigned long)information.Type);
    {
        typedef DWORD (WINAPI *MappedNameFunction)(
            HANDLE, LPVOID, LPSTR, DWORD);
        HMODULE psapi = LoadLibraryA("psapi.dll");
        MappedNameFunction mapped_name_function = psapi == NULL ? NULL :
            (MappedNameFunction)(void *)GetProcAddress(psapi,
                                                       "GetMappedFileNameA");
        if (mapped_name_function != NULL &&
            mapped_name_function(GetCurrentProcess(), (LPVOID)address,
                                 mapped_name, MAX_PATH) != 0) {
            fprintf(stderr, "native-region mapped-name=%s\n", mapped_name);
        }
    }
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)address, &module)) {
        char module_path[MAX_PATH];
        DWORD length = GetModuleFileNameA(module, module_path, MAX_PATH);
        if (length != 0) {
            module_path[length < MAX_PATH ? length : MAX_PATH - 1] = 0;
            fprintf(stderr, "native-region module=%p path=%s\n",
                    (void *)module, module_path);
        }
    }
    {
        HANDLE snapshot = CreateToolhelp32Snapshot(
            TH32CS_SNAPMODULE, GetCurrentProcessId());
        MODULEENTRY32 entry;
        if (snapshot != INVALID_HANDLE_VALUE) {
            entry.dwSize = sizeof(entry);
            if (Module32First(snapshot, &entry)) {
                do {
                    uintptr_t start = (uintptr_t)entry.modBaseAddr;
                    uintptr_t end = start + entry.modBaseSize;
                    if ((uintptr_t)address >= start &&
                        (uintptr_t)address < end) {
                        fprintf(stderr,
                                "native-region toolhelp=%p size=%08lx path=%s\n",
                                entry.modBaseAddr,
                                (unsigned long)entry.modBaseSize,
                                entry.szExePath);
                    }
                } while (Module32Next(snapshot, &entry));
            }
            CloseHandle(snapshot);
        }
    }
    fflush(stderr);
}

static int read_exact(HANDLE file, BYTE *data, DWORD size, const char *path)
{
    DWORD total = 0;
    while (total < size) {
        DWORD copied = 0;
        if (!ReadFile(file, data + total, size - total, &copied, NULL) ||
            copied == 0) {
            report_error("cannot read native image", path);
            return 0;
        }
        total += copied;
    }
    return 1;
}

static int validate_headers(const BYTE *data, DWORD file_size,
                            DWORD available_size,
                            const IMAGE_NT_HEADERS32 **nt_out)
{
    const IMAGE_DOS_HEADER *dos = (const IMAGE_DOS_HEADER *)data;
    const IMAGE_NT_HEADERS32 *nt;
    DWORD nt_offset;

    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        report_error("native image has no DOS signature", NULL);
        return 0;
    }
    nt_offset = (DWORD)dos->e_lfanew;
    if (file_size < sizeof(IMAGE_DOS_HEADER) ||
        available_size < sizeof(IMAGE_DOS_HEADER) ||
        nt_offset > file_size - sizeof(IMAGE_NT_HEADERS32) ||
        nt_offset > available_size - sizeof(IMAGE_NT_HEADERS32)) {
        report_error("native PE header lies outside the image", NULL);
        return 0;
    }
    nt = (const IMAGE_NT_HEADERS32 *)(data + nt_offset);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386) {
        report_error("native image is not a PE32 i386 image", NULL);
        return 0;
    }
    if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        report_error("native image has an unsupported optional header", NULL);
        return 0;
    }
    if (nt->OptionalHeader.SizeOfImage < nt->OptionalHeader.SizeOfHeaders ||
        nt->OptionalHeader.SizeOfImage > 0x08000000u) {
        report_error("native image has an invalid mapped size", NULL);
        return 0;
    }
    *nt_out = nt;
    return 1;
}

static HMODULE load_native_resource_module(const char *native_dir)
{
    char path[MAX_PATH];
    HMODULE module;
    int written;

    if (native_dir == NULL) return NULL;
    written = _snprintf_s(path, sizeof(path), _TRUNCATE,
                          "%s\\Ekd5.exe", native_dir);
    if (written < 0) {
        report_error("native executable path is too long", native_dir);
        return NULL;
    }
    module = LoadLibraryExA(
        path, NULL, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (module == NULL) {
        report_error("cannot load original executable resources", path);
        return NULL;
    }
    return module;
}

static HMODULE load_native_module_image(const char *native_dir,
                                        NativeImage *image)
{
    char path[MAX_PATH];
    HMODULE module;
    const IMAGE_DOS_HEADER *dos;
    const IMAGE_NT_HEADERS32 *nt;
    int written;

    if (native_dir == NULL) return NULL;
    written = _snprintf_s(path, sizeof(path), _TRUNCATE,
                          "%s\\Ekd5.exe", native_dir);
    if (written < 0) return NULL;
    module = LoadLibraryExA(path, NULL, DONT_RESOLVE_DLL_REFERENCES);
    if (module == NULL) return NULL;
    if ((BYTE *)module != (BYTE *)(uintptr_t)PreferredBase) {
        report_error("original executable did not map at its preferred base",
                     path);
        FreeLibrary(module);
        return NULL;
    }
    dos = (const IMAGE_DOS_HEADER *)module;
    nt = (const IMAGE_NT_HEADERS32 *)((const BYTE *)module + dos->e_lfanew);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE ||
        nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386 ||
        nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        report_error("loaded original executable has invalid PE headers", path);
        FreeLibrary(module);
        return NULL;
    }
    image->base = (BYTE *)module;
    image->size = nt->OptionalHeader.SizeOfImage;
    image->nt = (IMAGE_NT_HEADERS32 *)nt;
    return module;
}

static int enter_native_directory(const char *native_dir)
{
    if (native_dir == NULL) return 1;
    if (!SetCurrentDirectoryA(native_dir)) {
        report_error("cannot enter native game directory", native_dir);
        return 0;
    }
    return 1;
}

static int load_native_image(const char *path, NativeImage *image)
{
    HANDLE file;
    BYTE headers[0x1000];
    DWORD high = 0;
    DWORD file_size;
    DWORD header_size;
    DWORD moved;
    const IMAGE_NT_HEADERS32 *nt = NULL;
    size_t nt_offset = 0;
    BYTE *mapped;
    MEMORY_BASIC_INFORMATION reservation;
    int startup_reserved = 0;

    file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL,
                       OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        report_error("cannot open native image", path);
        return 0;
    }
    file_size = GetFileSize(file, &high);
    if (file_size == INVALID_FILE_SIZE || high != 0 ||
        file_size < sizeof(IMAGE_DOS_HEADER)) {
        report_error("invalid native image size", path);
        CloseHandle(file);
        return 0;
    }
    header_size = file_size < sizeof(headers) ? file_size : sizeof(headers);
    if (!read_exact(file, headers, header_size, path) ||
        !validate_headers(headers, file_size, header_size, &nt)) {
        CloseHandle(file);
        return 0;
    }
    nt_offset = (size_t)((const BYTE *)nt - headers);
    if (header_size < sizeof(*nt) ||
        nt_offset > header_size - sizeof(*nt)) {
        report_error("native PE header exceeds the inspected header window",
                     path);
        CloseHandle(file);
        return 0;
    }

    /* The extractor emits an already section-mapped image. Refuse ambiguous
       input rather than silently treating a disk-layout PE as one. */
    if (file_size != nt->OptionalHeader.SizeOfImage) {
        report_error("input must be the mapped image produced by "
                     "tools/extract_native_image.py", path);
        CloseHandle(file);
        return 0;
    }

    /* This canonical image has no base relocation directory. Loading it at a
       different address would make every absolute native pointer invalid. */
    if (nt->OptionalHeader.ImageBase != PreferredBase) {
        report_error("native image has an unexpected preferred base", path);
        CloseHandle(file);
        return 0;
    }
    if (file_size > NativeAddressReservationSize) {
        report_error("native image exceeds the startup address reservation",
                     path);
        CloseHandle(file);
        return 0;
    }
    /* NativeEntry reserves this exact range before the CRT runs. On Windows
       a manual reservation can report a null AllocationBase even though the
       range starts at the requested address, so verify the exact range and
       state rather than relying on that field. */
    if (VirtualQuery((const void *)(uintptr_t)PreferredBase,
                     &reservation, sizeof(reservation)) ==
            sizeof(reservation) &&
        reservation.BaseAddress == (void *)(uintptr_t)PreferredBase &&
        reservation.State == MEM_RESERVE &&
        reservation.RegionSize >= file_size) {
        startup_reserved = 1;
    }
    mapped = (BYTE *)VirtualAlloc(
        (void *)(uintptr_t)PreferredBase, file_size,
        startup_reserved ? MEM_COMMIT : (MEM_RESERVE | MEM_COMMIT),
        PAGE_EXECUTE_READWRITE);
    if (mapped == NULL) {
        report_region((const void *)(uintptr_t)PreferredBase);
        report_error("cannot reserve the native preferred-base image", path);
        CloseHandle(file);
        return 0;
    }
    moved = SetFilePointer(file, 0, NULL, FILE_BEGIN);
    if (moved == INVALID_SET_FILE_POINTER && GetLastError() != ERROR_SUCCESS) {
        report_error("cannot rewind native image", path);
        VirtualFree(mapped, 0, MEM_RELEASE);
        CloseHandle(file);
        return 0;
    }
    if (!read_exact(file, mapped, file_size, path)) {
        VirtualFree(mapped, 0, MEM_RELEASE);
        CloseHandle(file);
        return 0;
    }
    CloseHandle(file);

    image->base = mapped;
    image->size = file_size;
    image->nt = (IMAGE_NT_HEADERS32 *)(mapped + nt_offset);
    return 1;
}

static int protect_native_code(NativeImage *image, int reject_execution)
{
    IMAGE_SECTION_HEADER *section;
    DWORD old_protect;
    unsigned index;
    int protected_sections = 0;

    if (!reject_execution) return 1;
    section = IMAGE_FIRST_SECTION(image->nt);
    for (index = 0; index < image->nt->FileHeader.NumberOfSections;
         ++index, ++section) {
        DWORD size = section->Misc.VirtualSize;
        if (size == 0) size = section->SizeOfRawData;
        if (size == 0 || section->VirtualAddress >= image->size ||
            size > image->size - section->VirtualAddress) {
            report_error("native section lies outside the image",
                         (const char *)section->Name);
            return 0;
        }
        if ((section->Characteristics & IMAGE_SCN_MEM_EXECUTE) == 0) continue;
        if (!VirtualProtect(
                image->base + section->VirtualAddress, size,
                PAGE_READONLY, &old_protect)) {
            report_error("cannot reject execution from native section",
                         (const char *)section->Name);
            return 0;
        }
        ++protected_sections;
    }
    if (protected_sections == 0) {
        report_error("native image has no executable sections", NULL);
        return 0;
    }
    fprintf(stderr, "readable code-only mode: protected %d native section(s)\n",
            protected_sections);
    fflush(stderr);
    return 1;
}

static int image_contains(const NativeImage *image, DWORD rva, DWORD length)
{
    return rva <= image->size && length <= image->size - rva;
}

static const char *image_string(const NativeImage *image, DWORD rva)
{
    const char *text;
    size_t remaining;

    if (!image_contains(image, rva, 1)) return NULL;
    text = (const char *)image->base + rva;
    remaining = image->size - rva;
    if (memchr(text, '\0', remaining) == NULL) return NULL;
    return text;
}

static HMODULE load_import_module(const char *name, const char *native_dir)
{
    HMODULE module;
    char path[MAX_PATH];
    size_t directory_length;

    module = LoadLibraryA(name);
    if (module != NULL || native_dir == NULL || native_dir[0] == '\0') {
        return module;
    }
    directory_length = strlen(native_dir);
    if (directory_length + 1 + strlen(name) + 1 > sizeof(path)) {
        SetLastError(ERROR_BUFFER_OVERFLOW);
        return NULL;
    }
    memcpy(path, native_dir, directory_length);
    if (directory_length != 0 && path[directory_length - 1] != '\\' &&
        path[directory_length - 1] != '/') {
        path[directory_length++] = '\\';
    }
    strcpy(path + directory_length, name);
    return LoadLibraryExA(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
}

static FARPROC resolve_import(HMODULE module, ULONG_PTR thunk)
{
    if ((thunk & IMAGE_ORDINAL_FLAG32) != 0) {
        return GetProcAddress(module, MAKEINTRESOURCEA(thunk & 0xffffu));
    }
    return GetProcAddress(module, (const char *)(uintptr_t)thunk);
}

static int bind_imports(NativeImage *image, const char *native_dir)
{
    const IMAGE_DATA_DIRECTORY *directory =
        &image->nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    DWORD directory_end;
    DWORD cursor;
    unsigned descriptor_index = 0;

    if (directory->VirtualAddress == 0 || directory->Size == 0) {
        report_error("native image has no import directory", NULL);
        return 0;
    }
    if (!image_contains(image, directory->VirtualAddress, directory->Size)) {
        report_error("native import directory lies outside the image", NULL);
        return 0;
    }
    directory_end = directory->VirtualAddress + directory->Size;
    cursor = directory->VirtualAddress;
    while (cursor + sizeof(IMAGE_IMPORT_DESCRIPTOR) <= directory_end) {
        IMAGE_IMPORT_DESCRIPTOR *descriptor =
            (IMAGE_IMPORT_DESCRIPTOR *)(image->base + cursor);
        const char *dll_name;
        HMODULE module = NULL;
        DWORD thunk_rva;
        DWORD iat_rva;

        if (descriptor->Name == 0 && descriptor->FirstThunk == 0) break;
        dll_name = image_string(image, descriptor->Name);
        if (dll_name == NULL || descriptor->FirstThunk == 0) {
            report_error("malformed native import descriptor", NULL);
            return 0;
        }
        module = load_import_module(dll_name, native_dir);
        if (module == NULL) {
            report_error("cannot load native import module", dll_name);
            return 0;
        }
        thunk_rva = descriptor->OriginalFirstThunk != 0
                        ? descriptor->OriginalFirstThunk
                        : descriptor->FirstThunk;
        iat_rva = descriptor->FirstThunk;
        while (image_contains(image, thunk_rva, sizeof(DWORD)) &&
               image_contains(image, iat_rva, sizeof(DWORD))) {
            DWORD thunk_value = *(DWORD *)(image->base + thunk_rva);
            const char *import_name = NULL;
            FARPROC address;
            ULONG_PTR resolution_key;

            if (thunk_value == 0) break;
            if ((thunk_value & IMAGE_ORDINAL_FLAG32) == 0 &&
                !image_contains(image, thunk_value + 2, 1)) {
                report_error("native import name lies outside the image", dll_name);
                return 0;
            }
            resolution_key = (thunk_value & IMAGE_ORDINAL_FLAG32) != 0
                                 ? thunk_value
                                 : (ULONG_PTR)(image->base + thunk_value + 2);
            if ((thunk_value & IMAGE_ORDINAL_FLAG32) == 0) {
                import_name = (const char *)resolution_key;
            }
            address = host_audio_muted
                          ? resolve_muted_audio_import(dll_name, import_name)
                          : NULL;
            if (address == NULL) {
                address = resolve_import(module, resolution_key);
            }
            if (address == NULL) {
                char detail[512];
                if ((thunk_value & IMAGE_ORDINAL_FLAG32) != 0) {
                    _snprintf_s(detail, sizeof(detail), _TRUNCATE,
                                "%s ordinal %u", dll_name,
                                (unsigned)(thunk_value & 0xffffu));
                } else {
                    _snprintf_s(detail, sizeof(detail), _TRUNCATE,
                                "%s!%s", dll_name,
                                (const char *)image->base + thunk_value + 2);
                }
                report_error("cannot resolve native import", detail);
                return 0;
            }
            *(FARPROC *)(image->base + iat_rva) = address;
            thunk_rva += sizeof(DWORD);
            iat_rva += sizeof(DWORD);
        }
        ++descriptor_index;
        cursor += sizeof(IMAGE_IMPORT_DESCRIPTOR);
    }
    if (descriptor_index == 0) {
        report_error("native import directory is empty", NULL);
        return 0;
    }
    return 1;
}

static int parse_options(int argc, char **argv, int *start, int *pause_before_start,
                         int *trace, int *mute_audio, int *reject_native_code,
                         const char **native_dir,
                         const char **game_command_line,
                         const char **image_path)
{
    char mute_environment[8];
    int index;
    *start = 0;
    *pause_before_start = 0;
    *trace = 0;
    *reject_native_code = 0;
    *mute_audio = GetEnvironmentVariableA(
                      "CAOCAO_MUTE_AUDIO", mute_environment,
                      sizeof(mute_environment)) != 0 &&
                  strcmp(mute_environment, "0") != 0;
    *native_dir = NULL;
    *game_command_line = NULL;
    *image_path = NULL;
    for (index = 1; index < argc; ++index) {
        if (strcmp(argv[index], "--start") == 0) {
            *start = 1;
        } else if (strcmp(argv[index], "--pause-before-start") == 0) {
            *pause_before_start = 1;
        } else if (strcmp(argv[index], "--trace") == 0) {
            *trace = 1;
        } else if (strcmp(argv[index], "--mute") == 0) {
            *mute_audio = 1;
        } else if (strcmp(argv[index], "--reject-native-code") == 0) {
            *reject_native_code = 1;
        } else if (strcmp(argv[index], "--native-dir") == 0) {
            if (++index >= argc) return 0;
            *native_dir = argv[index];
        } else if (strcmp(argv[index], "--game-command-line") == 0) {
            if (++index >= argc) return 0;
            *game_command_line = argv[index];
        } else if (argv[index][0] == '-') {
            report_error("unknown option", argv[index]);
            return 0;
        } else if (*image_path == NULL) {
            *image_path = argv[index];
        } else {
            report_error("multiple native image paths supplied", argv[index]);
            return 0;
        }
    }
    return *image_path != NULL;
}

static int release_bootstrap_executable(void)
{
    typedef LONG (NTAPI *NtUnmapViewOfSectionFunction)(HANDLE, PVOID);
    HMODULE executable = GetModuleHandleA(NULL);
    HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    NtUnmapViewOfSectionFunction unmap_view = ntdll == NULL ? NULL :
        (NtUnmapViewOfSectionFunction)(void *)GetProcAddress(
            ntdll, "NtUnmapViewOfSection");
    LONG status;

    if (executable == NULL || (uintptr_t)executable != PreferredBase ||
        unmap_view == NULL) {
        report_error("bootstrap executable is not at the native image base",
                     NULL);
        return 0;
    }
    status = unmap_view(GetCurrentProcess(), executable);
    if (status < 0) {
        char detail[64];
        _snprintf_s(detail, sizeof(detail), _TRUNCATE,
                    "NTSTATUS 0x%08lx", (unsigned long)status);
        report_error("cannot release bootstrap executable image", detail);
        return 0;
    }
    return 1;
}

__declspec(dllexport) int __cdecl CaocaoHostMain(int argc, char **argv)
{
    NativeImage image;
    const char *native_dir;
    const char *game_command_line;
    const char *image_path;
    int start;
    int pause_before_start;
    int trace;
    int mute_audio;
    int reject_native_code;
    HMODULE resource_module = NULL;
    HMODULE image_module = NULL;
    PVOID trace_handler = NULL;
    char native_module_path[MAX_PATH] = {0};
    int native_module_path_length;
    int result = HostExitOk;

    if (!parse_options(argc, argv, &start, &pause_before_start, &trace,
                       &mute_audio, &reject_native_code,
                       &native_dir, &game_command_line, &image_path)) {
        fputs("usage: caocao_remake IMAGE.bin "
              "[--native-dir DIR] [--pause-before-start] [--trace] "
              "[--game-command-line COMMAND] [--mute] "
              "[--reject-native-code] [--start]\n",
              stderr);
        ExitProcess(HostExitUsage);
    }
    if (native_dir != NULL) {
        native_module_path_length = _snprintf_s(
            native_module_path, sizeof(native_module_path), _TRUNCATE,
            "%s\\Ekd5.exe", native_dir);
        if (native_module_path_length < 0) {
            report_error(
                "cannot construct the native executable path",
                native_dir);
            ExitProcess(HostExitImage);
        }
    }
    if (trace) {
        trace_handler = AddVectoredExceptionHandler(
            1, trace_vectored_exception);
    }
    GhidraSetAudioMuted(mute_audio);
    host_audio_muted = mute_audio;
    if (!release_bootstrap_executable()) ExitProcess(HostExitImage);
    memset(&image, 0, sizeof(image));
    /* Use the canonical section-mapped image. The loader-mapped executable
       remains owned by the Windows loader and may be unmapped while the
       readable runtime is still using its fixed-base data holders. */
    if (!load_native_image(image_path, &image)) {
        ExitProcess(HostExitImage);
    }
    /* A code image loaded with DONT_RESOLVE_DLL_REFERENCES is not a reliable
       HINSTANCE for modern Win32 resource APIs. Load resources separately. */
    resource_module = load_native_resource_module(native_dir);
    if (resource_module == NULL) {
        VirtualFree(image.base, 0, MEM_RELEASE);
        ExitProcess(HostExitImage);
    }
    if (trace) {
        fprintf(stderr, "native-modules image=%p resource=%p error=%lu\n",
                (void *)image_module, (void *)resource_module,
                (unsigned long)GetLastError());
        fflush(stderr);
    }
    GhidraSetNativeModulePath(native_module_path);
    GhidraSetNativeCommandLine(game_command_line);
    if (!bind_imports(&image, native_dir)) {
        result = HostExitImports;
    }
    if (result == HostExitImports) {
        /* bind_imports has already reported the failing import. */
    } else if (!protect_native_code(&image, reject_native_code)) {
        result = HostExitImage;
    } else if (!enter_native_directory(native_dir)) {
        result = HostExitImage;
    } else {
        /* The translated functions expect the original image address, not the
           address of this host executable. */
        GhidraSetNativeImageBase(image.base);
        if (native_dir != NULL && native_dir[0] != '\0') {
            GhidraConfigureAutoDll(native_dir);
        }
        GhidraSetNativeResourceModule(resource_module);
        GhidraSetNativeCommandLine(game_command_line);
        GhidraSetNativeTrace(trace);
        (void)SetUnhandledExceptionFilter(NULL);
        if (pause_before_start) Sleep(10000);
        if (start) {
            __try {
                crt_program_entry();
            } __except (report_native_exception(GetExceptionInformation())) {
                result = HostExitNativeException;
            }
        }
    }
    if (resource_module != NULL && resource_module != image_module) {
        FreeLibrary(resource_module);
    }
    if (image_module != NULL) {
        FreeLibrary(image_module);
    } else {
        VirtualFree(image.base, 0, MEM_RELEASE);
    }
    if (trace_handler != NULL) {
        RemoveVectoredExceptionHandler(trace_handler);
    }
    if (trace) {
        fprintf(stderr, "native-host exit result=%d\n", result);
        fflush(stderr);
    }
    ExitProcess(result);
}
