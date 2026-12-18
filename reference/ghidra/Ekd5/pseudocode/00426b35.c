/* Ghidra pseudocode, not original source. Address: 00426b35 */

void __cdecl FUN_00426b35(uint param_1)

{
  bool bVar1;
  HMENU hMenu;
  undefined3 extraout_var;
  UINT UVar2;
  UINT uFlags;
  
  uFlags = 0x400;
  UVar2 = 1;
  hMenu = GetMenu(DAT_004b6a68);
  UVar2 = GetMenuState(hMenu,UVar2,uFlags);
  if ((UVar2 & 1) == 0) {
    if (param_1 == 1) {
      return;
    }
  }
  else if (param_1 == 0) {
    return;
  }
  FUN_004759bc(param_1);
  bVar1 = FUN_0041a0a4((int *)&DAT_00496f38);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    if (param_1 == 0) {
      FUN_0041a0c0(&DAT_00496f38);
    }
    else {
      FUN_0041a0f3(&DAT_00496f38);
    }
  }
  return;
}

