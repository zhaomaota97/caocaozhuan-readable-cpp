/* Ghidra pseudocode, not original source. Address: 00406181 */

undefined4 __fastcall FUN_00406181(int param_1)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  undefined4 local_8;
  
  local_8 = 1;
  *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_1 + 0x10);
  if (DAT_00492e04 == 0) {
    if (*(char *)(param_1 + 0x608) == '\0') {
      uVar2 = FUN_00405ce6(param_1);
      bVar1 = FUN_0047fb32(uVar2 & 0xff);
      if (CONCAT31(extraout_var,bVar1) == 0) {
        local_8 = 0;
      }
    }
    else {
      local_8 = 0;
    }
  }
  else {
    local_8 = 0;
  }
  *(undefined4 *)(param_1 + 0x604) = 0;
  return local_8;
}

