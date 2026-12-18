/* Ghidra pseudocode, not original source. Address: 004486f4 */

void __fastcall FUN_004486f4(void *param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  char *pcVar4;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004855a0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041e5db();
  FUN_00473202(*(byte **)((int)param_1 + 0x68),*(HGLOBAL *)((int)param_1 + 0x70),0x270,0x180,1,0);
  for (local_118 = 0; local_118 < 0xc; local_118 = local_118 + 1) {
    FUN_0047d1f1(4,0x19 - (local_118 >> 1),0);
    FUN_0047d4be(*(int *)((int)param_1 + 0x68),*(int *)((int)param_1 + 0x74) + -0xc + local_118,
                 *(int *)((int)param_1 + 0x6c) + -1,*(int *)((int)param_1 + 0x74) + -0xc + local_118
                 ,0xffff);
    FUN_0047d4be(*(int *)((int)param_1 + 0x6c) + -0xc + local_118,*(int *)((int)param_1 + 0x70),
                 *(int *)((int)param_1 + 0x6c) + -0xc + local_118,*(int *)((int)param_1 + 0x74) + -1
                 ,0xffff);
  }
  for (local_118 = 0; local_118 < 8; local_118 = local_118 + 1) {
    if (local_118 < 3) {
      FUN_0047d1f1(4,0x13,0);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,*(int *)((int)param_1 + 0x6c) + -1,
                   *(int *)((int)param_1 + 0x70) + local_118,0xffff);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x68) + local_118,*(int *)((int)param_1 + 0x74) + -1,
                   0xffff);
    }
    else if (local_118 < 5) {
      FUN_0047d1f1(4,local_118 + 0x11,0);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,*(int *)((int)param_1 + 0x6c) + -1,
                   *(int *)((int)param_1 + 0x70) + local_118,0xffff);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x68) + local_118,*(int *)((int)param_1 + 0x74) + -1,
                   0xffff);
    }
    else {
      FUN_0047d1f1(4,local_118 + 0x11,0);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x6c) + -1 + (local_118 - 4) * -3,
                   *(int *)((int)param_1 + 0x70) + local_118,0xffff);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x74) + -1 + (local_118 - 4) * -3,0xffff);
    }
  }
  FUN_0041e5f6();
  uVar1 = FUN_0041c2b0(0x4b0770);
  *(undefined1 *)((int)param_1 + 100) = uVar1;
  FUN_004745fe(&DAT_004b69b8,10);
  FUN_00403340(&DAT_004b1b18,10);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_00443a0d(param_1,0,0);
  FUN_00443773(param_1,0,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_00443534((int)param_1);
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_00443a0d(param_1,1,0);
  FUN_00443773(param_1,1,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x4b);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_0041fb35(local_114,(uint *)s_LOGO_E5_0048baf0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_114,5,puVar2);
  FUN_004192c5(local_114);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b(*(byte **)((int)param_1 + 0x68),*(HGLOBAL *)((int)param_1 + 0x70),0x270,0x180,pbVar3)
  ;
  for (local_118 = 0; local_118 < 0xc; local_118 = local_118 + 1) {
    FUN_0047d1f1(4,0x1f - local_118,0);
    FUN_0047d4be(*(int *)((int)param_1 + 0x68),*(int *)((int)param_1 + 0x74) + -0xc + local_118,
                 *(int *)((int)param_1 + 0x6c) + -1,*(int *)((int)param_1 + 0x74) + -0xc + local_118
                 ,0xffff);
    FUN_0047d4be(*(int *)((int)param_1 + 0x6c) + -0xc + local_118,*(int *)((int)param_1 + 0x70),
                 *(int *)((int)param_1 + 0x6c) + -0xc + local_118,*(int *)((int)param_1 + 0x74) + -1
                 ,0xffff);
  }
  for (local_118 = 0; local_118 < 8; local_118 = local_118 + 1) {
    if (local_118 < 3) {
      FUN_0047d1f1(4,0x13,0);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,*(int *)((int)param_1 + 0x6c) + -1,
                   *(int *)((int)param_1 + 0x70) + local_118,0xffff);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x68) + local_118,*(int *)((int)param_1 + 0x74) + -1,
                   0xffff);
    }
    else if (local_118 < 5) {
      FUN_0047d1f1(4,local_118 + 0x11,0);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,*(int *)((int)param_1 + 0x6c) + -1,
                   *(int *)((int)param_1 + 0x70) + local_118,0xffff);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x68) + local_118,*(int *)((int)param_1 + 0x74) + -1,
                   0xffff);
    }
    else {
      FUN_0047d1f1(4,(local_118 - 5) * 3 + 0x16,0);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x6c) + -1 + (local_118 - 4) * -3,
                   *(int *)((int)param_1 + 0x70) + local_118,0xffff);
      FUN_0047d4be(*(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x70) + local_118,
                   *(int *)((int)param_1 + 0x68) + local_118,
                   *(int *)((int)param_1 + 0x74) + -1 + (local_118 - 4) * -3,0xffff);
    }
  }
  FUN_00443a0d(param_1,0,0);
  FUN_00443a0d(param_1,1,0);
  FUN_00443773(param_1,0,1);
  FUN_00443773(param_1,1,1);
  FUN_0041e5f6();
  pcVar4 = (char *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e251(*(int *)((int)param_1 + 0x68),*(int *)((int)param_1 + 0x70),0x270,0x180,pcVar4);
  pcVar4 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x24000,0,4);
  FUN_0047e251(*(int *)((int)param_1 + 0x78),*(int *)((int)param_1 + 0x80) + -0x10,0x270,0x80,pcVar4
              );
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

