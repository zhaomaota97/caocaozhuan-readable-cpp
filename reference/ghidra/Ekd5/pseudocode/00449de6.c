/* Ghidra pseudocode, not original source. Address: 00449de6 */

void __cdecl FUN_00449de6(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (param_1 == 0) {
    FUN_0047bc88(0);
    FUN_004759bc(0);
    FUN_0044f960(&DAT_004b5f80,0);
  }
  else {
    iVar1 = FUN_0044f920(0x4b3d08);
    FUN_0047bc88(iVar1);
    uVar2 = FUN_0044f920(0x4b3d08);
    FUN_004759bc(uVar2);
    uVar3 = FUN_0044f920(0x4b3d08);
    FUN_0044f960(&DAT_004b5f80,uVar3);
  }
  return;
}

