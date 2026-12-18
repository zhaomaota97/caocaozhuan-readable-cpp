/* Ghidra pseudocode, not original source. Address: 004306aa */

void __cdecl
FUN_004306aa(byte *param_1,int param_2,int param_3,byte param_4,byte param_5,byte param_6,
            byte param_7,int param_8)

{
  int iVar1;
  short sVar2;
  undefined4 unaff_EBP;
  uint local_20;
  uint local_1c;
  byte local_18 [4];
  uint local_14;
  uint local_10;
  uint local_c;
  byte local_8 [2];
  undefined2 uStack_6;
  undefined1 uStack_4;
  undefined1 uStack_3;
  undefined2 uStack_2;
  
  uStack_4 = (undefined1)unaff_EBP;
  uStack_3 = (undefined1)((uint)unaff_EBP >> 8);
  uStack_2 = (undefined2)((uint)unaff_EBP >> 0x10);
  local_c = param_2 * param_3;
  local_18[0] = param_6;
  local_18[1] = param_4;
  local_18[2] = param_5;
  for (local_1c = 0; local_1c < local_c; local_1c = local_1c + 1) {
    if (*param_1 != 0) {
      if ((param_8 == 0) || (*param_1 != param_7)) {
        local_10 = CONCAT22(local_10._2_2_,
                            (ushort)(byte)(&DAT_00497770)[(uint)*param_1 * 3] +
                            (ushort)(byte)(&DAT_00497771)[(uint)*param_1 * 3] +
                            (ushort)(byte)(&DAT_00497772)[(uint)*param_1 * 3]);
        if (param_7 == 0) {
          sVar2 = (ushort)param_6 + (ushort)param_4 + (ushort)param_5;
        }
        else {
          sVar2 = ((ushort)(byte)(&DAT_00497770)[(uint)param_7 * 3] +
                   (ushort)(byte)(&DAT_00497771)[(uint)param_7 * 3] +
                  (ushort)(byte)(&DAT_00497772)[(uint)param_7 * 3]) * 0x10;
        }
        local_14 = CONCAT22(local_14._2_2_,sVar2);
        if (sVar2 == 0) {
          local_14 = CONCAT22(local_14._2_2_,1);
        }
        for (local_20 = 0; local_20 < 3; local_20 = local_20 + 1) {
          iVar1 = MulDiv(local_10 & 0xffff,(uint)local_18[local_20],local_14 & 0xffff);
          local_8[local_20] = (byte)iVar1;
          if (0xf < local_8[local_20]) {
            local_8[local_20] = 0xf;
          }
        }
        *param_1 = (&DAT_004b1b28)
                   [(CONCAT12(uStack_4,uStack_6) & 0xff) +
                    (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                    (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
      }
      else {
        *param_1 = 0;
      }
    }
    param_1 = param_1 + 1;
  }
  return;
}

