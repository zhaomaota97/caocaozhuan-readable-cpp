/* Ghidra pseudocode, not original source. Address: 0047024b */

void __thiscall FUN_0047024b(void *this,undefined4 param_1)

{
  undefined1 uVar1;
  undefined3 extraout_var;
  
  uVar1 = FUN_00470664((int)this);
  if (CONCAT31(extraout_var,uVar1) != 0) {
    *(undefined4 *)((int)this + 0x14) = param_1;
  }
  return;
}

