/* Ghidra pseudocode, not original source. Address: 0047c156 */

undefined4 FUN_0047c156(void)

{
  int *piVar1;
  BOOL BVar2;
  tagRECT local_20;
  tagPOINT local_10;
  undefined4 local_8;
  
  local_8 = 0;
  piVar1 = (int *)FUN_004261dd(&DAT_00497fb0,DAT_004b6a68);
  local_10.x = *piVar1;
  local_10.y = piVar1[1];
  ClientToScreen(DAT_004b6a68,&local_10);
  GetWindowRect(DAT_004b6a68,&local_20);
  if ((((local_20.left <= local_10.x) && (local_10.x <= local_20.right)) &&
      (local_20.top <= local_10.y)) && (local_10.y <= local_20.bottom)) {
    BVar2 = IsWindowVisible(DAT_004b5fd8);
    if (((BVar2 != 0) && (GetWindowRect(DAT_004b5fd8,&local_20), local_20.left <= local_10.x)) &&
       ((local_10.x <= local_20.right &&
        ((local_20.top <= local_10.y && (local_10.y <= local_20.bottom)))))) {
      local_8 = 1;
    }
    BVar2 = IsWindowVisible(DAT_004b7508);
    if ((((BVar2 != 0) && (GetWindowRect(DAT_004b7508,&local_20), local_20.left <= local_10.x)) &&
        (local_10.x <= local_20.right)) &&
       ((local_20.top <= local_10.y && (local_10.y <= local_20.bottom)))) {
      local_8 = 1;
    }
  }
  return local_8;
}

