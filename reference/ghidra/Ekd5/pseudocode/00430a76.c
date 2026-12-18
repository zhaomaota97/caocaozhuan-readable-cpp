/* Ghidra pseudocode, not original source. Address: 00430a76 */

void __cdecl FUN_00430a76(byte *param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint local_1c;
  uint local_18;
  uint local_10;
  byte *local_c;
  byte local_8 [2];
  ushort uStack_6;
  
  local_c = param_1;
  for (local_1c = 0; local_1c < param_4; local_1c = local_1c + 1) {
    for (local_10 = 0; local_10 < param_3; local_10 = local_10 + 1) {
      iVar1 = local_1c * param_3 * 4 + local_10 * 2;
      iVar3 = iVar1 + 1;
      iVar2 = local_1c * param_3 * 4 + param_3 * 2 + local_10 * 2;
      iVar4 = iVar2 + 1;
      *(byte *)(param_2 + iVar4) = *param_1;
      *(undefined1 *)(param_2 + iVar2) = *(undefined1 *)(param_2 + iVar4);
      *(undefined1 *)(param_2 + iVar3) = *(undefined1 *)(param_2 + iVar2);
      *(undefined1 *)(param_2 + iVar1) = *(undefined1 *)(param_2 + iVar3);
      if (((local_10 != param_3 - 1) && (*param_1 != 0)) && (param_1[1] != 0)) {
        for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
          local_8[local_18] =
               (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)param_1[1] * 3] +
                      (uint)(byte)(&DAT_00497770)[local_18 + (uint)*param_1 * 3]) / 2);
          if (0xf < local_8[local_18]) {
            local_8[local_18] = 0xf;
          }
        }
        *(undefined *)(param_2 + iVar4) =
             (&DAT_004b1b28)
             [(uStack_6 & 0xff) +
              (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
              (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
        *(undefined1 *)(param_2 + iVar3) = *(undefined1 *)(param_2 + iVar4);
      }
      if (((local_1c != param_4 - 1) && (*param_1 != 0)) && (param_1[param_3] != 0)) {
        for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
          local_8[local_18] =
               (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)param_1[param_3] * 3] +
                      (uint)(byte)(&DAT_00497770)[local_18 + (uint)*param_1 * 3]) / 2);
          if (0xf < local_8[local_18]) {
            local_8[local_18] = 0xf;
          }
        }
        *(undefined *)(param_2 + iVar2) =
             (&DAT_004b1b28)
             [(uStack_6 & 0xff) +
              (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
              (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
      }
      if ((*(char *)(param_2 + iVar1) != *(char *)(param_2 + iVar3)) ||
         (*(char *)(param_2 + iVar1) != *(char *)(param_2 + iVar2))) {
        for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
          local_8[local_18] =
               (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)*(byte *)(param_2 + iVar3) * 3]
                      + (uint)(byte)(&DAT_00497770)[local_18 + (uint)*(byte *)(param_2 + iVar2) * 3]
                      ) / 2);
          if (0xf < local_8[local_18]) {
            local_8[local_18] = 0xf;
          }
        }
        *(undefined *)(param_2 + iVar4) =
             (&DAT_004b1b28)
             [(uStack_6 & 0xff) +
              (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
              (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
        if (((local_1c != param_4 - 1) && (local_10 != param_3 - 1)) && (param_1[param_3 + 1] != 0))
        {
          for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
            local_8[local_18] =
                 (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)param_1[param_3 + 1] * 3] +
                        (uint)(byte)(&DAT_00497770)[local_18 + (uint)*(byte *)(param_2 + iVar4) * 3]
                        ) / 2);
            if (0xf < local_8[local_18]) {
              local_8[local_18] = 0xf;
            }
          }
          *(undefined *)(param_2 + iVar4) =
               (&DAT_004b1b28)
               [(uStack_6 & 0xff) +
                (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
        }
      }
      param_1 = param_1 + 1;
    }
  }
  for (local_1c = 0; local_1c < param_4; local_1c = local_1c + 1) {
    for (local_10 = 0; local_10 < param_3; local_10 = local_10 + 1) {
      iVar1 = local_1c * param_3 * 4 + local_10 * 2;
      iVar2 = local_1c * param_3 * 4 + param_3 * 2 + local_10 * 2;
      if (*local_c == 0) {
        if ((local_10 != 0) && (local_c[-1] != 0)) {
          if ((local_1c != 0) && (local_c[-param_3] != 0)) {
            for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
              local_8[local_18] =
                   (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[-param_3] * 3] +
                          (uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[-1] * 3]) / 2);
              if (0xf < local_8[local_18]) {
                local_8[local_18] = 0xf;
              }
            }
            *(undefined *)(param_2 + iVar1) =
                 (&DAT_004b1b28)
                 [(uStack_6 & 0xff) +
                  (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                  (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
          }
          if ((local_1c != param_4 - 1) && (local_c[param_3] != 0)) {
            for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
              local_8[local_18] =
                   (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[param_3] * 3] +
                          (uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[-1] * 3]) / 2);
              if (0xf < local_8[local_18]) {
                local_8[local_18] = 0xf;
              }
            }
            *(undefined *)(param_2 + iVar2) =
                 (&DAT_004b1b28)
                 [(uStack_6 & 0xff) +
                  (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                  (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
          }
        }
        if ((local_10 != param_3 - 1) && (local_c[1] != 0)) {
          if ((local_1c != 0) && (local_c[-param_3] != 0)) {
            for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
              local_8[local_18] =
                   (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[-param_3] * 3] +
                          (uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[1] * 3]) / 2);
              if (0xf < local_8[local_18]) {
                local_8[local_18] = 0xf;
              }
            }
            *(undefined *)(param_2 + iVar1 + 1) =
                 (&DAT_004b1b28)
                 [(uStack_6 & 0xff) +
                  (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                  (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
          }
          if ((local_1c != param_4 - 1) && (local_c[param_3] != 0)) {
            for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
              local_8[local_18] =
                   (byte)(((uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[param_3] * 3] +
                          (uint)(byte)(&DAT_00497770)[local_18 + (uint)local_c[1] * 3]) / 2);
              if (0xf < local_8[local_18]) {
                local_8[local_18] = 0xf;
              }
            }
            *(undefined *)(param_2 + iVar2 + 1) =
                 (&DAT_004b1b28)
                 [(uStack_6 & 0xff) +
                  (CONCAT21(uStack_6,local_8[1]) & 0xff) * 0x10 +
                  (CONCAT11(local_8[1],local_8[0]) & 0xff) * 0x100];
          }
        }
      }
      local_c = local_c + 1;
    }
  }
  return;
}

