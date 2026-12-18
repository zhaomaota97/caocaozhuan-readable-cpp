/* Ghidra pseudocode, not original source. Address: 00428b22 */

undefined4 __cdecl FUN_00428b22(short param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined2 extraout_var;
  
  uVar1 = FUN_0042896a(param_1);
  if (uVar1 < 0x80) {
    puVar3 = FUN_00426aa8(CONCAT22(extraout_var,uVar1));
    FUN_0042abf0((int)puVar3);
    if (param_1 == 0x1000) {
      DAT_0049cee4 = 0xffff;
    }
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffff;
  }
  return uVar2;
}

