/* Ghidra pseudocode, not original source. Address: 0045c052 */

void __fastcall FUN_0045c052(int param_1)

{
  if ((uint)*(byte *)(param_1 + 8) < *(uint *)(param_1 + 0x110)) {
    *(undefined1 *)(param_1 + 9) = 0xff;
  }
  else {
    *(undefined1 *)(param_1 + 9) = *(undefined1 *)(param_1 + 8);
  }
  return;
}

