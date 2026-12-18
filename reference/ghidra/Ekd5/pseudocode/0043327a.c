/* Ghidra pseudocode, not original source. Address: 0043327a */

void __fastcall FUN_0043327a(int param_1)

{
  byte bVar1;
  
  DAT_004abf9c = 0;
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    *(undefined4 *)(param_1 + (uint)bVar1 * 0xc) = 0xffff;
    *(undefined4 *)(param_1 + 4 + (uint)bVar1 * 0xc) = 0;
    *(undefined4 *)(param_1 + 8 + (uint)bVar1 * 0xc) = 0;
  }
  *(undefined4 *)(param_1 + 0x60) = 8;
  *(undefined4 *)(param_1 + 100) = 0x170;
  *(undefined4 *)(param_1 + 0x68) = 1;
  return;
}

