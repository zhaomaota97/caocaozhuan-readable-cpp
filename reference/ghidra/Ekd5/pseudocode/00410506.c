/* Ghidra pseudocode, not original source. Address: 00410506 */

undefined4 __thiscall FUN_00410506(void *this,short *param_1)

{
  undefined4 uVar1;
  
  if (param_1 == (short *)0x0) {
    uVar1 = 0x400;
  }
  else {
    *(int *)((int)this + 4) = (int)*param_1;
    *(int *)((int)this + 8) = (int)param_1[1];
    *(short *)((int)this + 0x10) = param_1[2];
    *(int *)((int)this + 0x14) = (int)param_1[3];
    *(int *)((int)this + 0x24) = (int)param_1[4];
    uVar1 = 10;
  }
  return uVar1;
}

