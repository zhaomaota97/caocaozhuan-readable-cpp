#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <stddef.h>

__declspec(dllimport) int __cdecl CaocaoHostMain(int argc, char **argv);

/* Keep the complete original-image address range owned by this bootstrap
   executable until CaocaoHostMain unmaps it. Otherwise the Windows loader can
   place locale data and private loader allocations over 0x00400000 before the
   entry point runs, making a relocation-free native image impossible to map. */
volatile unsigned char native_address_guard[0x01000000];

int main(int argc, char **argv)
{
    native_address_guard[0] = 0;
    return CaocaoHostMain(argc, argv);
}
