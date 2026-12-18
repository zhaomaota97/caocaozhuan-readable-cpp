/* Ghidra pseudocode, not original source. Address: 00429af7 */

void __cdecl FUN_00429af7(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  
  sVar1 = FUN_0042aa20(param_1);
  sVar2 = FUN_0042add0(param_1);
  sVar3 = FUN_0042aa20(param_2);
  sVar4 = FUN_0042add0(param_2);
  if ((sVar1 == sVar3) && (sVar2 == sVar4)) {
    FUN_0042af70(param_1);
    return;
  }
  FUN_0042855f(sVar1,sVar2,sVar3,sVar4);
  return;
}

