/* Ghidra pseudocode, not original source. Address: 0045f0e0 */

void FUN_0045f0e0(void)

{
  int iVar1;
  int iVar2;
  
  ShowWindow(DAT_004b5fe8,0);
  FUN_0047cae3(7);
  FUN_0047d340();
  FUN_0047d1f1(0,0x1f,0);
  FUN_0047cae3(0);
  SetParent(DAT_004b5fe8,DAT_004b6a68);
  ShowWindow(DAT_004b5fec,0);
  FUN_0047cae3(8);
  FUN_0047d340();
  FUN_0047d1f1(0,0x1f,0);
  FUN_0047cae3(0);
  SetParent(DAT_004b5fec,DAT_004b6a68);
  ShowWindow(DAT_004b600c,0);
  FUN_0047cae3(0x10);
  FUN_0047d340();
  FUN_0047d1f1(0,0x1f,0);
  FUN_0047cae3(0);
  SetParent(DAT_004b600c,DAT_004b6a68);
  iVar1 = FUN_00455e6b(0x4b4250);
  iVar1 = ((iVar1 + 7) / 0x30) * 0x30 + 0x28;
  iVar2 = FUN_00455e44(0x4b4250);
  FUN_0047d281(0,0x28,((iVar2 + 0x2f) / 0x30) * 0x30,iVar1);
  return;
}

