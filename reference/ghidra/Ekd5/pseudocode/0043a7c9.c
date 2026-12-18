/* Ghidra pseudocode, not original source. Address: 0043a7c9 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0043a7c9(void *this,undefined1 param_1)

{
  byte bVar1;
  undefined4 in_EAX;
  undefined3 extraout_var;
  undefined2 *puVar2;
  undefined4 extraout_ECX;
  undefined2 local_10 [2];
  uint local_c;
  byte local_8;
  undefined3 uStack_7;
  
  bVar1 = FUN_00438308(this,(byte *)((int)this + 6),CONCAT31((int3)((uint)in_EAX >> 8),param_1),8,
                       0xff,0xff,1);
  local_8 = bVar1;
  if (bVar1 == 0xff) {
    bVar1 = FUN_00438308(this,(byte *)((int)this + 6),0xff,8,0xff,0xff,1);
    _local_8 = CONCAT31(uStack_7,bVar1);
    if (bVar1 == 0xff) {
      FUN_004065a0(&DAT_004b2c20,(undefined1 *)((int)this + 6));
    }
    else {
      puVar2 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_10[0] = *puVar2;
      local_c = local_c & 0xffffff00;
      bVar1 = FUN_00438308(this,(byte *)local_10,0xff,2,*(undefined1 *)((int)this + 6),
                           *(undefined1 *)((int)this + 7),1);
      if (bVar1 == 1) {
        local_c = CONCAT31(local_c._1_3_,1);
      }
      else {
        bVar1 = FUN_00438308(this,(byte *)local_10,0xff,2,*(undefined1 *)((int)this + 6),
                             *(undefined1 *)((int)this + 7),0);
        if (bVar1 != 0xff) {
          local_c = CONCAT31(local_c._1_3_,1);
        }
      }
      if ((local_c & 0xff) != 0) {
        FUN_00437e2e(this,(byte *)local_10,(undefined1 *)((int)this + 6),param_1,'\x01');
        FUN_00438308(this,(byte *)((int)this + 6),CONCAT31((int3)((uint)extraout_ECX >> 8),param_1),
                     4,0xff,0xff,1);
      }
    }
  }
  else {
    _DAT_004b2c1c = 1;
    FUN_00438308(this,(byte *)((int)this + 6),CONCAT31(extraout_var,param_1),4,0xff,0xff,1);
  }
  return;
}

