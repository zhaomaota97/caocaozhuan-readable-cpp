/* Ghidra pseudocode, not original source. Address: 0041aa4d */

void __thiscall FUN_0041aa4d(void *this,int param_1)

{
  int iVar1;
  LRESULT LVar2;
  uint uVar3;
  undefined4 local_108;
  uint local_104;
  tagRECT local_e8;
  CHAR local_d8 [204];
  WPARAM local_c;
  UINT local_8;
  
  local_e8.left = *(int *)(param_1 + 0x1c);
  local_e8.top = *(LONG *)(param_1 + 0x20);
  local_e8.right = *(int *)(param_1 + 0x24);
  local_e8.bottom = *(LONG *)(param_1 + 0x28);
  (**(code **)(*(int *)this + 0x18))(param_1);
  local_108 = 1;
  for (local_c = 0; (int)local_c < (int)(uint)*(byte *)((int)this + 0x14); local_c = local_c + 1) {
    SendMessageA(*(HWND *)((int)this + 0x10),0x1019,local_c,(LPARAM)&local_108);
    uVar3 = local_104 & 3;
    if (uVar3 == 0) {
      local_8 = 0x8024;
    }
    else if (uVar3 == 1) {
      local_8 = 0x8026;
    }
    else if (uVar3 == 2) {
      local_8 = 0x8025;
    }
    else {
      local_8 = 0x8024;
    }
    LVar2 = SendMessageA(*(HWND *)((int)this + 0x10),0x101d,local_c,0);
    local_e8.right = local_e8.left + -5 + LVar2;
    local_e8.left = local_e8.left + 5;
    iVar1 = *(int *)(*(int *)((int)this + 0x18) + local_c * 4);
    if (iVar1 == 0) {
      wsprintfA(local_d8,s_No__2d_0048b578,*(int *)(param_1 + 8) + 1);
    }
    else if (iVar1 == 1) {
      if (*(int *)((int)this + *(int *)(param_1 + 8) * 4 + 0x50) < 1) {
        wsprintfA(local_d8,&DAT_0048b588);
      }
      else {
        wsprintfA(local_d8,s_Lv__2d_0048b580,
                  *(undefined4 *)((int)this + *(int *)(param_1 + 8) * 4 + 0x50));
      }
    }
    else if (iVar1 == 2) {
      wsprintfA(local_d8,&DAT_0048b58c,(int)this + *(int *)(param_1 + 8) * 0x32 + 0x78);
    }
    FUN_00464d62(this,param_1,local_d8,&local_e8,local_8);
    local_e8.left = local_e8.right + 5;
  }
  return;
}

