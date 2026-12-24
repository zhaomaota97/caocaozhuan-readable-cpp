/* Ghidra pseudocode, not original source. Address: 100106a4 */


void __cdecl FUN_100106a4(uint param_1)

{
  EnterCriticalSection
            ((LPCRITICAL_SECTION)((param_1 & 0x3f) * 0x38 + (&DAT_1001f460)[(int)param_1 >> 6]));
  return;
}

