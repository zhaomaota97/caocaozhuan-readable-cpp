/* Ghidra pseudocode, not original source. Address: 00455cb2 */

void __fastcall FUN_00455cb2(void *param_1)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  uint local_8;
  
  local_8 = 10;
  FUN_0042b81b(10);
  FUN_00453e81(param_1,1);
  FUN_0042c4cb(4);
  while (iVar2 = FUN_0042c56b(), iVar2 == 0) {
    bVar1 = FUN_0042f7f0((uint *)&DAT_004b1b18);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_8 = local_8 ^ 1;
      FUN_0042b81b(local_8);
      FUN_00453ea8((int)param_1);
      FUN_00406730(0x4b3d08);
      FUN_00453b13(param_1);
      FUN_0042c4cb(4);
    }
  }
  FUN_00453e81(param_1,0);
  FUN_0042b81b(0);
  return;
}

