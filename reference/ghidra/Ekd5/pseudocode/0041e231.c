/* Ghidra pseudocode, not original source. Address: 0041e231 */

void __cdecl FUN_0041e231(int param_1)

{
  HDC hdc;
  int iVar1;
  uint local_318;
  char local_308;
  undefined4 local_304;
  char local_2e6 [738];
  
  FUN_0047fd13(&local_304,0x300,0);
  if (param_1 == 0) {
    FUN_0047e867((undefined4 *)0xa,0xec,local_2e6);
  }
  else {
    hdc = GetDC(DAT_004b6a68);
    iVar1 = GetDeviceCaps(hdc,0xc);
    ReleaseDC(DAT_004b6a68,hdc);
    for (local_308 = '\n'; -1 < local_308; local_308 = local_308 + -1) {
      FUN_0047eac4();
      for (local_318 = 10; local_318 < 0xf6; local_318 = local_318 + 1) {
        *(char *)((int)&local_304 + local_318 * 3) =
             (char)((int)((uint)(byte)(&DAT_00497770)[local_318 * 3] * (int)local_308 * 10) / 100);
        *(char *)((int)&local_304 + local_318 * 3 + 1) =
             (char)((int)((uint)(byte)(&DAT_00497771)[local_318 * 3] * (int)local_308 * 10) / 100);
        *(char *)((int)&local_304 + local_318 * 3 + 2) =
             (char)((int)((uint)(byte)(&DAT_00497772)[local_318 * 3] * (int)local_308 * 10) / 100);
      }
      FUN_0047e867((undefined4 *)0xa,0xec,local_2e6);
      if (iVar1 == 8) {
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
    }
  }
  return;
}

