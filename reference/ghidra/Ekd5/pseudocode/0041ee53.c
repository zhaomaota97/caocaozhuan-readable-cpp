/* Ghidra pseudocode, not original source. Address: 0041ee53 */

void __cdecl FUN_0041ee53(ushort param_1,int param_2,int param_3,int param_4)

{
  ushort uVar1;
  
  for (uVar1 = 0; (int)(uint)uVar1 < param_2; uVar1 = uVar1 + 1) {
    FUN_0041edf7(param_3 + (uint)param_1 * (uint)uVar1,
                 (undefined1 *)(param_4 + (uint)param_1 * (uint)uVar1),param_1);
  }
  return;
}

