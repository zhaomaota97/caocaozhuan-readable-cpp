/* Ghidra pseudocode, not original source. Address: 00427f54 */

undefined4 __cdecl FUN_00427f54(uint param_1,short param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  if (param_2 == 0) {
    uVar2 = (undefined2)((ulonglong)param_1 / 10000 >> 0x10);
    uVar1 = (undefined2)((ulonglong)param_1 / 10000);
  }
  else {
    uVar2 = (undefined2)(param_1 / 10000 >> 0x10);
    uVar1 = (undefined2)((ulonglong)param_1 % 10000);
  }
  return CONCAT22(uVar2,uVar1);
}

