/* Ghidra pseudocode, not original source. Address: 0045b4a5 */

undefined4 FUN_0045b4a5(int param_1,undefined1 param_2,undefined1 param_3,uint param_4,uint param_5)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  byte local_18;
  char local_17;
  uint local_14;
  byte local_10;
  undefined3 uStack_f;
  uint local_c;
  undefined4 *local_8;
  
  FUN_0045f710(&local_18);
  bVar1 = FUN_0040b922();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 != 0xffff)) {
    local_14 = CONCAT31(local_14._1_3_,param_3);
    while ((local_14 & 0xff) <= (param_5 & 0xff)) {
      local_c = CONCAT31(local_c._1_3_,param_2);
      while ((local_c & 0xff) <= (param_4 & 0xff)) {
        local_18 = (byte)local_c;
        local_17 = (char)local_14;
        bVar2 = FUN_00435884(&local_18);
        _local_10 = CONCAT31(uStack_f,bVar2);
        if (bVar2 != 0xff) {
          local_8 = (undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24);
          cVar3 = FUN_00418c90((int)local_8);
          if ((cVar3 == '\x02') && (iVar4 = FUN_00472c90((int)local_8), iVar4 != 0)) {
            if (param_1 == 0x400) {
              return 1;
            }
            if (param_1 == 0x401) {
              bVar1 = FUN_00406710((int)local_8);
              if (CONCAT31(extraout_var_00,bVar1) != 0) {
                return 1;
              }
            }
            else if (param_1 == 0x402) {
              bVar1 = FUN_00406710((int)local_8);
              if (CONCAT31(extraout_var_01,bVar1) == 0) {
                return 1;
              }
            }
            else {
              iVar4 = FUN_0045f670(local_8);
              if (param_1 == iVar4) {
                return 1;
              }
            }
          }
        }
        local_c = CONCAT31(local_c._1_3_,(byte)local_c + '\x01');
      }
      local_14 = CONCAT31(local_14._1_3_,(char)local_14 + '\x01');
    }
  }
  return 0;
}

