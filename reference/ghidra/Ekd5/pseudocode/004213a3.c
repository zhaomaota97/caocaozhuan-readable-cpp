/* Ghidra pseudocode, not original source. Address: 004213a3 */

uint __thiscall FUN_004213a3(void *this,uint param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  bool bVar4;
  int iVar5;
  undefined3 extraout_var;
  uint uVar6;
  undefined4 extraout_EDX;
  int local_10;
  
  local_10 = 0;
  bVar1 = FUN_004065d0(*(int *)((int)this + 4));
  iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
  bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + iVar5 * 0x48));
  cVar3 = FUN_00425ab0((int)(&DAT_004af4c0 + (uint)*(byte *)this * 0x46));
  bVar4 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
  if (CONCAT31(extraout_var,bVar4) == 0) {
    uVar6 = 0;
  }
  else {
    if ((((cVar3 == '\0') && (*(int *)((int)this + (param_1 & 0xff) * 4 + 0x84) != 0)) &&
        (local_10 = 4, bVar1 <= bVar2)) && (bVar1 < bVar2)) {
      local_10 = 3;
    }
    iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
    uVar6 = FUN_004072bd(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX);
    uVar6 = ((uVar6 & 0xff) * local_10) / 10;
  }
  return uVar6;
}

