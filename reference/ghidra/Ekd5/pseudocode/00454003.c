/* Ghidra pseudocode, not original source. Address: 00454003 */

undefined1 * __fastcall FUN_00454003(void *param_1)

{
  int iVar1;
  HWND pHVar2;
  int iVar3;
  char local_18;
  undefined1 local_17;
  tagRECT local_14;
  
  if ((DAT_004b5de4 & 1) == 0) {
    DAT_004b5de4 = DAT_004b5de4 | 1;
    FUN_0045f710(&DAT_004b4248);
    FUN_00481100(0x45418a);
  }
  iVar3 = *(int *)((int)param_1 + 0x1b70);
  iVar1 = *(int *)((int)param_1 + 0x1b74);
  FUN_0045f710(&local_18);
  GetClientRect(DAT_004b6a68,&local_14);
  if ((((iVar3 < *(int *)((int)param_1 + 0x3c)) || (iVar1 < *(int *)((int)param_1 + 0x40))) ||
      (*(int *)((int)param_1 + 0x3c) + *(int *)((int)param_1 + 0x14) <= iVar3)) ||
     (*(int *)((int)param_1 + 0x40) + *(int *)((int)param_1 + 0x18) <= iVar1)) {
    local_18 = -1;
    local_17 = 0xff;
  }
  else if ((iVar3 < local_14.right) && (iVar1 < local_14.bottom)) {
    pHVar2 = GetActiveWindow();
    if (DAT_004b6a68 == pHVar2) {
      local_18 = (char)(((iVar3 - *(int *)((int)param_1 + 0x3c)) + *(int *)((int)param_1 + 4)) /
                       0x30);
      local_17 = (undefined1)
                 (((iVar1 - *(int *)((int)param_1 + 0x40)) + *(int *)((int)param_1 + 8)) / 0x30);
    }
    else {
      local_18 = -1;
      local_17 = 0xff;
    }
  }
  else {
    local_18 = -1;
    local_17 = 0xff;
  }
  if (*(char *)((int)param_1 + 0x54) == -1) {
    DAT_004b4248 = -1;
  }
  iVar3 = FUN_0043b420(&DAT_004b4248,&local_18);
  if (iVar3 == 0) {
    if (DAT_004b4248 != -1) {
      FUN_0045461c(param_1);
    }
    FUN_004065a0(&DAT_004b4248,&local_18);
    FUN_0041e5db();
    FUN_004544d3(param_1,(byte *)&DAT_004b4248);
    FUN_0041e5f6();
  }
  return &DAT_004b4248;
}

