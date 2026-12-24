/* Ghidra pseudocode, not original source. Address: 10010500 */


byte __cdecl FUN_10010500(uint param_1)

{
  __acrt_ptd *p_Var1;
  
  if (param_1 == 0xfffffffe) {
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 9;
  }
  else {
    if ((-1 < (int)param_1) && (param_1 < DAT_1001f660)) {
      return *(byte *)((&DAT_1001f460)[param_1 >> 6] + 0x28 + (param_1 & 0x3f) * 0x38) & 0x40;
    }
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 9;
    FUN_1000a7dd();
  }
  return 0;
}

