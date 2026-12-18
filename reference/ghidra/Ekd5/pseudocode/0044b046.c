/* Ghidra pseudocode, not original source. Address: 0044b046 */

void FUN_0044b046(int *param_1,int param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  uint local_134;
  uint local_120;
  HGLOBAL local_11c;
  int local_118 [65];
  char *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485614;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  local_14 = &DAT_0048e184;
  bVar1 = 0;
  for (local_120 = 0; local_120 < 3; local_120 = local_120 + 1) {
    if (*(char *)(param_3 + local_120) != -1) {
      bVar1 = bVar1 + 1;
    }
  }
  if (bVar1 != 0) {
    FUN_00453b13(&DAT_004b4250);
    param_1[1] = param_1[1] + param_2 * -4;
    param_1[3] = param_1[3] + param_2 * -4;
    FUN_0041e5db();
    FUN_0041ecf8(*param_1,param_1[1],param_1[2],param_1[3],param_2,2,0x3a,local_14,1);
    FUN_0041ecf8(*param_1,param_1[1],param_1[2],param_1[3],param_2,1,0x37,local_14,1);
    FUN_0047d239(4,0x12,0);
    FUN_0041e9b4(param_1,param_2 / 2,param_2,local_14,1,0,0);
    FUN_0041e5f6();
    param_1[3] = param_1[3] + param_2 * 2;
    iVar2 = (param_1[2] - *param_1) / 2;
    iVar3 = iVar2 + -0x78;
    local_11c = (HGLOBAL)((param_1[3] - param_1[1]) / 2);
    if (bVar1 < 3) {
      local_11c = (HGLOBAL)((int)local_11c + 0x60);
    }
    for (local_134 = 0; local_134 < 3; local_134 = local_134 + 1) {
      if (*(char *)(param_3 + local_134) != -1) {
        FUN_00403340(&DAT_004b1b18,0x14);
        FUN_0042c4e0();
        FUN_0041e5db();
        for (local_120 = 0; local_120 < 5; local_120 = local_120 + 1) {
          pbVar4 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x18dc0,0,4);
          FUN_0047e09b((byte *)(iVar3 + local_120 * 0x30),local_11c,0x30,0x30,pbVar4);
        }
        for (local_120 = 0; local_120 < 3; local_120 = local_120 + 1) {
          FUN_0047d1f1(4,local_120 * 2 + 0x83,0);
          FUN_0047d4be(iVar3 + local_120,(int)local_11c + local_120 + 0x30,iVar2 + 0x78,
                       (int)local_11c + local_120 + 0x30,0xffff);
          FUN_0047d4be(iVar2 + 0x78 + local_120,(int)local_11c + local_120,iVar2 + 0x78 + local_120,
                       (int)local_11c + 0x32,0xffff);
        }
        FUN_0047d1f1(4,0x80,0);
        FUN_0047d4be(iVar3,(int)local_11c + -1,iVar2 + 0x78,(int)local_11c + -1,0xffff);
        FUN_0047d4be(iVar2 + -0x79,(int)local_11c + -1,iVar2 + -0x79,(int)local_11c + 0x30,0xffff);
        FUN_0041fb35(local_118,(uint *)s_ITEM_E5_0048bbf0);
        puVar5 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_118,(uint)*(byte *)(param_3 + local_134),puVar5);
        FUN_004192c5(local_118);
        uVar6 = 4;
        pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_00451913((byte *)(iVar2 + -0x68),(HGLOBAL)((int)local_11c + 8),0x20,0x20,pbVar4,uVar6);
        FUN_0040ed36(&DAT_00492f38,4);
        FUN_0040ed0a(&DAT_00492f38,0);
        FUN_0040ec84(&DAT_00492f38,0xac);
        FUN_0040ecbc(&DAT_00492f38,0);
        MoveToXY(&DAT_00492f38,((int)(iVar3 + (iVar3 >> 0x1f & 7U)) >> 3) + 10,(int)local_11c + 0x10
                );
        FUN_0045f710(&DAT_004a1140 + (uint)*(byte *)(param_3 + local_134) * 0x19);
        FUN_0040faa0();
        FUN_0041e5f6();
        local_11c = (HGLOBAL)((int)local_11c + 0x60);
      }
    }
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
    FUN_0042c646(0x1e);
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

