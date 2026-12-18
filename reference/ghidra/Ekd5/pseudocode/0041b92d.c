/* Ghidra pseudocode, not original source. Address: 0041b92d */

void __cdecl FUN_0041b92d(HWND param_1)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  HWND pHVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar5;
  BOOL BVar6;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  uint local_c;
  
  for (local_c = 0; local_c < 5; local_c = local_c + 1) {
    FUN_0041b8ef(param_1,*(int *)(&DAT_0048b4d0 + local_c * 8),
                 (ushort)*(undefined4 *)(&DAT_0048b4d4 + local_c * 8));
  }
  for (local_c = 0; local_c < 3; local_c = local_c + 1) {
    pHVar4 = GetDlgItem(param_1,*(int *)(&DAT_0048b4f8 + local_c * 4));
    bVar1 = FUN_0041b8af(pHVar4);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      FUN_0041c2f0(&DAT_004b0770,(undefined1)local_c);
      break;
    }
  }
  local_c = 0;
  do {
    if (2 < local_c) {
LAB_0041ba08:
      uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
      if ((uVar3 & 0x1000) == 0) {
        FUN_00474652((undefined4 *)&DAT_004b69b0);
      }
      uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
      if ((uVar3 & 0x2000) == 0) {
        FUN_00474619(0x4b69b8);
      }
      bVar2 = FUN_0041c2b0(0x4b0770);
      FUN_004745fe(&DAT_004b69b8,(uint)bVar2);
      lParam = 0;
      wParam = 0;
      Msg = 0x147;
      pHVar4 = GetDlgItem(param_1,0x5d0);
      uVar5 = SendMessageA(pHVar4,Msg,wParam,lParam);
      bVar2 = FUN_0040b8b0(&DAT_00492e20);
      if ((uVar5 & 0xff) != (uint)bVar2) {
        FUN_0040af77(&DAT_00492e20,(byte)uVar5,1);
        BVar6 = IsWindowVisible(DAT_004b7508);
        if (BVar6 != 0) {
          InvalidateRect(DAT_004b7508,(RECT *)0x0,1);
          UpdateWindow(DAT_004b7508);
        }
      }
      return;
    }
    pHVar4 = GetDlgItem(param_1,*(int *)(&DAT_0048b508 + local_c * 4));
    bVar1 = FUN_0041b8af(pHVar4);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_00443140(&DAT_004b0770,(undefined1)local_c);
      goto LAB_0041ba08;
    }
    local_c = local_c + 1;
  } while( true );
}

