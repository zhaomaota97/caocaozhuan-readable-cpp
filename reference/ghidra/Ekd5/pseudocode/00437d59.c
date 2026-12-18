/* Ghidra pseudocode, not original source. Address: 00437d59 */

undefined4 __thiscall FUN_00437d59(void *this,undefined1 *param_1)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 uVar6;
  char cVar7;
  uint local_c;
  uint local_8;
  
  FUN_0045f710(&local_c);
  cVar7 = '!';
  iVar4 = FUN_0045f670(this);
  iVar4 = FUN_00407a09(&DAT_004a1b68 + iVar4 * 0x48,extraout_EDX,cVar7);
  if (iVar4 == 0) {
    local_8 = local_8 & 0xffffff00;
    uVar6 = extraout_EDX_00;
    while ((local_8 & 0xff) < 4) {
      puVar5 = FUN_004359f5(param_1,CONCAT31((int3)((uint)uVar6 >> 8),(char)local_8));
      FUN_004065a0(&local_c,puVar5);
      uVar6 = extraout_EDX_01;
      if (((local_c & 0xff) != 0xff) &&
         (bVar1 = FUN_00435884((byte *)&local_c), uVar6 = extraout_EDX_02, bVar1 != 0xff)) {
        bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        bVar3 = FUN_00406710((int)this);
        uVar6 = extraout_EDX_03;
        if (CONCAT31(extraout_var,bVar2) != CONCAT31(extraout_var_00,bVar3)) {
          return 1;
        }
      }
      local_8 = CONCAT31(local_8._1_3_,(char)local_8 + '\x01');
    }
  }
  return 0;
}

