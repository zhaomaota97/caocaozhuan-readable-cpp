/* Ghidra pseudocode, not original source. Address: 004429f9 */

undefined4 __thiscall FUN_004429f9(void *this,byte param_1,uint param_2,byte param_3)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  
  if (((param_2 == 0xff) || (0x67 < param_2)) || (2 < param_1)) {
    uVar2 = 0;
  }
  else {
    cVar1 = FUN_00418c90((int)this);
    if ((cVar1 == '\0') || (*(int *)this == 0xffff)) {
      uVar2 = 0;
    }
    else {
      if (param_2 == 0) {
        FUN_00407fe7(&DAT_004a1b68 + *(int *)this * 0x48,param_1,0);
      }
      else if (param_2 == 1) {
        FUN_00407dc4(&DAT_004a1b68 + *(int *)this * 0x48,param_1);
      }
      else {
        FUN_00407dec(&DAT_004a1b68 + *(int *)this * 0x48,
                     CONCAT31((int3)((uint)extraout_EDX >> 8),param_1),param_2,param_3);
      }
      FUN_00479a01(*(uint *)this);
      uVar2 = 1;
    }
  }
  return uVar2;
}

