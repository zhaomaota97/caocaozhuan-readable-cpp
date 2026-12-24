/* Ghidra pseudocode, not original source. Address: 100036a2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_100036a2(int param_1)

{
  bool bVar1;
  undefined4 in_EAX;
  undefined3 extraout_var;
  uint uVar3;
  int iVar2;
  
  if (DAT_1001f251 != '\0') {
    return CONCAT31((int3)((uint)in_EAX >> 8),1);
  }
  if ((param_1 != 0) && (param_1 != 1)) {
                    /* WARNING: Subroutine does not return */
    FUN_1000380b();
  }
  bVar1 = ___scrt_is_ucrt_dll_in_use();
  iVar2 = CONCAT31(extraout_var,bVar1);
  if ((iVar2 == 0) || (param_1 != 0)) {
    _DAT_1001f254 = 0xffffffff;
    _DAT_1001f258 = 0xffffffff;
    _DAT_1001f25c = 0xffffffff;
    _DAT_1001f260 = 0xffffffff;
    _DAT_1001f264 = 0xffffffff;
    _DAT_1001f268 = 0xffffffff;
LAB_10003715:
    DAT_1001f251 = '\x01';
    uVar3 = CONCAT31((int3)((uint)iVar2 >> 8),1);
  }
  else {
    uVar3 = __initialize_onexit_table((int *)&DAT_1001f254);
    if (uVar3 == 0) {
      uVar3 = __initialize_onexit_table((int *)&DAT_1001f260);
      iVar2 = 0;
      if (uVar3 == 0) goto LAB_10003715;
    }
    uVar3 = uVar3 & 0xffffff00;
  }
  return uVar3;
}

