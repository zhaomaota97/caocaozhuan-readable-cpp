/* Ghidra pseudocode, not original source. Address: 0044268c */

void __thiscall FUN_0044268c(void *this,byte param_1,byte param_2)

{
  int iVar1;
  byte local_8 [4];
  
  FUN_00418cd0(local_8,param_1,param_2);
  iVar1 = FUN_004401a8(this,local_8);
  if (iVar1 == 0) {
    if ((param_1 < DAT_004b422c) && (param_2 < DAT_004b422d)) {
      *(byte *)((int)this + 9) = param_1;
      *(byte *)((int)this + 10) = param_2;
      *(undefined1 *)((int)this + 8) = 0xff;
    }
  }
  else {
    *(byte *)((int)this + 9) = param_1;
    *(byte *)((int)this + 10) = param_2;
    *(undefined1 *)((int)this + 8) = 0xff;
  }
  return;
}

