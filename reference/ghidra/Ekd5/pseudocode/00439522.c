/* Ghidra pseudocode, not original source. Address: 00439522 */

undefined1 __cdecl FUN_00439522(byte param_1)

{
  char cVar1;
  undefined1 local_8;
  
  local_8 = 0;
  cVar1 = FUN_00425b50((int)(&DAT_004af4c0 + (uint)param_1 * 0x46));
  if (cVar1 != '\0') {
    if ((param_1 < 0x27) || (0x39 < param_1)) {
      local_8 = 1;
    }
    else {
      local_8 = 2;
    }
  }
  return local_8;
}

