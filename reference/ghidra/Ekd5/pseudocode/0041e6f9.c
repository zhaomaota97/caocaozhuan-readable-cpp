/* Ghidra pseudocode, not original source. Address: 0041e6f9 */

void FUN_0041e6f9(void)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  HCURSOR local_14;
  
  uVar4 = 0;
  do {
    FUN_0041e5db();
    FUN_0041e6a3(0,0x28,0x280,0x1b8,0,0x81);
    FUN_0047d1f1(4,0x1f,0);
    for (uVar1 = 0x60; uVar1 + 0x70 < 0x1e0; uVar1 = uVar1 + 0x70) {
      for (uVar3 = 0x30; uVar3 + 0x70 < 0x280; uVar3 = uVar3 + 0x70) {
        FUN_0041e6e2((uint)uVar4,&DAT_004ad0a8);
        FUN_0041e8ba((byte *)(uint)uVar3,(HGLOBAL)(uint)uVar1,&DAT_004ad0a8);
        MoveToXY(&DAT_00492f38,(int)(uint)uVar3 >> 3,uVar1 - 0x14);
        FUN_0040ed0a(&DAT_00492f38,1);
        FUN_0040ec84(&DAT_00492f38,0x12);
        FUN_0040ecf4(&DAT_00492f38,0x18);
        if (uVar4 < 8) {
          FUN_0040faa0();
        }
        else {
          FUN_0040faa0();
        }
        FUN_0040ed0a(&DAT_00492f38,0);
        uVar4 = uVar4 + 1;
        if (uVar4 == 0xe4) {
          FUN_0041e5f6();
          SetCursor(local_14);
          FUN_0042c615();
          return;
        }
      }
    }
    FUN_0041e5f6();
    iVar2 = FUN_0042c615();
    if (iVar2 == 2) {
      return;
    }
  } while( true );
}

