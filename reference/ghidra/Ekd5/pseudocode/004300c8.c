/* Ghidra pseudocode, not original source. Address: 004300c8 */

void __cdecl
FUN_004300c8(int param_1,int param_2,byte *param_3,byte *param_4,byte *param_5,byte *param_6,
            undefined1 *param_7,byte param_8)

{
  uint uVar1;
  uint local_20;
  uint local_1c;
  byte *local_14;
  byte local_8 [2];
  ushort uStack_6;
  
  if (param_7 == (undefined1 *)0x0) {
    param_7 = &DAT_00497770;
  }
  local_14 = param_6;
  for (local_1c = 0; local_1c < (uint)(param_1 * param_2); local_1c = local_1c + 1) {
    if (*param_3 == 0) {
      *local_14 = *param_5;
    }
    else if ((*param_4 == 0) && (param_8 == 0)) {
      *local_14 = *param_5;
    }
    else {
      uVar1 = (0x100 - (uint)*param_4) *
              (0x100 - (((uint)(byte)param_7[(uint)*param_3 * 3] +
                         (uint)(byte)param_7[(uint)*param_3 * 3 + 1] +
                        (uint)(byte)param_7[(uint)*param_3 * 3 + 2]) / 3) * (uint)param_8) >> 8;
      if (*param_4 == 0xff) {
        *local_14 = (&DAT_004b1b28)
                    [(uint)(byte)param_7[(uint)*param_3 * 3 + 2] +
                     (uint)(byte)param_7[(uint)*param_3 * 3 + 1] * 0x10 +
                     (uint)(byte)param_7[(uint)*param_3 * 3] * 0x100];
      }
      else {
        for (local_20 = 0; local_20 < 3; local_20 = local_20 + 1) {
          local_8[local_20] =
               (byte)((byte)(&DAT_00497770)[local_20 + (uint)*param_5 * 3] * uVar1 +
                      (uint)(byte)param_7[(uint)*param_3 * 3 + local_20] *
                      (0x100 - (uVar1 * (0x10 - (uint)param_8) >> 4)) >> 8);
          if (0xf < local_8[local_20]) {
            local_8[local_20] = 0xf;
          }
        }
        *local_14 = (&DAT_004b1b28)
                    [(uStack_6 & 0xff) +
                     (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                     (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
      }
    }
    local_14 = local_14 + 1;
    param_3 = param_3 + 1;
    param_4 = param_4 + 1;
    param_5 = param_5 + 1;
  }
  return;
}

