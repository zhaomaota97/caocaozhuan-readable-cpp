/* Ghidra pseudocode, not original source. Address: 0043fcc9 */

void __fastcall FUN_0043fcc9(int param_1)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  
  cVar1 = FUN_00418c90(param_1);
  if (cVar1 == '\x02') {
    uVar5 = 1;
    uVar4 = 1;
    cVar1 = *(char *)(param_1 + 7);
    iVar2 = FUN_00451aa4(0x4b4250);
    bVar3 = cVar1 - (char)(iVar2 / 0x30);
    cVar1 = *(char *)(param_1 + 6);
    iVar2 = FUN_00451a93(0x4b4250);
    FUN_0045218f(&DAT_004b4250,cVar1 - (char)(iVar2 / 0x30),bVar3,uVar4,uVar5);
  }
  return;
}

