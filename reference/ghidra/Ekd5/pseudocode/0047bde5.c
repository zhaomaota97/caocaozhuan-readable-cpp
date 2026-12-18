/* Ghidra pseudocode, not original source. Address: 0047bde5 */

void __cdecl FUN_0047bde5(HWND param_1,int param_2)

{
  int iVar1;
  int iVar2;
  DWORD dwStyle;
  int *piVar3;
  LONG *pLVar4;
  BOOL bMenu;
  LONG local_68 [8];
  int local_48 [4];
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  tagRECT local_14;
  
  local_14.left = 0;
  local_14.top = 0;
  iVar2 = FUN_00455d83((undefined4 *)&DAT_004b4250);
  if (iVar2 == 0) {
    local_14.right = FUN_00455e44(0x4b4250);
    local_14.right = local_14.right + -1;
    local_14.bottom = FUN_00455e6b(0x4b4250);
    local_14.bottom = local_14.bottom + -1;
    bMenu = 1;
    dwStyle = GetWindowLongA(param_1,-0x10);
    AdjustWindowRect(&local_14,dwStyle,bMenu);
    *(LONG *)(param_2 + 0x18) = (local_14.right - local_14.left) + 1;
    *(LONG *)(param_2 + 0x1c) = (local_14.bottom - local_14.top) + 1;
    *(LONG *)(param_2 + 8) = (local_14.right - local_14.left) + 1;
    *(LONG *)(param_2 + 0xc) = (local_14.bottom - local_14.top) + 1;
    *(undefined4 *)(param_2 + 0x20) = *(undefined4 *)(param_2 + 8);
    *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)(param_2 + 0xc);
  }
  else {
    piVar3 = FUN_0047b75a(local_48);
    local_38 = *piVar3;
    local_34 = piVar3[1];
    local_30 = piVar3[2];
    local_2c = piVar3[3];
    local_14.left = local_38;
    local_14.top = local_34;
    local_14.right = local_30;
    local_14.bottom = local_2c;
    pLVar4 = FUN_0047bac7(local_68);
    iVar2 = pLVar4[1];
    iVar1 = pLVar4[3];
    *(LONG *)(param_2 + 0x18) = pLVar4[2] - *pLVar4;
    *(int *)(param_2 + 0x1c) = (iVar1 - iVar2) + 1;
    *(LONG *)(param_2 + 8) = local_14.right - local_14.left;
    *(LONG *)(param_2 + 0xc) = (local_14.bottom - local_14.top) + 1;
    *(LONG *)(param_2 + 0x10) = local_14.left;
    *(LONG *)(param_2 + 0x14) = local_14.top;
    *(undefined4 *)(param_2 + 0x20) = *(undefined4 *)(param_2 + 8);
    *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)(param_2 + 0xc);
  }
  return;
}

