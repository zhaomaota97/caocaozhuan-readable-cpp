/* Ghidra pseudocode, not original source. Address: 00466548 */

void __fastcall FUN_00466548(int *param_1)

{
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
    switch(*(undefined4 *)(param_1[6] + local_18 * 4)) {
    case 0:
      FUN_00481190(local_14,(uint *)&DAT_00486b30);
      local_34 = 0;
      break;
    case 1:
      FUN_00481190(local_14,(uint *)&DAT_00486ac4);
      local_34 = 1;
      break;
    case 2:
      FUN_00481190(local_14,(uint *)&DAT_00486ad0);
      local_34 = 1;
      break;
    case 3:
      FUN_00481190(local_14,(uint *)&DAT_00486b38);
      local_34 = 2;
      break;
    case 4:
      FUN_00481190(local_14,(uint *)&DAT_00486b40);
      local_34 = 2;
      break;
    case 5:
      FUN_00481190(local_14,(uint *)&DAT_00486b48);
      local_34 = 1;
      break;
    case 6:
      FUN_00481190(local_14,(uint *)&DAT_00486b50);
      local_34 = 1;
      break;
    case 7:
      FUN_00481190(local_14,(uint *)&DAT_00486b68);
      local_34 = 1;
      break;
    case 8:
      FUN_00481190(local_14,(uint *)&DAT_00486b88);
      local_34 = 2;
      break;
    case 9:
      FUN_00481190(local_14,(uint *)&DAT_00486b58);
      local_34 = 1;
      break;
    case 10:
      FUN_00481190(local_14,(uint *)&DAT_00486b70);
      local_34 = 2;
      break;
    case 0xb:
      FUN_00481190(local_14,(uint *)&DAT_00486b60);
      local_34 = 1;
      break;
    case 0xc:
      FUN_00481190(local_14,(uint *)&DAT_00486b80);
      local_34 = 2;
    }
    FUN_004640cd(param_1);
    SendMessageA((HWND)param_1[4],0x101b,local_18,(LPARAM)&local_38);
  }
  return;
}

