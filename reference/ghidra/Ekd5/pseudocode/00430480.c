/* Ghidra pseudocode, not original source. Address: 00430480 */

void __cdecl FUN_00430480(byte *param_1,int param_2,int param_3,byte param_4)

{
  char cVar1;
  undefined4 unaff_EBP;
  uint local_14;
  uint local_10;
  char local_8 [2];
  undefined2 uStack_6;
  undefined1 uStack_4;
  undefined1 uStack_3;
  undefined2 uStack_2;
  
  uStack_4 = (undefined1)unaff_EBP;
  uStack_3 = (undefined1)((uint)unaff_EBP >> 8);
  uStack_2 = (undefined2)((uint)unaff_EBP >> 0x10);
  for (local_10 = 0; local_10 < (uint)(param_2 * param_3); local_10 = local_10 + 1) {
    if (*param_1 != 0) {
      for (local_14 = 0; local_14 < 3; local_14 = local_14 + 1) {
        cVar1 = FUN_0047fad0((&DAT_00497770)[local_14 + (uint)*param_1 * 3],param_4);
        local_8[local_14] = cVar1;
      }
      *param_1 = (&DAT_004b1b28)
                 [(CONCAT12(uStack_4,uStack_6) & 0xff) +
                  (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                  (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
    }
    param_1 = param_1 + 1;
  }
  return;
}

