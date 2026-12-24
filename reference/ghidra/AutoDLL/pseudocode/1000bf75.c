/* Ghidra pseudocode, not original source. Address: 1000bf75 */


/* Library Function - Single Match
    ___acrt_lock
   
   Library: Visual Studio 2019 Release */

void __cdecl ___acrt_lock(int param_1)

{
  EnterCriticalSection((LPCRITICAL_SECTION)(&DAT_1001f668 + param_1 * 0x18));
  return;
}

