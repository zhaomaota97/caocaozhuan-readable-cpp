/* Ghidra pseudocode, not original source. Address: 0040995f */

undefined4 __thiscall FUN_0040995f(void *this,undefined4 *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  if ((*(int *)((int)this + 0x18) != 0) && (iVar1 = *(int *)this, *(short *)(iVar1 + 0xe) == 8)) {
    *(int *)(iVar1 + 4) = param_2;
    *(int *)(iVar1 + 8) = -param_3;
    *(int *)(iVar1 + 0x14) = ((int)(param_2 + 3 + (param_2 + 3 >> 0x1f & 3U)) >> 2) * 4 * param_3;
    iVar2 = FUN_004099f5(this,param_1);
    if (iVar2 != 0) {
      return 1;
    }
    *(undefined4 *)(iVar1 + 4) = 0;
    *(undefined4 *)(iVar1 + 8) = 0;
    *(undefined4 *)(iVar1 + 0x14) = 0;
  }
  return 0;
}

