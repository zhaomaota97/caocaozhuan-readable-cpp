/* Ghidra pseudocode, not original source. Address: 100019a0 */


uint __cdecl FUN_100019a0(HMENU param_1,UINT param_2)

{
  UINT in_EAX;
  uint uVar1;
  HMENU hMenu;
  int nPos;
  
  if (param_1 != (HMENU)0x0) {
    uVar1 = GetMenuItemCount(param_1);
    nPos = 0;
    in_EAX = uVar1;
    if (0 < (int)uVar1) {
      do {
        hMenu = GetSubMenu(param_1,nPos);
        in_EAX = 0;
        if ((hMenu != (HMENU)0x0) && (in_EAX = GetMenuState(hMenu,param_2,0), in_EAX != 0xffffffff))
        {
          return CONCAT31((int3)(in_EAX >> 8),1);
        }
        nPos = nPos + 1;
      } while (nPos < (int)uVar1);
    }
  }
  return in_EAX & 0xffffff00;
}

