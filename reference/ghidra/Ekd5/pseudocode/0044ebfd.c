/* Ghidra pseudocode, not original source. Address: 0044ebfd */

void __fastcall FUN_0044ebfd(int param_1)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  byte bVar4;
  undefined1 uVar5;
  int iVar6;
  undefined3 extraout_var;
  byte bVar8;
  byte bVar9;
  int local_8;
  uint uVar7;
  
  FUN_00476176(&DAT_004b6bc0,0);
  FUN_004759bc(0);
  FUN_0044a421(param_1);
  FUN_00479bf1();
  UpdateWindow(DAT_004b6a68);
  if (*(char *)(param_1 + 1) == '\x02') {
    local_8 = 0;
    while ((local_8 != 4 && (local_8 != 2))) {
      local_8 = FUN_004180c1((int *)&DAT_00492f90);
      FUN_0047eac4();
    }
    for (bVar1 = 0; bVar1 < 0x23; bVar1 = bVar1 + 1) {
      cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      if (cVar2 == '\x02') {
        iVar6 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        bVar3 = FUN_0041a190(iVar6);
        if (CONCAT31(extraout_var,bVar3) != 0) {
          bVar9 = 0xff;
          bVar8 = 1;
          iVar6 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          bVar4 = FUN_0044f9c0((int)(&DAT_004a1b68 + iVar6 * 0x48));
          uVar7 = FUN_0047fab5(bVar4,bVar8,bVar9);
          uVar5 = (undefined1)uVar7;
          iVar6 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          FUN_00443180(&DAT_004a1b68 + iVar6 * 0x48,uVar5);
        }
      }
    }
    FUN_004764b8();
    FUN_0047b4f7();
    FUN_0044ed5b();
    FUN_004180c1((int *)&DAT_00492f90);
  }
  return;
}

