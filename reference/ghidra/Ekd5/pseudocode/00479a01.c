/* Ghidra pseudocode, not original source. Address: 00479a01 */

void __cdecl FUN_00479a01(uint param_1)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  BOOL BVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar5;
  undefined3 extraout_var_01;
  
  BVar4 = IsWindowVisible(DAT_004b7508);
  if ((BVar4 != 0) && (DAT_004b7504 < 0x200)) {
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var,bVar1) != 0) {
      bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + param_1 * 0x48));
      if (0x72 < bVar2) {
        return;
      }
      cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      if (cVar3 == '\x03') {
        if (*(uint *)(&DAT_004b6cf0 + DAT_004b7504 * 4) == param_1) {
          if (DAT_004b7504 != 0) {
            DAT_004b7504 = DAT_004b7504 - 1;
          }
          bVar1 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
          FUN_0047980d(CONCAT31(extraout_var_00,bVar1));
          param_1 = *(uint *)(&DAT_004b6cf0 + DAT_004b7504 * 4);
          if (0x1ff < param_1) {
            DAT_004b7504 = 0xffff;
            FUN_0047993a();
            return;
          }
        }
        else {
          uVar5 = FUN_00479694(param_1);
          if (uVar5 < DAT_004b7504) {
            bVar1 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
            FUN_0047980d(CONCAT31(extraout_var_01,bVar1));
            DAT_004b7504 = DAT_004b7504 - 1;
          }
        }
      }
    }
    if (*(uint *)(&DAT_004b6cf0 + DAT_004b7504 * 4) == param_1) {
      FUN_00479795(param_1);
    }
  }
  return;
}

