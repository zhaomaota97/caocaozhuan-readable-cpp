/* Ghidra pseudocode, not original source. Address: 00403a85 */

uint __thiscall FUN_00403a85(void *this,uint param_1)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  int iVar4;
  undefined3 extraout_var;
  uint uVar5;
  undefined4 extraout_EDX;
  int local_10;
  
  bVar1 = FUN_004065d0(*(int *)((int)this + 8));
  iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + iVar4 * 0x48));
  bVar3 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  if (CONCAT31(extraout_var,bVar3) == 0) {
    uVar5 = 0;
  }
  else {
    if ((*(int *)((int)this + (param_1 & 0xff) * 4 + 0x84) == 0) &&
       (*(int *)((int)this + (param_1 & 0xff) * 4 + 0x254) == 0)) {
      local_10 = 1;
    }
    else {
      local_10 = 4;
      if (bVar1 < bVar2) {
        local_10 = 3;
      }
    }
    iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
    uVar5 = FUN_004072bd(&DAT_004a1b68 + iVar4 * 0x48,extraout_EDX);
    uVar5 = ((uVar5 & 0xff) * local_10) / 10;
  }
  return uVar5;
}

