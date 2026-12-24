/* Ghidra pseudocode, not original source. Address: 10006508 */


bool __thiscall FUN_10006508(void *this,uint param_1,int param_2)

{
  uint uVar1;
  bool bVar2;
  void *local_8;
  
  if (param_1 < 0x40000000) {
    uVar1 = param_1 << 2;
    if (((*(int *)((int)this + 0x404) == 0) && (uVar1 < 0x401)) ||
       (uVar1 <= *(uint *)((int)this + 0x400))) {
      bVar2 = true;
    }
    else {
      local_8 = this;
      local_8 = FUN_1000a9c0(uVar1);
      bVar2 = local_8 != (LPVOID)0x0;
      if (bVar2) {
        FUN_10007556((void *)((int)this + 0x404),&local_8);
        *(uint *)((int)this + 0x400) = uVar1;
      }
      FUN_1000a970(local_8);
    }
  }
  else {
    *(undefined1 *)(param_2 + 0x1c) = 1;
    *(undefined4 *)(param_2 + 0x18) = 0xc;
    bVar2 = false;
  }
  return bVar2;
}

