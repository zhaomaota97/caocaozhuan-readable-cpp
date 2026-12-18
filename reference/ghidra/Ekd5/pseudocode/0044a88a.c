/* Ghidra pseudocode, not original source. Address: 0044a88a */

void __fastcall FUN_0044a88a(int param_1)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar1 = FUN_00455f7c(0x4b4250);
  iVar2 = FUN_00455fa3(0x4b4250);
  FUN_0047cae3(3);
  FUN_0047d1ca(7);
  FUN_0047d1f1(0,0x12,0);
  FUN_0041e5db();
  pbVar3 = (byte *)FUN_0040e090(&DAT_004af478);
  FUN_0047e09b((byte *)(uint)*(byte *)(param_1 + 0x508),(HGLOBAL)(uint)*(byte *)(param_1 + 0x509),
               (iVar1 / 0x30) * 6,(iVar2 / 0x30) * 6,pbVar3);
  FUN_0044a436(param_1);
  *(undefined4 *)(param_1 + 0x51c) = 0;
  FUN_0044a6db(param_1);
  FUN_0047cae3(3);
  FUN_0041e5f6();
  FUN_0047cae3(0);
  FUN_0047d1f1(4,0x12,0);
  SetActiveWindow(DAT_004b6a68);
  return;
}

