/* Ghidra pseudocode, not original source. Address: 00414b62 */

undefined4 __cdecl FUN_00414b62(void *param_1)

{
  bool bVar1;
  bool bVar2;
  byte bVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar7;
  int iVar8;
  undefined3 extraout_var_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined8 uVar9;
  byte local_c;
  uint local_8;
  
  uVar4 = FUN_004183f7(param_1,2);
  local_8 = uVar4 & 0xffff;
  if ((uVar4 & 0xffff) == 0x8000) {
    uVar5 = 5;
  }
  else {
    uVar6 = FUN_004183f7(param_1,4);
    if (uVar6 == 0x80000000) {
      uVar5 = 5;
    }
    else {
      bVar1 = FUN_0040b922();
      if (((CONCAT31(extraout_var,bVar1) != 0) && (0x3ff < (uVar4 & 0xffff))) &&
         ((uVar4 & 0xffff) < 0x403)) {
        local_8 = FUN_0045602b((int *)&DAT_004b5df0);
        local_8 = local_8 & 0xffff;
      }
      bVar3 = 0xff;
      bVar1 = false;
      bVar2 = FUN_0040b922();
      if (CONCAT31(extraout_var_00,bVar2) != 0) {
        bVar3 = FUN_00477adc((ushort *)(&DAT_004a1b68 + local_8 * 0x48));
        if (bVar3 != 0xff) {
          iVar7 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
          iVar8 = FUN_0040721b(&DAT_004a1b68 + local_8 * 0x48,extraout_EDX);
          bVar1 = iVar7 == iVar8;
        }
      }
      local_c = (byte)uVar6;
      FUN_004073b8(&DAT_004a1b68 + local_8 * 0x48,local_c,0);
      bVar2 = FUN_0040b922();
      if (((CONCAT31(extraout_var_01,bVar2) != 0) && (bVar3 != 0xff)) && (bVar1)) {
        uVar9 = FUN_0040721b(&DAT_004a1b68 + local_8 * 0x48,extraout_EDX_00);
        FUN_0043f6cd((int *)(&DAT_004b2c50 + (uint)bVar3 * 0x24),(int)((ulonglong)uVar9 >> 0x20),
                     (uint)uVar9);
        uVar9 = FUN_0040724a(&DAT_004a1b68 + local_8 * 0x48,extraout_EDX_01);
        FUN_0043f70e((int *)(&DAT_004b2c50 + (uint)bVar3 * 0x24),(int)((ulonglong)uVar9 >> 0x20),
                     (uint)uVar9);
      }
      FUN_00479a01(local_8);
      uVar5 = 1;
    }
  }
  return uVar5;
}

