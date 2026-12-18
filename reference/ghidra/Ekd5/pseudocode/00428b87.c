/* Ghidra pseudocode, not original source. Address: 00428b87 */

undefined4 __cdecl FUN_00428b87(short param_1,short param_2,short param_3)

{
  ushort uVar1;
  undefined *this;
  undefined4 uVar2;
  undefined2 extraout_var;
  
  uVar1 = FUN_0042896a(param_1);
  if (uVar1 < 0x80) {
    this = FUN_00426aa8(CONCAT22(extraout_var,uVar1));
    FUN_0042acb0(this,0);
    if (param_2 != -1) {
      FUN_0042af30(this,param_2);
      FUN_0042a4b0(this,param_2);
    }
    if (param_3 != -1) {
      FUN_0042af50(this,param_3);
    }
    FUN_00428b05();
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

