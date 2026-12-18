/* Ghidra pseudocode, not original source. Address: 0047a3cc */

void __fastcall FUN_0047a3cc(int *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  HWND pHVar2;
  int iVar3;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  uint *local_2c;
  WPARAM local_18;
  uint local_14 [4];
  
  bVar1 = FUN_0040b922();
  param_1[0x15] = CONCAT31(extraout_var,bVar1);
  iVar3 = 1;
  pHVar2 = GetDlgItem((HWND)param_1[3],0x409);
  FUN_0041b8cf(pHVar2,iVar3);
  param_1[0x16] = 1;
  FUN_004623a6((HWND)param_1[3],(HWND)param_1[0x14]);
  local_38 = 0xf;
  local_2c = local_14;
  for (local_18 = 0; (int)local_18 < (int)(uint)*(byte *)(param_1 + 5); local_18 = local_18 + 1) {
    local_30 = (**(code **)(*param_1 + 0x14))(local_18);
    switch(*(undefined4 *)(param_1[6] + local_18 * 4)) {
    case 0:
      FUN_00481190(local_14,(uint *)&DAT_00486ab0);
      local_34 = 0;
      break;
    case 1:
      FUN_00481190(local_14,(uint *)&DAT_00486ab8);
      local_34 = 2;
      break;
    case 2:
      FUN_00481190(local_14,(uint *)&DAT_00486ac4);
      local_34 = 1;
      break;
    case 3:
      FUN_00481190(local_14,(uint *)&DAT_00486ad0);
      local_34 = 1;
      break;
    case 4:
      FUN_00481190(local_14,(uint *)&DAT_00486ad8);
      local_34 = 2;
      break;
    case 5:
      FUN_00481190(local_14,(uint *)&DAT_00486adc);
      local_34 = 2;
      break;
    case 6:
      FUN_00481190(local_14,(uint *)&DAT_00486ae8);
      local_34 = 1;
      break;
    case 7:
      FUN_00481190(local_14,(uint *)&DAT_00486af8);
      local_34 = 1;
      break;
    case 8:
      FUN_00481190(local_14,(uint *)&DAT_00486b08);
      local_34 = 1;
      break;
    case 9:
      FUN_00481190(local_14,(uint *)&DAT_00486b18);
      local_34 = 1;
      break;
    case 10:
      FUN_00481190(local_14,(uint *)PTR_DAT_00486b28);
      local_34 = 1;
    }
    SendMessageA((HWND)param_1[4],0x101b,local_18,(LPARAM)&local_38);
  }
  if (param_1[0x15] == 0) {
    iVar3 = 0;
    pHVar2 = GetDlgItem((HWND)param_1[3],0x409);
    ShowWindow(pHVar2,iVar3);
    iVar3 = 0;
    pHVar2 = GetDlgItem((HWND)param_1[3],0x413);
    ShowWindow(pHVar2,iVar3);
  }
  FUN_0046436d((int)param_1);
  FUN_00479d12(param_1);
  return;
}

