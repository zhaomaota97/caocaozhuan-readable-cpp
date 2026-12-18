/* Ghidra pseudocode, not original source. Address: 00466b2d */

int __thiscall FUN_00466b2d(void *this,int param_1,uint param_2,void *param_3,int param_4)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  int extraout_ECX;
  int iVar4;
  int local_14;
  int local_10;
  int local_8;
  
  local_8 = 0;
  uVar2 = FUN_0040d28f(0x4b0770);
  if (param_4 != 0) {
    iVar4 = extraout_ECX;
    for (local_14 = 0; local_14 < 0x10; local_14 = local_14 + 1) {
      uVar1 = FUN_00472c30(&DAT_004aeb68 + (uVar2 & 0xff) * 0x28,
                           CONCAT31((int3)((uint)iVar4 >> 8),(undefined1)local_14));
      *(undefined1 *)(param_1 + local_14 * 8) = uVar1;
      *(undefined1 *)(param_1 + 1 + local_14 * 8) = (undefined1)local_14;
      *(undefined1 *)(param_1 + 2 + local_14 * 8) = 1;
      *(undefined1 *)(param_1 + 3 + local_14 * 8) = 0;
      if (param_3 == (void *)0x0) {
        *(undefined4 *)(param_1 + 4 + local_14 * 8) = 1;
      }
      else {
        uVar3 = FUN_00407907(param_3,*(byte *)(param_1 + local_14 * 8));
        *(uint *)(param_1 + 4 + local_14 * 8) = uVar3;
      }
      iVar4 = param_1;
    }
  }
  for (local_10 = 0; local_10 < 0x10; local_10 = local_10 + 1) {
    if ((*(char *)(param_1 + local_10 * 8) != -1) &&
       ((uVar2 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*(byte *)(param_1 + local_10 * 8) * 0x19)
                             ), (uVar2 & 0xff) == (param_2 & 0xff) || ((param_2 & 0xff) == 0xff))))
    {
      iVar4 = param_1 + local_10 * 8;
      uVar2 = FUN_0041c3c0((int)this);
      FUN_00463d83(this,uVar2,iVar4);
      local_8 = local_8 + 1;
    }
  }
  return local_8;
}

