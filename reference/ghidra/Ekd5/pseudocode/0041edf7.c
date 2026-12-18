/* Ghidra pseudocode, not original source. Address: 0041edf7 */

void __cdecl FUN_0041edf7(int param_1,undefined1 *param_2,ushort param_3)

{
  ushort uVar1;
  
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1) {
    *param_2 = *(undefined1 *)(((param_1 + (uint)param_3) - (uint)uVar1) + -1);
    param_2 = param_2 + 1;
  }
  return;
}

