/* Ghidra pseudocode, not original source. Address: 0046f982 */

void __thiscall
FUN_0046f982(void *this,HWND param_1,undefined4 param_2,undefined4 param_3,uint param_4,
            undefined4 param_5)

{
  *(undefined4 *)((int)this + 0xc) = param_5;
  *(undefined4 *)((int)this + 0x10) = param_2;
  *(undefined4 *)((int)this + 0x14) = param_3;
  FUN_0046d098(this,param_4,param_1);
  return;
}

