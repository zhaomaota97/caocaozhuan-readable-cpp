/* Ghidra pseudocode, not original source. Address: 0043053e */

void __cdecl
FUN_0043053e(byte *param_1,int param_2,int param_3,byte param_4,byte param_5,byte param_6)

{
  char cVar1;
  uint uVar2;
  byte local_1a;
  byte local_19;
  uint local_18;
  uint local_14;
  char local_c [2];
  ushort uStack_a;
  byte local_8;
  
  for (local_14 = 0; local_14 < (uint)(param_2 * param_3); local_14 = local_14 + 1) {
    if (*param_1 != 0) {
      for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
        if (local_18 == 0) {
          local_19 = param_6;
        }
        else {
          if (local_18 == 1) {
            local_1a = param_4;
          }
          else {
            local_1a = param_5;
          }
          local_19 = local_1a;
        }
        if (local_19 < 8) {
          if (local_19 == 0) {
            local_8 = 0xf;
          }
          else {
            local_8 = ('\a' - local_19) * '\x02';
          }
          cVar1 = FUN_0047fad0((&DAT_00497770)[local_18 + (uint)*param_1 * 3],local_8);
          local_c[local_18] = cVar1;
        }
        else {
          local_8 = local_19 * '\x02' - 0xe;
          uVar2 = FUN_0047fab5((&DAT_00497770)[local_18 + (uint)*param_1 * 3],local_8,0xf);
          local_c[local_18] = (char)uVar2;
        }
      }
      *param_1 = (&DAT_004b1b28)
                 [(uStack_a & 0xff) +
                  (CONCAT21(uStack_a,local_c[1]) & 0xff) * 0x10 +
                  (CONCAT11(local_c[1],local_c[0]) & 0xff) * 0x100];
    }
    param_1 = param_1 + 1;
  }
  return;
}

