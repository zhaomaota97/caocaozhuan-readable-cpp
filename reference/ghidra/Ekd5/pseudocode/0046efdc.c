/* Ghidra pseudocode, not original source. Address: 0046efdc */

void __thiscall FUN_0046efdc(void *this,int param_1)

{
  *(int *)((int)this + 0x278) = param_1;
  if (param_1 == 0) {
    FUN_0046d098(this,0x151,DAT_004b6a68);
  }
  else {
    *(undefined4 *)((int)this + 0x44) = 0x100000d;
    FUN_0046d098(this,0x152,DAT_004b6a68);
  }
  return;
}

