/* Ghidra pseudocode, not original source. Address: 0045b371 */

undefined4 FUN_0045b371(int param_1,byte param_2,byte param_3)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  byte local_14 [4];
  byte local_10;
  undefined3 uStack_f;
  undefined4 local_c;
  undefined4 *local_8;
  
  local_c = 0;
  bVar1 = FUN_0040b922();
  if ((((CONCAT31(extraout_var,bVar1) != 0) && (param_1 != 0xffff)) && (param_2 < DAT_004b422c)) &&
     (param_3 < DAT_004b422d)) {
    FUN_00418cd0(local_14,param_2,param_3);
    bVar2 = FUN_00435884(local_14);
    _local_10 = CONCAT31(uStack_f,bVar2);
    if (bVar2 != 0xff) {
      local_8 = (undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24);
      cVar3 = FUN_00418c90((int)local_8);
      if ((cVar3 == '\x02') && (iVar4 = FUN_00472c90((int)local_8), iVar4 != 0)) {
        if (param_1 == 0x400) {
          local_c = 1;
        }
        else if (param_1 == 0x401) {
          bVar1 = FUN_00406710((int)local_8);
          if (CONCAT31(extraout_var_00,bVar1) != 0) {
            local_c = 1;
          }
        }
        else if (param_1 == 0x402) {
          bVar1 = FUN_00406710((int)local_8);
          if (CONCAT31(extraout_var_01,bVar1) == 0) {
            local_c = 1;
          }
        }
        else {
          iVar4 = FUN_0045f670(local_8);
          if (param_1 == iVar4) {
            local_c = 1;
          }
        }
      }
    }
  }
  return local_c;
}

