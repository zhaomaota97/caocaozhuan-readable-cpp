/* Ghidra pseudocode, not original source. Address: 004036f9 */

void __cdecl FUN_004036f9(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  undefined4 uVar5;
  
  iVar1 = FUN_00451a93(0x4b4250);
  iVar2 = FUN_00451aa4(0x4b4250);
  uVar4 = (uint)DAT_004b422c;
  FUN_0041e5db();
  uVar5 = 0;
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4a8,
                                (param_1 + iVar1 / 0x30 + (param_2 + iVar2 / 0x30) * uVar4) * 0x900,
                                0,4);
  FUN_00451913((byte *)(param_1 * 0x30),(HGLOBAL)(param_2 * 0x30 + 0x38),0x30,0x30,pbVar3,uVar5);
  FUN_0041e5f6();
  return;
}

