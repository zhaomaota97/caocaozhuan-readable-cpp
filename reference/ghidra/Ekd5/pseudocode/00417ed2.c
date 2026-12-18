/* Ghidra pseudocode, not original source. Address: 00417ed2 */

undefined4 FUN_00417ed2(void)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  DWORD DVar4;
  undefined4 uVar5;
  undefined *puVar6;
  DWORD DVar7;
  uint *local_1c;
  int local_18;
  ushort local_14;
  undefined2 uStack_12;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048514f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(&local_18);
  local_8 = 0;
  bVar2 = FUN_00418e10(0x4b0770);
  _local_14 = CONCAT22(uStack_12,bVar2 / 0x14);
  bVar2 = FUN_00418e10(0x4b0770);
  DAT_0048b392 = (char)_local_14 + '0';
  cVar1 = (char)(((uint)bVar2 % 0x14) / 2);
  s_x_EEX_0048b393[0] = cVar1 + '0';
  DAT_0048b3a2 = (char)_local_14 + '0';
  s_x_EEX_0048b3a3[0] = cVar1 + '0';
  bVar2 = FUN_00418e10(0x4b0770);
  if ((bVar2 & 1) == 0) {
    local_1c = (uint *)&DAT_0048b390;
  }
  else {
    local_1c = (uint *)&DAT_0048b3a0;
  }
  iVar3 = FUN_00418f5c(&local_18,local_1c,0);
  if (iVar3 == 0) {
    FUN_00474bd7(&DAT_0048b3c4);
  }
  else {
    DVar4 = FUN_004193a5(&local_18);
    uVar5 = FUN_00480ff0(0);
    puVar6 = (undefined *)FUN_00480fe0(DVar4);
    FUN_00480ff0(uVar5);
    if (puVar6 == (undefined *)0x0) {
      FUN_00474bd7(&DAT_00486ef0);
    }
    else {
      DVar7 = FUN_00419184(&local_18,0,puVar6,DVar4);
      FUN_004192c5(&local_18);
      if ((DVar7 == DVar4) && (iVar3 = FUN_00410273(&DAT_00492f90,puVar6), iVar3 != 0)) {
        local_8 = 0xffffffff;
        FUN_00418f49(&local_18);
        ExceptionList = local_10;
        return 1;
      }
      FUN_00481020(puVar6);
      FUN_00474bd7(&DAT_0048b3dc);
    }
  }
  local_8 = 0xffffffff;
  FUN_00418f49(&local_18);
  ExceptionList = local_10;
  return 0;
}

