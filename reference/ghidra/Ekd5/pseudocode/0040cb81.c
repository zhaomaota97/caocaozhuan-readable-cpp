/* Ghidra pseudocode, not original source. Address: 0040cb81 */

void __fastcall FUN_0040cb81(undefined2 *param_1)

{
  uint local_8;
  
  *(undefined4 *)(param_1 + 6) = 0;
  *(undefined1 *)(param_1 + 4) = 1;
  *(undefined1 *)(param_1 + 8) = 1;
  *param_1 = 0xf800;
  param_1[1] = 1;
  *(undefined1 *)(param_1 + 2) = 0xff;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 7) = 0;
  *(undefined1 *)(param_1 + 9) = 0;
  for (local_8 = 0; local_8 < 200; local_8 = local_8 + 1) {
    FUN_0040d4f3(param_1,(undefined1)local_8);
  }
  for (local_8 = 0; local_8 < 0x11; local_8 = local_8 + 1) {
    *(undefined1 *)((int)param_1 + local_8 + 0x26b) = 0;
  }
  *(undefined1 *)(param_1 + 0x13e) = 1;
  _memset(param_1 + 0x140,0xffff,0x14);
  _memset(param_1 + 0x14a,0xffff,0x14);
  return;
}

