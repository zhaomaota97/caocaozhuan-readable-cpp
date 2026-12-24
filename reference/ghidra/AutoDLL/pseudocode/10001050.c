/* Ghidra pseudocode, not original source. Address: 10001050 */


void __cdecl FUN_10001050(HMENU param_1)

{
  UINT check;
  
  LOCK();
  if (DAT_1001e000 == 0) {
    DAT_1001e000 = 0;
  }
  UNLOCK();
  check = 0x7e80;
  if (DAT_1001e000 == 2) {
    check = 0x7e81;
  }
  else if (DAT_1001e000 == 3) {
    check = 0x7e82;
  }
  else if (DAT_1001e000 == 5) {
    check = 0x7e83;
  }
  CheckMenuRadioItem(param_1,0x7e80,0x7e83,check,0);
  return;
}

