/* Ghidra pseudocode, not original source. Address: 0044c658 */

undefined4 __fastcall FUN_0044c658(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  byte bVar4;
  
  if (*(char *)(param_1 + 1) == '\0') {
    for (bVar4 = 0x23; bVar4 < 0x74; bVar4 = bVar4 + 1) {
      cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar4 * 0x24));
      if ((cVar1 == '\x03') ||
         (cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar4 * 0x24)), cVar1 == '\x04')) {
        uVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar4 * 0x24));
        iVar3 = FUN_0044f7d0(&DAT_00492f90,(ushort)uVar2);
        if (iVar3 != 0) {
          FUN_0044f840(&DAT_00492f90);
          return 1;
        }
      }
    }
    cVar1 = FUN_0044c8e6(5,'\0',0,0,0,0);
    if (cVar1 == '\0') {
      FUN_0044f840(&DAT_00492f90);
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

