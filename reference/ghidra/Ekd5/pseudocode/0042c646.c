/* Ghidra pseudocode, not original source. Address: 0042c646 */

void __cdecl FUN_0042c646(int param_1)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  tagRECT local_20;
  int local_10;
  int local_c;
  int local_8;
  
  FUN_0042c557();
  FUN_0042c89c();
  local_10 = param_1;
  while( true ) {
    if (local_10 == 0) {
      return;
    }
    FUN_0042c4cb(1);
    iVar2 = FUN_0042c56b();
    if (iVar2 != 0) break;
    FUN_0047eac4();
    local_8 = FUN_00425c26(0x497fb0);
    local_c = FUN_00425c37(0x497fb0);
    GetClientRect(DAT_004b6a68,&local_20);
    if ((((local_20.left < local_8) && (local_8 < local_20.right)) && (local_20.top < local_c)) &&
       (local_c < local_20.bottom)) {
      bVar1 = FUN_0040b922();
      if (((int)((-(uint)(CONCAT31(extraout_var,bVar1) != 0) & 0x10) + 0x28) < local_c) ||
         (local_20.right <= local_8)) {
        FUN_004262a2(&DAT_00497fb0,DAT_004b6a68,0);
      }
      else {
        FUN_004262a2(&DAT_00497fb0,DAT_004b6a68,0xc);
      }
      FUN_004262e3((int *)&DAT_00497fb0);
    }
    FUN_0042c4e0();
    local_10 = local_10 + -1;
  }
  return;
}

