/* Ghidra pseudocode, not original source. Address: 0047fd13 */

void __cdecl FUN_0047fd13(undefined4 *param_1,uint param_2,undefined1 param_3)

{
  uint uVar1;
  
  for (uVar1 = param_2 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
    *param_1 = CONCAT22(CONCAT11(param_3,param_3),CONCAT11(param_3,param_3));
    param_1 = param_1 + 1;
  }
  for (uVar1 = param_2 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(undefined1 *)param_1 = param_3;
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  return;
}

