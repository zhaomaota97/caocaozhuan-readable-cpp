/* Ghidra pseudocode, not original source. Address: 0047753d */

void __thiscall FUN_0047753d(void *this,HWND param_1,byte param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  HWND pHVar4;
  undefined4 extraout_EDX;
  undefined1 uVar5;
  undefined1 uVar6;
  
  if (param_2 < 3) {
    uVar1 = FUN_00409680(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,
                         CONCAT31((int3)((uint)this >> 8),param_2));
    uVar2 = FUN_004095e0(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,
                         CONCAT31((int3)((uint)uVar1 >> 8),param_2));
    uVar6 = (undefined1)uVar1;
    uVar5 = (undefined1)uVar2;
    uVar3 = FUN_004065f0(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,
                         CONCAT31((int3)((uint)extraout_EDX >> 8),param_2));
    uVar3 = uVar3 & 0xff;
    pHVar4 = GetParent(param_1);
    FUN_0040bef7(pHVar4,uVar3,uVar5,uVar6);
  }
  return;
}

