/* Ghidra pseudocode, not original source. Address: 0044c74d */

undefined4 __fastcall FUN_0044c74d(int param_1)

{
  char cVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  byte bVar5;
  
  if (*(char *)(param_1 + 1) == '\0') {
    for (bVar5 = 0; bVar5 < 0x24; bVar5 = bVar5 + 1) {
      cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
      if ((cVar1 == '\x03') ||
         (cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24)), cVar1 == '\x04')) {
        uVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
        iVar4 = FUN_0044f860(&DAT_00492f90,(ushort)uVar3);
        if (iVar4 != 0) {
          FUN_0044f880(&DAT_00492f90);
          return 1;
        }
      }
    }
    iVar4 = FUN_0045f670((undefined4 *)&DAT_004b2c50);
    if (iVar4 == 0) {
      cVar1 = '\0';
      for (bVar5 = 0; bVar5 < 0x10; bVar5 = bVar5 + 1) {
        cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
        if ((cVar2 == '\x02') ||
           (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24)), cVar2 == '\x01')) {
          cVar1 = cVar1 + '\x01';
        }
      }
      if (cVar1 == '\0') {
        FUN_0044f880(&DAT_00492f90);
        return 1;
      }
    }
    else {
      cVar1 = FUN_0044c8e6(0,'\0',0,0,0,0);
      if (cVar1 == '\0') {
        FUN_0044f880(&DAT_00492f90);
        return 1;
      }
    }
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

