/* Ghidra pseudocode, not original source. Address: 0045bba0 */

void __thiscall FUN_0045bba0(void *this,byte param_1,undefined1 param_2)

{
  undefined4 extraout_ECX;
  
  *(undefined4 *)((int)this + 0x34) = 0;
  *(undefined4 *)((int)this + 0x38) = 0;
  *(undefined4 *)((int)this + 0x3c) = 0;
  *(undefined4 *)((int)this + 0x40) = 0;
  FUN_0045f650((void *)((int)this + 0x24),0);
  FUN_0045ba9e((void *)((int)this + 0x24),0xff);
  FUN_0045b930((void *)((int)this + 0x24),param_1,CONCAT31((int3)((uint)extraout_ECX >> 8),param_2))
  ;
  return;
}

