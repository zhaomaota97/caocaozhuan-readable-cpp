/* Ghidra pseudocode, not original source. Address: 10014ce0 */


float10 __cdecl
FUN_10014ce0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  int iVar1;
  __acrt_ptd *p_Var2;
  int local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  iVar1 = 0;
  do {
    if ((&DAT_1001bee8)[iVar1 * 2] == param_2) {
      local_20 = *(int *)(&UNK_1001beec + iVar1 * 8);
      if (local_20 != 0) {
        local_1c = param_3;
        local_18 = param_4;
        local_14 = param_5;
        local_10 = param_6;
        local_c = param_7;
        local_24 = param_1;
        uStack_8 = param_8;
        FUN_10013b10();
        iVar1 = FUN_1000de00(&local_24);
        if (iVar1 == 0) {
          if (param_1 == 1) {
            p_Var2 = FUN_1000a95b();
            *(undefined4 *)p_Var2 = 0x21;
          }
          else if ((param_1 == 2) || (param_1 == 3)) {
            p_Var2 = FUN_1000a95b();
            *(undefined4 *)p_Var2 = 0x22;
            return (float10)(double)CONCAT44(uStack_8,local_c);
          }
        }
        return (float10)(double)CONCAT44(uStack_8,local_c);
      }
      goto LAB_10014d06;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1d);
  local_20 = 0;
LAB_10014d06:
  FUN_10013b10();
  if (param_1 == 1) {
    p_Var2 = FUN_1000a95b();
    *(undefined4 *)p_Var2 = 0x21;
  }
  else if ((param_1 == 2) || (param_1 == 3)) {
    p_Var2 = FUN_1000a95b();
    *(undefined4 *)p_Var2 = 0x22;
    return (float10)(double)CONCAT44(param_8,param_7);
  }
  return (float10)(double)CONCAT44(param_8,param_7);
}

