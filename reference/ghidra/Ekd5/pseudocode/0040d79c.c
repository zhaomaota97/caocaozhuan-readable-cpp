/* Ghidra pseudocode, not original source. Address: 0040d79c */

byte __thiscall FUN_0040d79c(void *this,byte param_1,undefined1 param_2,undefined1 param_3)

{
  byte bVar1;
  undefined4 local_6c4 [429];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048502f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e0b0(local_6c4);
  local_8 = 0;
  bVar1 = 0;
  do {
    if (199 < bVar1) {
LAB_0040d88d:
      if ((199 < bVar1) && (param_1 != 0xff)) {
        FUN_0042f699(0);
        FUN_0046f034(local_6c4,(uint)param_1,param_2,param_3);
      }
      local_8 = 0xffffffff;
      FUN_0040e120((int)local_6c4);
      ExceptionList = local_10;
      return bVar1;
    }
    if (*(char *)((int)this + (uint)bVar1 * 3 + 0x13) == -1) {
      if (param_1 != 0xff) {
        *(byte *)((int)this + (uint)bVar1 * 3 + 0x13) = param_1;
        *(undefined1 *)((int)this + (uint)bVar1 * 3 + 0x14) = param_2;
        *(undefined1 *)((int)this + (uint)bVar1 * 3 + 0x15) = param_3;
      }
      goto LAB_0040d88d;
    }
    bVar1 = bVar1 + 1;
  } while( true );
}

