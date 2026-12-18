#include <windows.h>

#include <stdint.h>
#include <string.h>

void GhidraSetNativeImageBase(void *base);
void Native_004817e0(void);

enum { PreferredBase = 0x00400000 };

int main(int argc, char **argv)
{
    HANDLE file;
    DWORD size;
    DWORD total = 0;
    void *image;
    DWORD copied;

    if (argc < 2) return 2;
    file = CreateFileA(argv[1], GENERIC_READ, FILE_SHARE_READ, NULL,
                       OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) return 2;
    size = GetFileSize(file, NULL);
    image = VirtualAlloc((void *)(uintptr_t)PreferredBase, size,
                         MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
    if (image == NULL) {
        CloseHandle(file);
        return 3;
    }
    while (total < size) {
        if (!ReadFile(file, (uint8_t *)image + total, size - total,
                      &copied, NULL)) {
            CloseHandle(file);
            return 2;
        }
        if (copied == 0) break;
        total += copied;
    }
    CloseHandle(file);
    if (total != size) return 2;
    GhidraSetNativeImageBase(image);
    if (argc < 3 || argv[2][0] != '-' || argv[2][1] != '-') return 0;
    Native_004817e0();
    return 0;
}
