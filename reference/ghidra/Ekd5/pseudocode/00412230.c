/* Ghidra pseudocode, not original source. Address: 00412230 */

undefined4 __cdecl FUN_00412230(void *param_1)

{
  undefined4 *puVar1;
  int local_10;
  int local_c;
  uint local_8;
  
  for (local_8 = 0; local_8 < 0x100; local_8 = local_8 + 1) {
    FUN_004184d1(param_1,local_8,0);
  }
  FUN_00426c32();
  for (local_10 = 0; local_10 < 0x73; local_10 = local_10 + 1) {
    puVar1 = (undefined4 *)FUN_00418dd0(&DAT_00492f90,local_10);
    *puVar1 = 0xffff;
    puVar1[2] = 0;
  }
  for (local_c = 0; *(int *)(&DAT_0048b350 + local_c * 4) != 0xffff; local_c = local_c + 1) {
    puVar1 = (undefined4 *)FUN_00418dd0(&DAT_00492f90,local_c);
    *puVar1 = *(undefined4 *)(&DAT_0048b350 + local_c * 4);
  }
  return 1;
}

