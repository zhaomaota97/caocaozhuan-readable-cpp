/* Ghidra pseudocode, not original source. Address: 0046e9f9 */

undefined4 __cdecl FUN_0046e9f9(HWND param_1)

{
  BOOL BVar1;
  int *piVar2;
  int iVar3;
  
  BVar1 = IsWindow(param_1);
  if (((BVar1 != 0) && (piVar2 = (int *)FUN_0046d1d5((int)param_1), piVar2 != (int *)0x0)) &&
     (iVar3 = (**(code **)(*piVar2 + 0x24))(), iVar3 == 1)) {
    return 1;
  }
  return 0;
}

