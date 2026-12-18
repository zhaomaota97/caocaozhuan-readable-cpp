/* Ghidra pseudocode, not original source. Address: 0040c674 */

byte __thiscall FUN_0040c674(void *this,uint param_1)

{
  byte bVar1;
  bool bVar2;
  undefined3 extraout_var;
  uint uVar3;
  undefined4 local_c;
  undefined1 local_8;
  
  local_8 = FUN_0041dd70((int)this);
  bVar1 = FUN_0041ddf0((int)this);
  bVar2 = FUN_0040c74c((uint)this);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    for (local_c = 0; local_c < (int)((param_1 & 0xff) - 1); local_c = local_c + 1) {
      uVar3 = FUN_0047fab5(local_8,bVar1,0xff);
      local_8 = (byte)uVar3;
    }
  }
  return local_8;
}

