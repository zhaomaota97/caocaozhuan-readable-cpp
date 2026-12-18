/* Ghidra pseudocode, not original source. Address: 004701fb */

undefined4 __thiscall FUN_004701fb(void *this,undefined4 param_1,undefined4 param_2,HWND param_3)

{
  undefined4 uVar1;
  
  *(undefined4 *)((int)this + 0xc) = param_1;
  *(undefined4 *)((int)this + 0x10) = param_2;
  *(undefined4 *)((int)this + 0x14) = 0;
  FUN_004730f0(this,0);
  uVar1 = FUN_0046d0c8(this,0x14e,param_3);
  *(undefined4 *)((int)this + 4) = uVar1;
  return *(undefined4 *)((int)this + 4);
}

