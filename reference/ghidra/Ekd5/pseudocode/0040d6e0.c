/* Ghidra pseudocode, not original source. Address: 0040d6e0 */

char __fastcall FUN_0040d6e0(int param_1)

{
  byte bVar1;
  undefined1 local_8;
  
  local_8 = '\0';
  for (bVar1 = 0; bVar1 < 200; bVar1 = bVar1 + 1) {
    if (*(char *)(param_1 + 0x13 + (uint)bVar1 * 3) != -1) {
      local_8 = local_8 + '\x01';
    }
  }
  return local_8;
}

