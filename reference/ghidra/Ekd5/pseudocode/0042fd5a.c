/* Ghidra pseudocode, not original source. Address: 0042fd5a */

void __cdecl
FUN_0042fd5a(int param_1,int param_2,byte *param_3,byte *param_4,byte *param_5,byte param_6,
            int param_7,undefined1 *param_8,byte param_9)

{
  uint uVar1;
  uint uVar2;
  uint local_20;
  uint local_1c;
  uint local_18;
  byte *local_14;
  byte local_8 [2];
  ushort uStack_6;
  
  local_14 = param_5;
  if (param_8 == (undefined1 *)0x0) {
    param_8 = &DAT_00497770;
  }
  uVar1 = param_1 * param_2;
  if (param_6 == 0) {
    for (local_1c = 0; local_1c < uVar1; local_1c = local_1c + 1) {
      if (*param_3 == 0) {
        *local_14 = *param_4;
      }
      else {
        *local_14 = (&DAT_004b1b28)
                    [(uint)(byte)param_8[(uint)*param_3 * 3 + 2] +
                     (uint)(byte)param_8[(uint)*param_3 * 3 + 1] * 0x10 +
                     (uint)(byte)param_8[(uint)*param_3 * 3] * 0x100];
      }
      local_14 = local_14 + 1;
      param_3 = param_3 + 1;
      param_4 = param_4 + 1;
    }
  }
  else if ((param_9 == 0) && (param_6 == 0x10)) {
    for (local_1c = 0; local_1c < uVar1; local_1c = local_1c + 1) {
      *local_14 = *param_4;
      local_14 = local_14 + 1;
      param_4 = param_4 + 1;
    }
  }
  else {
    for (local_1c = 0; local_1c < uVar1; local_1c = local_1c + 1) {
      if (*param_3 == 0) {
        *local_14 = *param_4;
      }
      else {
        if (param_7 == 0) {
          local_18 = ((uint)(byte)param_8[(uint)*param_3 * 3] +
                      (uint)(byte)param_8[(uint)*param_3 * 3 + 1] +
                     (uint)(byte)param_8[(uint)*param_3 * 3 + 2]) / 3;
        }
        else {
          local_18 = (int)(0x2d - ((uint)(byte)param_8[(uint)*param_3 * 3] +
                                   (uint)(byte)param_8[(uint)*param_3 * 3 + 1] +
                                  (uint)(byte)param_8[(uint)*param_3 * 3 + 2])) / 3 + 1;
        }
        uVar2 = (uint)param_6 * (0x100 - local_18 * param_9) >> 4;
        if (uVar2 == 0) {
          *local_14 = (&DAT_004b1b28)
                      [(uint)(byte)param_8[(uint)*param_3 * 3 + 2] +
                       (uint)(byte)param_8[(uint)*param_3 * 3 + 1] * 0x10 +
                       (uint)(byte)param_8[(uint)*param_3 * 3] * 0x100];
        }
        else {
          for (local_20 = 0; local_20 < 3; local_20 = local_20 + 1) {
            local_8[local_20] =
                 (byte)((byte)(&DAT_00497770)[local_20 + (uint)*param_4 * 3] * uVar2 +
                        (uint)(byte)param_8[(uint)*param_3 * 3 + local_20] *
                        (0x100 - (uVar2 * (0x10 - (uint)param_9) >> 4)) >> 8);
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
    }
  }
  return;
}

