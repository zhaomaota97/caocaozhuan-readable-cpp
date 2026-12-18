/* Ghidra pseudocode, not original source. Address: 0046de9c */

void __thiscall FUN_0046de9c(void *this,int param_1,uint param_2,undefined4 *param_3)

{
  UINT UVar1;
  int local_14;
  UINT local_10;
  int local_c;
  undefined4 *local_8;
  
  if (param_1 == 0x4e) {
    local_8 = param_3;
    if (param_3[2] == 0x100) {
      HideCaret((HWND)*param_3);
    }
  }
  else if (param_1 == 0x111) {
    if (((param_2 & 0xffff) == 0x59d) && (param_2 >> 0x10 == 0x300)) {
      local_10 = GetDlgItemInt(*(HWND *)((int)this + 4),0x59d,&local_c,1);
      FUN_0046e1ac(this,local_10,local_c);
    }
  }
  else if (param_1 == 0x115) {
    UVar1 = GetDlgItemInt(*(HWND *)((int)this + 4),0x59d,&local_14,1);
    FUN_0046e1ac(this,UVar1,local_14);
  }
  (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return;
}

