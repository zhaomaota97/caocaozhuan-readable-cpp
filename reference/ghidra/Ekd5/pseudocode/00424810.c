/* Ghidra pseudocode, not original source. Address: 00424810 */

void __fastcall FUN_00424810(byte *param_1)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  byte bVar4;
  undefined3 extraout_var;
  uint uVar5;
  undefined3 uVar10;
  int iVar6;
  undefined1 *puVar7;
  byte *pbVar8;
  undefined2 *puVar9;
  undefined2 extraout_var_00;
  byte *extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined8 uVar11;
  uint local_28;
  byte *local_1c;
  HGLOBAL local_18;
  
  bVar4 = 0;
  for (bVar1 = 0; bVar1 < 0x73; bVar1 = bVar1 + 1) {
    cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    if ((cVar2 == '\x02') &&
       (bVar3 = FUN_0042097a(*param_1,(uint)param_1[0xc]), CONCAT31(extraout_var,bVar3) != 0)) {
      param_1[bVar4 + 0xd] = bVar1;
      bVar4 = bVar4 + 1;
    }
  }
  bVar1 = 0;
  while (param_1[bVar1 + 0xd] != 0xff) {
    param_1[0xc] = param_1[bVar1 + 0xd];
    uVar5 = FUN_0047fb13(7);
    pbVar8 = extraout_EDX;
    switch(uVar5) {
    case 0:
      param_1[bVar1 + 0x255] = 0x71;
      pbVar8 = param_1;
      break;
    case 1:
      param_1[bVar1 + 0x255] = 0x72;
      pbVar8 = extraout_EDX;
      break;
    case 2:
      (param_1 + 0x255)[(int)(uint)bVar1] = 0x74;
      pbVar8 = (byte *)(uint)bVar1;
      break;
    case 3:
      param_1[bVar1 + 0x255] = 0x70;
      pbVar8 = param_1;
      break;
    case 4:
      param_1[bVar1 + 0x255] = 0x6f;
      pbVar8 = extraout_EDX;
      break;
    case 5:
      (param_1 + 0x255)[(int)(uint)bVar1] = 0xaf;
      pbVar8 = (byte *)(uint)bVar1;
      break;
    case 6:
      uVar5 = FUN_0043c548(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24,*param_1,
                           CONCAT31((int3)((uint)extraout_EDX >> 8),param_1[1]),0);
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = -uVar5;
      param_1[bVar1 + 0x255] = 0x80;
      pbVar8 = param_1;
    }
    uVar5 = FUN_00420efb(param_1,CONCAT31((int3)((uint)pbVar8 >> 8),bVar1));
    if (*(uint *)(param_1 + 0x2d0) < uVar5) {
      local_28 = FUN_00420efb(param_1,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),bVar1));
    }
    else {
      local_28 = *(uint *)(param_1 + 0x2d0);
    }
    *(uint *)(param_1 + 0x2d0) = local_28;
    uVar5 = FUN_0042128b(param_1);
    if (*(uint *)(param_1 + 0x2d4) < uVar5) {
      uVar5 = FUN_0042128b(param_1);
    }
    else {
      uVar5 = *(uint *)(param_1 + 0x2d4);
    }
    *(uint *)(param_1 + 0x2d4) = uVar5;
    uVar5 = FUN_004213a3(param_1,CONCAT31((int3)(uVar5 >> 8),bVar1));
    *(uint *)(param_1 + (uint)bVar1 * 4 + 0x2d8) = uVar5;
    bVar1 = bVar1 + 1;
  }
  FUN_004214bf(param_1);
  FUN_00425452((int)param_1);
  bVar1 = FUN_0041c2d0(0x4b3d08);
  if ((bVar1 & 3) < 2) {
    FUN_00406730(0x4b3d08);
    FUN_00406730(0x4b3d08);
  }
  FUN_00453b13(&DAT_004b4250);
  bVar1 = 0;
  while (param_1[bVar1 + 0xd] != 0xff) {
    uVar10 = (undefined3)(param_1[bVar1 + 0x255] - 0x6f >> 8);
    switch(param_1[bVar1 + 0x255]) {
    case 0x6f:
      FUN_00420cb2(0x17,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x19,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x1b,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x1d,param_1[bVar1 + 0xd]);
      break;
    case 0x70:
      FUN_00420e25(0x21,CONCAT31(uVar10,param_1[bVar1 + 0xd]));
      break;
    case 0x71:
      FUN_00420e25(0x1f,CONCAT31(uVar10,param_1[bVar1 + 0xd]));
      break;
    case 0x72:
      FUN_00420e25(0x23,CONCAT31(uVar10,param_1[bVar1 + 0xd]));
      break;
    case 0x74:
      FUN_00420e25(0x25,CONCAT31(uVar10,param_1[bVar1 + 0xd]));
      break;
    case 0x80:
      iVar6 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24));
      FUN_0043f6cd((int *)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24),
                   (uint)param_1[bVar1 + 0xd],iVar6 - *(int *)(param_1 + (uint)bVar1 * 4 + 0x84));
      break;
    case 0xaf:
      FUN_00420cb2(0x31,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x33,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x35,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x37,param_1[bVar1 + 0xd]);
      FUN_00420cb2(0x30,param_1[bVar1 + 0xd]);
    }
    if (param_1[bVar1 + 0x255] != 0) {
      FUN_0042c4e0();
      FUN_0047467a(&DAT_004b69b0,0x7c,1);
      FUN_00403340(&DAT_004b1b18,2);
      puVar7 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24));
      FUN_004065a0(param_1 + 0x2cb,puVar7);
      FUN_0045503f(&DAT_004b4250,param_1[0x2cb],param_1[0x2cc]);
      pbVar8 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24));
      FUN_004544d3(&DAT_004b4250,pbVar8);
      puVar9 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24));
      uVar11 = FUN_0044fa7e(CONCAT22(extraout_var_00,*puVar9));
      local_1c = (byte *)uVar11;
      local_18 = (HGLOBAL)((ulonglong)uVar11 >> 0x20);
      FUN_0043eb1f(local_1c,local_18,(uint)param_1[bVar1 + 0xd]);
    }
    bVar1 = bVar1 + 1;
  }
  param_1[0x4ac] = 1;
  param_1[0x4ad] = 0;
  param_1[0x4ae] = 0;
  param_1[0x4af] = 0;
  return;
}

