/* Ghidra pseudocode, not original source. Address: 004016ab */

void __fastcall FUN_004016ab(void *param_1)

{
  byte bVar1;
  
  FUN_004011f2((int)param_1);
  *(undefined4 *)((int)param_1 + 0x298) = 0;
  *(undefined4 *)((int)param_1 + 0x29c) = 0;
  *(undefined4 *)((int)param_1 + 0x2a0) = 0;
  *(undefined1 *)((int)param_1 + 0x2a4) = 0;
  _memset((void *)((int)param_1 + 0x31c),0,0x3a0);
  _memset((void *)((int)param_1 + 0x6bc),0,0x3a0);
  _memset((void *)((int)param_1 + 0xa5c),0,0x1d0);
  _memset((void *)((int)param_1 + 0xc2c),0,0x1d0);
  *(undefined4 *)((int)param_1 + 0xfd0) = 0;
  for (bVar1 = 0; bVar1 < *(byte *)((int)param_1 + 0x319); bVar1 = bVar1 + 1) {
    FUN_00401425(param_1,*(undefined **)((int)param_1 + (uint)bVar1 * 4 + 0xdfc));
  }
  *(undefined1 *)((int)param_1 + 0x319) = 0;
  return;
}

