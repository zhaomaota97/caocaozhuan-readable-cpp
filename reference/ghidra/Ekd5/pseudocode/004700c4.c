/* Ghidra pseudocode, not original source. Address: 004700c4 */

void __thiscall
FUN_004700c4(void *this,HWND param_1,uint param_2,undefined1 param_3,undefined1 param_4)

{
  if (param_2 < 0x68) {
    *(uint *)((int)this + 0x24) = param_2;
    *(undefined1 *)((int)this + 0x28) = param_3;
    *(undefined1 *)((int)this + 0x29) = param_4;
    FUN_0046d098(this,0xa7,param_1);
  }
  return;
}

