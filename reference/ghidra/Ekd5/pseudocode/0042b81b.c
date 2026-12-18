/* Ghidra pseudocode, not original source. Address: 0042b81b */

void __cdecl FUN_0042b81b(int param_1)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  tagRECT local_20;
  int local_10;
  int local_c;
  HWND local_8;
  
  FUN_0047eac4();
  local_8 = GetActiveWindow();
  local_c = FUN_00425c26(0x497fb0);
  local_10 = FUN_00425c37(0x497fb0);
  GetClientRect(DAT_004b6a68,&local_20);
  if (local_8 == DAT_004b6a68) {
    iVar2 = FUN_0047c156();
    if (iVar2 == 0) {
      if ((((local_20.left < local_c) && (local_c < local_20.right)) && (local_20.top < local_10))
         && (local_10 < local_20.bottom)) {
        bVar1 = FUN_0040b922();
        if (((local_10 < (int)((-(uint)(CONCAT31(extraout_var,bVar1) != 0) & 0x10) + 0x28)) ||
            (local_20.right <= local_c)) || (local_20.bottom <= local_10)) {
          bVar1 = FUN_0040b922();
          if ((local_10 < (int)((-(uint)(CONCAT31(extraout_var_00,bVar1) != 0) & 0x10) + 0x28)) &&
             (local_c < local_20.right)) {
            FUN_004262a2(&DAT_00497fb0,DAT_004b6a68,0xc);
            FUN_004262e3((int *)&DAT_00497fb0);
          }
        }
        else {
          FUN_004262a2(&DAT_00497fb0,DAT_004b6a68,param_1);
          FUN_004262e3((int *)&DAT_00497fb0);
        }
      }
    }
    else {
      FUN_004262a2(&DAT_00497fb0,DAT_004b6a68,0xc);
      FUN_004262e3((int *)&DAT_00497fb0);
    }
  }
  return;
}

