/* Ghidra pseudocode, not original source. Address: 00454709 */

int __fastcall FUN_00454709(void *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  HWND pHVar3;
  undefined1 local_34 [4];
  uint local_30;
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  uint local_1c;
  uint local_18;
  tagRECT local_14;
  
  local_20 = 0;
  local_1c = local_1c & 0xffffff00;
  local_28 = local_28 & 0xffffff00;
  local_30 = local_30 & 0xffffff00;
  FUN_0045f710(local_34);
  puVar1 = FUN_00454003(param_1);
  FUN_004065a0(local_34,puVar1);
  GetClientRect(DAT_004b6a68,&local_14);
  iVar2 = FUN_0047c156();
  if (iVar2 == 0) {
    if ((((local_14.left < *(int *)((int)param_1 + 0x1b70)) &&
         (*(int *)((int)param_1 + 0x1b70) < local_14.right)) &&
        (3 < *(int *)((int)param_1 + 0x1b74))) &&
       (*(int *)((int)param_1 + 0x1b74) < *(int *)((int)param_1 + 0x40))) {
      FUN_0042b81b(0xc);
    }
    else {
      pHVar3 = GetActiveWindow();
      if (DAT_004b6a68 == pHVar3) {
        if (((*(int *)((int)param_1 + 0x3c) <= *(int *)((int)param_1 + 0x1b70)) &&
            (*(int *)((int)param_1 + 0x1b70) < *(int *)((int)param_1 + 0x3c) + 0x30)) &&
           ((*(int *)((int)param_1 + 0x40) <= *(int *)((int)param_1 + 0x1b74) &&
            ((*(int *)((int)param_1 + 0x1b74) <
              *(int *)((int)param_1 + 0x40) + *(int *)((int)param_1 + 0x14) &&
             (0 < *(int *)((int)param_1 + 4))))))) {
          local_28 = CONCAT31(local_28._1_3_,6);
        }
        if ((((*(int *)((int)param_1 + 0x40) <= *(int *)((int)param_1 + 0x1b74)) &&
             (*(int *)((int)param_1 + 0x1b74) < *(int *)((int)param_1 + 0x40) + 0x30)) &&
            (*(int *)((int)param_1 + 0x3c) <= *(int *)((int)param_1 + 0x1b70))) &&
           ((*(int *)((int)param_1 + 0x1b70) <
             *(int *)((int)param_1 + 0x3c) + *(int *)((int)param_1 + 0x14) &&
            (0 < *(int *)((int)param_1 + 8))))) {
          local_30 = CONCAT31(local_30._1_3_,4);
        }
        if (((*(int *)((int)param_1 + 0x3c) + -0x30 + *(int *)((int)param_1 + 0x14) <=
              *(int *)((int)param_1 + 0x1b70)) &&
            (*(int *)((int)param_1 + 0x1b70) <
             *(int *)((int)param_1 + 0x3c) + *(int *)((int)param_1 + 0x14))) &&
           ((*(int *)((int)param_1 + 0x40) <= *(int *)((int)param_1 + 0x1b74) &&
            ((*(int *)((int)param_1 + 0x1b74) <
              *(int *)((int)param_1 + 0x40) + *(int *)((int)param_1 + 0x18) &&
             (*(int *)((int)param_1 + 4) <
              (int)((uint)DAT_004b422c * 0x30 - *(int *)((int)param_1 + 0x14)))))))) {
          local_28 = CONCAT31(local_28._1_3_,2);
        }
        if ((((*(int *)((int)param_1 + 0x40) + -0x30 + *(int *)((int)param_1 + 0x18) <=
               *(int *)((int)param_1 + 0x1b74)) &&
             (*(int *)((int)param_1 + 0x1b74) <
              *(int *)((int)param_1 + 0x40) + *(int *)((int)param_1 + 0x18))) &&
            (*(int *)((int)param_1 + 0x3c) <= *(int *)((int)param_1 + 0x1b70))) &&
           ((*(int *)((int)param_1 + 0x1b70) <
             *(int *)((int)param_1 + 0x3c) + *(int *)((int)param_1 + 0x14) &&
            (*(int *)((int)param_1 + 8) <
             (int)((uint)DAT_004b422d * 0x30 - *(int *)((int)param_1 + 0x18)))))) {
          local_30 = CONCAT31(local_30._1_3_,8);
        }
        if ((local_28 & 0xff) == 0) {
          local_1c = CONCAT31(local_1c._1_3_,(undefined1)local_30);
        }
        else if ((local_30 & 0xff) == 0) {
          local_1c = CONCAT31(local_1c._1_3_,(undefined1)local_28);
        }
        else if (((local_30 & 0xff) == 8) && ((local_28 & 0xff) == 2)) {
          local_1c = CONCAT31(local_1c._1_3_,9);
        }
        else {
          local_1c = CONCAT31(local_1c._1_3_,(char)(((local_28 & 0xff) + (local_30 & 0xff)) / 2));
        }
        FUN_0042b81b(local_1c & 0xff);
        DAT_004b4234 = (undefined1)local_1c;
        local_24 = *(int *)((int)param_1 + 4) / 0x30;
        local_2c = *(int *)((int)param_1 + 8) / 0x30;
        iVar2 = FUN_0042c56b();
        if (iVar2 == 1) {
          local_18 = CONCAT31(local_18._1_3_,8);
        }
        else {
          local_18 = CONCAT31(local_18._1_3_,1);
        }
        if ((local_1c & 0xff) != 0) {
          if ((local_28 & 0xff) == 2) {
            local_24 = local_24 + (local_18 & 0xff);
            if ((int)((uint)DAT_004b422c - *(int *)((int)param_1 + 0x14) / 0x30) < local_24) {
              local_24 = (uint)DAT_004b422c - *(int *)((int)param_1 + 0x14) / 0x30;
            }
          }
          else if (((local_28 & 0xff) == 6) &&
                  (local_24 = local_24 - (local_18 & 0xff), local_24 < 0)) {
            local_24 = 0;
          }
          if ((local_30 & 0xff) == 8) {
            local_2c = local_2c + (local_18 & 0xff);
            if ((int)((uint)DAT_004b422d - *(int *)((int)param_1 + 0x18) / 0x30) < local_2c) {
              local_2c = (uint)DAT_004b422d - *(int *)((int)param_1 + 0x18) / 0x30;
            }
          }
          else if (((local_30 & 0xff) == 4) &&
                  (local_2c = local_2c - (local_18 & 0xff), local_2c < 0)) {
            local_2c = 0;
          }
          local_20 = 1;
        }
        if (local_20 != 0) {
          FUN_00403340(&DAT_004b1b18,2);
          FUN_00453e32(param_1);
          FUN_00454b7e(param_1,local_24,local_2c,'\0');
          FUN_0042c4e0();
        }
      }
    }
  }
  else {
    FUN_0042b81b(0xc);
  }
  return local_20;
}

