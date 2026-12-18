/* Ghidra pseudocode, not original source. Address: 004290fb */

undefined4 __cdecl FUN_004290fb(short param_1)

{
  ushort uVar1;
  short sVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined2 extraout_var;
  
  uVar1 = FUN_0042896a(param_1);
  if (uVar1 < 0x80) {
    puVar4 = FUN_00426aa8(CONCAT22(extraout_var,uVar1));
    sVar2 = FUN_00418e70((int)puVar4);
    if (sVar2 == 4) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  else {
    uVar3 = 0xffff;
  }
  return uVar3;
}

