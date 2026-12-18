/* Ghidra pseudocode, not original source. Address: 00409620 */

void __thiscall FUN_00409620(void *this,uint param_1,undefined1 param_2)

{
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x2f) = param_2;
  return;
}

