/* Ghidra pseudocode, not original source. Address: 004654e1 */

void __fastcall FUN_004654e1(int *param_1)

{
  int iVar1;
  LPARAM lParam;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  uint *local_2c;
  WPARAM local_18;
  uint local_14 [4];
  
  local_38 = 0xf;
  local_2c = local_14;
  for (local_18 = 0; (int)local_18 < (int)(uint)*(byte *)(param_1 + 5); local_18 = local_18 + 1) {
    local_30 = (**(code **)(*param_1 + 0x14))(local_18);
    iVar1 = *(int *)(param_1[6] + local_18 * 4);
    if (iVar1 == 0) {
      FUN_00481190(local_14,(uint *)&DAT_00486b90);
      local_34 = 0;
    }
    else if (iVar1 == 1) {
      FUN_00481190(local_14,(uint *)&DAT_00486b98);
      local_34 = 2;
    }
    else if (iVar1 == 2) {
      FUN_00481190(local_14,(uint *)&DAT_00486ba0);
      local_34 = 1;
    }
    SendMessageA((HWND)param_1[4],0x101b,local_18,(LPARAM)&local_38);
  }
  FUN_004640cd(param_1);
  lParam = FUN_0045f670((undefined4 *)&DAT_00492e0c);
  SendMessageA((HWND)param_1[4],0x1003,1,lParam);
  return;
}

