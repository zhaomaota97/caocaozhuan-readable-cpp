/* Ghidra pseudocode, not original source. Address: 00417c84 */

undefined4 __thiscall FUN_00417c84(void *this,uint *param_1)

{
  DWORD DVar1;
  int iVar2;
  LPCSTR pCVar3;
  int local_30;
  undefined2 local_28 [8];
  DWORD local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048513c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(&local_14);
  local_8 = 0;
  iVar2 = FUN_00418f5c(&local_14,param_1,1);
  if (iVar2 == 0) {
    pCVar3 = (LPCSTR)FUN_00418ed4(param_1);
    FUN_004190bb(&local_14,pCVar3);
  }
  for (local_30 = 0; local_30 < 0x73; local_30 = local_30 + 1) {
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2044),4);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2048),1);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2049),1);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x204c),4);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2050),1);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2052),2);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2054),1);
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 0x40 + 0x2055),1);
  }
  FUN_0041927d(&local_14,(LPCVOID)((int)this + 0x3d10),0x181);
  FUN_0041927d(&local_14,(LPCVOID)((int)this + 0x3d0e),1);
  FUN_0041927d(&local_14,(LPCVOID)((int)this + 0x3d0f),1);
  FUN_0041927d(&local_14,(LPCVOID)((int)this + 0x3d04),8);
  for (local_30 = 0; local_30 < 0x800; local_30 = local_30 + 1) {
    FUN_0041927d(&local_14,(LPCVOID)((int)this + local_30 * 4 + 0x38),4);
  }
  FUN_0041927d(&local_14,(LPCVOID)((int)this + 0x2038),4);
  FUN_0041927d(&local_14,(LPCVOID)((int)this + 0x203c),4);
  local_18 = FUN_00410470(this,local_28);
  local_18 = FUN_0041927d(&local_14,local_28,local_18);
  FUN_004192c5(&local_14);
  DVar1 = local_18;
  local_8 = 0xffffffff;
  FUN_00418f49(&local_14);
  ExceptionList = local_10;
  return DVar1;
}

