/* Ghidra pseudocode, not original source. Address: 00416e17 */

undefined4 __cdecl FUN_00416e17(void *param_1)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined3 extraout_var;
  uint uVar6;
  undefined2 *puVar7;
  byte bVar8;
  byte local_10;
  byte bStack_f;
  
  uVar4 = FUN_004183f7(param_1,2);
  if ((uVar4 & 0xffff) == 0x8000) {
    uVar5 = 5;
  }
  else {
    bVar1 = FUN_0040b922();
    if (((CONCAT31(extraout_var,bVar1) == 0) || ((uVar4 & 0xffff) == 0xffff)) ||
       (0x1ff < (uVar4 & 0xffff))) {
      uVar5 = 0;
    }
    else {
      bVar2 = 0;
      while ((bVar2 < 0x73 &&
             ((uVar6 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24)),
              uVar6 != (uVar4 & 0xffff) ||
              (cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24)), cVar3 != '\x02')))))
      {
        bVar2 = bVar2 + 1;
      }
      if (bVar2 < 0x73) {
        puVar7 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
        bStack_f = (byte)((ushort)*puVar7 >> 8);
        local_10 = (byte)*puVar7;
        FUN_0045503f(&DAT_004b4250,local_10,bStack_f);
        FUN_0044049e(&DAT_004b2c50 + (uint)bVar2 * 0x24);
        for (bVar8 = 0; bVar8 < 3; bVar8 = bVar8 + 1) {
          FUN_00453a40(&DAT_004b4250,bVar2);
          FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
          FUN_00403340(&DAT_004b1b18,10);
          FUN_0042c4e0();
          FUN_00453a40(&DAT_004b4250,0xff);
          FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
          FUN_00403340(&DAT_004b1b18,10);
          FUN_0042c4e0();
        }
        FUN_00453e32(&DAT_004b4250);
        uVar5 = 1;
      }
      else {
        uVar5 = 0;
      }
    }
  }
  return uVar5;
}

