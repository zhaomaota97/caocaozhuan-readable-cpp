/* Ghidra pseudocode, not original source. Address: 0042f699 */

undefined4 __cdecl FUN_0042f699(int param_1)

{
  undefined4 local_8;
  
  local_8 = 1;
  FUN_0042f190((undefined4 *)&stack0x00000008);
  FUN_0042c600();
  FUN_0042c557();
  if (param_1 == 0) {
    FUN_00474b59(&DAT_004b1a18,0,1);
    SendMessageA(DAT_004b6a68,0x202,0,0);
  }
  else if (param_1 == 1) {
    local_8 = FUN_00474af0(&DAT_004b1a18,(undefined *)0x0,1);
    SendMessageA(DAT_004b6a68,0x202,0,0);
  }
  else if (param_1 == 2) {
    FUN_0042f433(&DAT_004b1a18);
    SendMessageA(DAT_004b6a68,0x202,0,0);
  }
  return local_8;
}

