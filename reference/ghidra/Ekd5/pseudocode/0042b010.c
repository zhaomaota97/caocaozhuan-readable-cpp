/* Ghidra pseudocode, not original source. Address: 0042b010 */

int __fastcall FUN_0042b010(int param_1)

{
  return *(int *)(param_1 + 0x10) +
         ((uint)*(ushort *)(param_1 + 0x2e) * 0x14 + (uint)*(ushort *)(param_1 + 0x2a)) * 0xc00;
}

