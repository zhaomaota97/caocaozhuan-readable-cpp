/* Ghidra pseudocode, not original source. Address: 00418238 */

undefined4 FUN_00418238(undefined4 param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  FUN_0040e180(&DAT_004b0770,uVar1 | param_2);
  FUN_004180c1((int *)&DAT_00492f90);
  uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  FUN_0040e180(&DAT_004b0770,uVar1 & ~param_2);
  return 0;
}

