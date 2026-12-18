/* Ghidra pseudocode, not original source. Address: 0041e405 */

void FUN_0041e405(void)

{
  int iVar1;
  uint local_318;
  undefined1 auStack_314 [30];
  char local_2f6 [738];
  HDC local_14;
  undefined1 *local_10;
  uint local_c;
  uint local_8;
  
  local_10 = &DAT_00497770;
  local_14 = GetDC(DAT_004b6a68);
  iVar1 = GetDeviceCaps(local_14,0xc);
  local_c = (uint)(iVar1 == 8);
  ReleaseDC(DAT_004b6a68,local_14);
  FUN_0047d1ca(7);
  local_8 = local_8 & 0xffffff00;
  while ((local_8 & 0xff) < 10) {
    FUN_0047eac4();
    for (local_318 = 10; local_318 < 0xf6; local_318 = local_318 + 1) {
      auStack_314[local_318 * 3] =
           (char)(((uint)(byte)local_10[local_318 * 3] * (local_8 & 0xff) * 10) / 100);
      auStack_314[local_318 * 3 + 1] =
           (char)(((uint)(byte)local_10[local_318 * 3 + 1] * (local_8 & 0xff) * 10) / 100);
      auStack_314[local_318 * 3 + 2] =
           (char)(((uint)(byte)local_10[local_318 * 3 + 2] * (local_8 & 0xff) * 10) / 100);
    }
    FUN_0047e867((undefined4 *)0xa,0xec,local_2f6);
    if (local_c != 0) {
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
    local_8 = CONCAT31(local_8._1_3_,(char)local_8 + '\x01');
  }
  FUN_0047e867((undefined4 *)0xa,0xec,local_10 + 0x1e);
  FUN_00403340(&DAT_004b1b18,3);
  FUN_0042c4e0();
  FUN_00475f45(0x4b6a98);
  return;
}

