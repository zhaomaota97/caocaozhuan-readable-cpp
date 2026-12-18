/* Ghidra pseudocode, not original source. Address: 004117a1 */

byte __cdecl FUN_004117a1(void *param_1)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int local_10;
  int local_c;
  
  bVar2 = 1;
  uVar3 = FUN_004183f7(param_1,0x35);
  if ((uVar3 & 0xffff) == 0x8000) {
    bVar2 = 5;
  }
  else {
    for (local_c = 0; local_c < (int)(uVar3 & 0xffff); local_c = local_c + 1) {
      uVar4 = FUN_004183f7(param_1,1);
      if ((uVar4 & 0xffff) == 0x8000) {
        return 5;
      }
      bVar1 = FUN_004184b2(param_1,uVar4 & 0xffff);
      bVar2 = bVar2 & CONCAT31(extraout_var,bVar1) != 0;
    }
    uVar3 = FUN_004183f7(param_1,0x35);
    if ((uVar3 & 0xffff) == 0x8000) {
      bVar2 = 5;
    }
    else {
      for (local_10 = 0; local_10 < (int)(uVar3 & 0xffff); local_10 = local_10 + 1) {
        uVar4 = FUN_004183f7(param_1,1);
        if ((uVar4 & 0xffff) == 0x8000) {
          return 5;
        }
        bVar1 = FUN_004184b2(param_1,uVar4 & 0xffff);
        bVar2 = bVar2 & CONCAT31(extraout_var_00,bVar1) == 0;
      }
    }
  }
  return bVar2;
}

