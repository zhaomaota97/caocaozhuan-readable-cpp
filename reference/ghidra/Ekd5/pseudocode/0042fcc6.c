/* Ghidra pseudocode, not original source. Address: 0042fcc6 */

void __cdecl FUN_0042fcc6(int param_1)

{
  undefined1 uVar1;
  int local_14;
  int local_10;
  int local_c;
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  
  for (local_14 = 0; local_14 < 0x10; local_14 = local_14 + 1) {
    local_8 = (undefined1)local_14;
    for (local_c = 0; local_c < 0x10; local_c = local_c + 1) {
      local_7 = (undefined1)local_c;
      for (local_10 = 0; local_10 < 0x10; local_10 = local_10 + 1) {
        local_6 = (undefined1)local_10;
        uVar1 = FUN_0042fb10((int)&local_8,param_1);
        (&DAT_004b1b28)[local_10 + local_14 * 0x100 + local_c * 0x10] = uVar1;
      }
    }
  }
  return;
}

