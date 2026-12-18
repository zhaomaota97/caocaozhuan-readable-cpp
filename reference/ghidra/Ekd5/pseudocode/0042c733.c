/* Ghidra pseudocode, not original source. Address: 0042c733 */

void FUN_0042c733(void)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  tagRECT local_20;
  int local_10;
  int local_c;
  uint local_8;
  
  local_8 = CONCAT31(local_8._1_3_,10);
  SendMessageA(DAT_004b6a68,0x202,0,0);
  FUN_0042b81b(local_8 & 0xff);
  FUN_0042c600();
  FUN_0042c4cb(3);
  while (iVar2 = FUN_0042c56b(), iVar2 == 0) {
    FUN_0047eac4();
    local_c = FUN_00425c26(0x497fb0);
    local_10 = FUN_00425c37(0x497fb0);
    GetClientRect(DAT_004b6a68,&local_20);
    if ((((local_20.left < local_c) && (local_c < local_20.right)) && (local_20.top < local_10)) &&
       (local_10 < local_20.bottom)) {
      bVar1 = FUN_0040b922();
      if (((int)((-(uint)(CONCAT31(extraout_var,bVar1) != 0) & 0x10) + 0x28) < local_10) ||
         (local_20.right <= local_c)) {
        bVar1 = FUN_0042f7f0((uint *)&DAT_004b1b18);
        if (CONCAT31(extraout_var_00,bVar1) != 0) {
          local_8 = local_8 ^ 1;
          FUN_0042b81b(local_8 & 0xff);
          FUN_0042c4cb(3);
        }
      }
      else {
        FUN_004262a2(&DAT_00497fb0,DAT_004b6a68,0xc);
        FUN_004262e3((int *)&DAT_00497fb0);
      }
    }
  }
  FUN_0042c600();
  FUN_0042b81b(0);
  return;
}

