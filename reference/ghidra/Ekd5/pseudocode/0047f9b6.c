/* Ghidra pseudocode, not original source. Address: 0047f9b6 */

void __fastcall FUN_0047f9b6(int param_1)

{
  if (*(char *)(param_1 + 0x10) == '\x01') {
    GlobalUnlock(*(HGLOBAL *)(param_1 + 8));
    GlobalFree(*(HGLOBAL *)(param_1 + 8));
  }
  else if (*(char *)(param_1 + 0x10) == '\x02') {
    FUN_0047f96b();
  }
  *(undefined1 *)(param_1 + 0x10) = 0;
  return;
}

