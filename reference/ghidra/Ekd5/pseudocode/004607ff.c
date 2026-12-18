/* Ghidra pseudocode, not original source. Address: 004607ff */

void FUN_004607ff(void)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0x15; local_8 = local_8 + 1) {
    if (local_8 == 2) {
      SendMessageA(DAT_004b5fd8,0x111,0x9cbd,0);
    }
    else {
      ShowWindow((HWND)(&DAT_004b5fd0)[local_8],0);
    }
  }
  FUN_0047cae3(0);
  return;
}

