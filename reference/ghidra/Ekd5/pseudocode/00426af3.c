/* Ghidra pseudocode, not original source. Address: 00426af3 */

undefined4 __fastcall FUN_00426af3(undefined4 param_1,undefined4 param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (DAT_0049cee4 == -1) {
    uVar2 = 0;
  }
  else {
    iVar3 = FUN_00426abd(param_1,param_2);
    uVar1 = FUN_00418e50(iVar3);
    if ((uVar1 & 0x8000) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}

