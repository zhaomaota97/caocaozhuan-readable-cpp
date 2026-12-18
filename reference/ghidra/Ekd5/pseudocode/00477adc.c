/* Ghidra pseudocode, not original source. Address: 00477adc */

byte __fastcall FUN_00477adc(ushort *param_1)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  undefined3 extraout_var;
  int iVar5;
  undefined2 extraout_var_00;
  
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    for (bVar2 = 0; bVar2 < 0x73; bVar2 = bVar2 + 1) {
      cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      if (cVar3 != '\0') {
        iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
        uVar4 = FUN_00409500(param_1);
        if (iVar5 == CONCAT22(extraout_var_00,uVar4)) {
          return bVar2;
        }
      }
    }
  }
  return 0xff;
}

