/* Ghidra pseudocode, not original source. Address: 00410470 */

undefined4 __thiscall FUN_00410470(void *this,undefined2 *param_1)

{
  undefined4 uVar1;
  
  if (param_1 == (undefined2 *)0x0) {
    uVar1 = 0x400;
  }
  else {
    *param_1 = *(undefined2 *)((int)this + 4);
    param_1[1] = *(undefined2 *)((int)this + 8);
    param_1[2] = *(undefined2 *)((int)this + 0x10);
    param_1[3] = *(undefined2 *)((int)this + 0x14);
    param_1[4] = *(undefined2 *)((int)this + 0x24);
    uVar1 = 10;
  }
  return uVar1;
}

