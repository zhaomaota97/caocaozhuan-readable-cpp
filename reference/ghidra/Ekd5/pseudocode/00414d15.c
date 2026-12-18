/* Ghidra pseudocode, not original source. Address: 00414d15 */

undefined4 __cdecl FUN_00414d15(void *param_1)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined3 extraout_var;
  int iVar5;
  undefined3 extraout_var_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  byte local_14 [4];
  uint local_10;
  undefined2 local_c;
  undefined2 uStack_a;
  uint local_8;
  
  uVar3 = FUN_004183f7(param_1,2);
  local_8 = CONCAT22(local_8._2_2_,(short)uVar3);
  if ((uVar3 & 0xffff) == 0x8000) {
    uVar4 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,3);
    _local_c = CONCAT22(uStack_a,(short)uVar3);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar4 = 5;
    }
    else {
      bVar1 = FUN_0040b922();
      if (((CONCAT31(extraout_var,bVar1) != 0) && (0x3ff < (local_8 & 0xffff))) &&
         ((local_8 & 0xffff) < 0x403)) {
        iVar5 = FUN_0045602b((int *)&DAT_004b5df0);
        local_8 = CONCAT22(local_8._2_2_,(short)iVar5);
      }
      if ((local_8 & 0xffff) < 0x200) {
        FUN_0040dff0(&DAT_004a1b68 + (local_8 & 0xffff) * 0x48,(undefined1)local_c);
        local_10 = local_10 & 0xffffff00;
        uVar4 = extraout_EDX;
        while ((local_10 & 0xff) < 3) {
          FUN_0040e030(&DAT_004a1b68 + (local_8 & 0xffff) * 0x48,(undefined2 *)local_14,
                       CONCAT31((int3)((uint)uVar4 >> 8),(char)local_10));
          uVar3 = FUN_00407907(&DAT_004a1b68 + (local_8 & 0xffff) * 0x48,local_14[0]);
          uVar4 = extraout_EDX_00;
          if (uVar3 == 0) {
            FUN_00407dc4(&DAT_004a1b68 + (local_8 & 0xffff) * 0x48,(char)local_10);
            uVar4 = extraout_EDX_01;
          }
          local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
        }
        bVar1 = FUN_0040b922();
        if (CONCAT31(extraout_var_00,bVar1) != 0) {
          bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + (local_8 & 0xffff) * 0x48));
          if (bVar2 != 0xff) {
            FUN_0043fe2c((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
            FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
          }
        }
        FUN_00479a01(local_8 & 0xffff);
      }
      uVar4 = 1;
    }
  }
  return uVar4;
}

