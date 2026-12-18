/* Ghidra pseudocode, not original source. Address: 00453a40 */

void __thiscall FUN_00453a40(void *this,byte param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined1 uVar4;
  uint local_8;
  
  FUN_0045f710(&local_8);
  uVar4 = 0;
  uVar3 = 0x640;
  puVar1 = (undefined4 *)FUN_0040e090(&DAT_004af4a8);
  FUN_0047fd13(puVar1,uVar3,uVar4);
  if (param_1 == 0xff) {
    *(undefined1 *)((int)this + 0x1b85) = 0xff;
  }
  else {
    *(undefined1 *)((int)this + 0x1b85) = 0;
    puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    FUN_004065a0(&local_8,puVar2);
    if (((local_8 & 0xff) < (uint)DAT_004b422c) && ((local_8 >> 8 & 0xff) < (uint)DAT_004b422d)) {
      puVar2 = (undefined1 *)
               FUN_0047fa40(&DAT_004af4a8,
                            (local_8 >> 8 & 0xff) * (uint)DAT_004b422c + (local_8 & 0xff),0,4);
      *puVar2 = 1;
    }
  }
  return;
}

