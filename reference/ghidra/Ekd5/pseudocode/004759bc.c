/* Ghidra pseudocode, not original source. Address: 004759bc */

void __cdecl FUN_004759bc(uint param_1)

{
  bool bVar1;
  HMENU pHVar2;
  uint uEnable;
  HMENU hMenu;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined4 local_14;
  
  pHVar2 = GetMenu(DAT_004b6a68);
  GetMenuItemCount(pHVar2);
  FUN_00475b17(param_1);
  uEnable = (uint)(param_1 == 0);
  for (local_14 = 0; local_14 < 3; local_14 = local_14 + 1) {
    EnableMenuItem(pHVar2,local_14,uEnable | 0x400);
  }
  hMenu = GetSubMenu(pHVar2,1);
  EnableMenuItem(hMenu,0x6b,uEnable);
  if (param_1 != 0) {
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var,bVar1) == 0) {
      EnableMenuItem(hMenu,0x6e,1);
      EnableMenuItem(hMenu,0x6d,1);
      goto LAB_00475a91;
    }
  }
  EnableMenuItem(hMenu,0x6e,uEnable);
  EnableMenuItem(hMenu,0x6d,uEnable);
LAB_00475a91:
  pHVar2 = GetSubMenu(pHVar2,2);
  for (local_14 = 0; local_14 < 6; local_14 = local_14 + 1) {
    EnableMenuItem(pHVar2,local_14,uEnable | 0x400);
  }
  bVar1 = FUN_0040b922();
  if ((CONCAT31(extraout_var_00,bVar1) == 0) && (param_1 != 0)) {
    EnableMenuItem(pHVar2,0x6a,1);
    EnableMenuItem(pHVar2,0x6c,1);
  }
  DrawMenuBar(DAT_004b6a68);
  UpdateWindow(DAT_004b6a68);
  return;
}

