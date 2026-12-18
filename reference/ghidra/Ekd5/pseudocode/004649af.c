/* Ghidra pseudocode, not original source. Address: 004649af */

void __thiscall FUN_004649af(void *this,undefined4 param_1)

{
  uint uVar1;
  tagRECT local_30;
  int local_20;
  uint local_1c;
  int local_18;
  tagRECT local_14;
  
  GetClientRect(*(HWND *)((int)this + 0x10),&local_30);
  FUN_00464239(this,&local_14);
  local_18 = local_14.bottom - local_14.top;
  local_1c = FUN_0046400e((int)this);
  local_20 = local_1c + ((local_30.bottom - local_14.top) + -1 + local_18) / local_18;
  for (; (int)local_1c < local_20; local_1c = local_1c + 1) {
    uVar1 = (int)local_1c >> 0x1f;
    FUN_004646af(this,param_1,local_1c,
                 *(int *)((int)this + (((local_1c ^ uVar1) - uVar1 & 1 ^ uVar1) - uVar1) * 4 + 0x28)
                );
  }
  return;
}

