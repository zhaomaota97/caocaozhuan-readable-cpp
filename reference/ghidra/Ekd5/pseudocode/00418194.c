/* Ghidra pseudocode, not original source. Address: 00418194 */

undefined4 __fastcall FUN_00418194(void *param_1)

{
  ushort uVar1;
  undefined4 local_8;
  
  uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  FUN_0040e180(&DAT_004b0770,uVar1 & 0xffdf);
  local_8 = 0xffff;
  FUN_00410077(param_1,1,&local_8,4);
  return 0;
}

