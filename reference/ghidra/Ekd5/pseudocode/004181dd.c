/* Ghidra pseudocode, not original source. Address: 004181dd */

undefined4 __fastcall FUN_004181dd(void *param_1)

{
  ushort uVar1;
  
  uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  FUN_0040e180(&DAT_004b0770,uVar1 | 0x20);
  FUN_00410077(param_1,1,(undefined4 *)&stack0x00000004,4);
  FUN_004180c1((int *)&DAT_00492f90);
  FUN_0040e180(&DAT_004b0770,uVar1);
  return 0;
}

