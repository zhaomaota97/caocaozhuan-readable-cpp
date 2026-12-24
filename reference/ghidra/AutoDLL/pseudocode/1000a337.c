/* Ghidra pseudocode, not original source. Address: 1000a337 */


/* WARNING: Function: __EH_prolog3 replaced with injection: EH_prolog3 */
/* WARNING: Function: __EH_epilog3 replaced with injection: EH_epilog3 */
/* WARNING: Unable to track spacebase fully for stack */

__acrt_ptd * FUN_1000a337(void)

{
  __acrt_ptd *p_Var1;
  DWORD DVar2;
  int *piVar3;
  int *piVar4;
  int iStack_24;
  undefined1 auStack_20 [24];
  undefined4 local_8;
  undefined4 uStack_4;
  
  uStack_4 = 0;
  local_8 = 0x1000a343;
  piVar4 = (int *)auStack_20;
  if (DAT_1001f428 != '\0') {
    local_8 = 0;
    if (DAT_1001e0d0 != -1) {
      piVar4 = &iStack_24;
      iStack_24 = DAT_1001e0d0;
      p_Var1 = (__acrt_ptd *)FUN_1000d891();
      if (p_Var1 != (__acrt_ptd *)0x0) {
        if (p_Var1 == (__acrt_ptd *)0xffffffff) {
          p_Var1 = (__acrt_ptd *)0x0;
        }
        goto LAB_1000a3b6;
      }
    }
    piVar4[-1] = 0x1000a375;
    p_Var1 = FUN_1000a1af();
    goto LAB_1000a3b6;
  }
  piVar3 = &iStack_24;
  iStack_24 = 0x1000a37f;
  DVar2 = GetLastError();
  local_8 = 1;
  if (DAT_1001e0d0 == -1) {
LAB_1000a3a8:
    piVar3[-1] = 0x1000a3ad;
    p_Var1 = FUN_1000a1af();
  }
  else {
    piVar3[-1] = DAT_1001e0d0;
    piVar3[-2] = 0x1000a398;
    p_Var1 = (__acrt_ptd *)FUN_1000d89e(piVar3[-1]);
    if (p_Var1 == (__acrt_ptd *)0x0) goto LAB_1000a3a8;
    if (p_Var1 == (__acrt_ptd *)0xffffffff) {
      p_Var1 = (__acrt_ptd *)0x0;
    }
  }
  piVar3[-1] = DVar2;
  piVar4 = piVar3 + -2;
  piVar3[-2] = 0x1000a3b6;
  SetLastError(piVar3[-1]);
LAB_1000a3b6:
  piVar4[-1] = 0x1000a3bd;
  return p_Var1;
}

