/* Ghidra pseudocode, not original source. Address: 1000a922 */


void __cdecl FUN_1000a922(uint param_1,int param_2)

{
  uint uVar1;
  
  *(undefined1 *)(param_2 + 0x24) = 1;
  *(uint *)(param_2 + 0x20) = param_1;
  uVar1 = FUN_1000a8a0(param_1);
  *(undefined1 *)(param_2 + 0x1c) = 1;
  *(uint *)(param_2 + 0x18) = uVar1;
  return;
}

