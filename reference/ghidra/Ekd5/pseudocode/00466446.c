/* Ghidra pseudocode, not original source. Address: 00466446 */

uint __thiscall FUN_00466446(void *this,undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  char cVar3;
  uint local_8;
  
  iVar2 = FUN_00463f9c(this,param_1);
  bVar1 = FUN_00425ad0((int)(&DAT_004af4c0 + iVar2 * 0x46));
  local_8 = (uint)bVar1;
  cVar3 = '1';
  iVar2 = FUN_0045f670(*(undefined4 **)((int)this + 0x50));
  iVar2 = FUN_00407a09(&DAT_004a1b68 + iVar2 * 0x48,extraout_EDX,cVar3);
  if (iVar2 != 0) {
    cVar3 = '1';
    iVar2 = FUN_0045f670(*(undefined4 **)((int)this + 0x50));
    bVar1 = FUN_00407af2(&DAT_004a1b68 + iVar2 * 0x48,extraout_EDX_00,cVar3);
    local_8 = local_8 / bVar1;
  }
  return local_8;
}

