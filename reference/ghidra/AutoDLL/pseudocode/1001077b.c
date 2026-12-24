/* Ghidra pseudocode, not original source. Address: 1001077b */


undefined4 __cdecl FUN_1001077b(uint param_1)

{
  __acrt_ptd *p_Var1;
  int iVar2;
  
  if (param_1 == 0xfffffffe) {
    p_Var1 = FUN_1000a946();
    *(undefined4 *)p_Var1 = 0;
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 9;
  }
  else {
    if ((-1 < (int)param_1) && (param_1 < DAT_1001f660)) {
      iVar2 = (param_1 & 0x3f) * 0x38;
      if ((*(byte *)((&DAT_1001f460)[param_1 >> 6] + 0x28 + iVar2) & 1) != 0) {
        return *(undefined4 *)((&DAT_1001f460)[param_1 >> 6] + 0x18 + iVar2);
      }
    }
    p_Var1 = FUN_1000a946();
    *(undefined4 *)p_Var1 = 0;
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 9;
    FUN_1000a7dd();
  }
  return 0xffffffff;
}

