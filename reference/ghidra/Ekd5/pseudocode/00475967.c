/* Ghidra pseudocode, not original source. Address: 00475967 */

void FUN_00475967(void)

{
  HMENU hMenu;
  HMENU hMenu_00;
  
  hMenu = GetMenu(DAT_004b6a68);
  hMenu_00 = LoadMenuA(DAT_004b6a60,s_APPMENU_0048eba8);
  SetMenu(DAT_004b6a68,hMenu_00);
  DrawMenuBar(DAT_004b6a68);
  DestroyMenu(hMenu);
  return;
}

