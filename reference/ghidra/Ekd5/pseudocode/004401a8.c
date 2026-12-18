/* Ghidra pseudocode, not original source. Address: 004401a8 */

undefined4 __thiscall FUN_004401a8(void *this,byte *param_1)

{
  char cVar1;
  undefined1 uVar2;
  byte *pbVar3;
  undefined3 extraout_var;
  uint uVar4;
  
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aeb38,
                                *param_1 + 0xc80 + (uint)param_1[1] * (uint)DAT_004b422c,0,4);
  if ((*pbVar3 == 0xff) ||
     (cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)*pbVar3 * 0x24)), cVar1 == '\x01')) {
    uVar2 = FUN_00435991(param_1);
    uVar4 = FUN_0043f7cf(this,CONCAT31(extraout_var,uVar2));
    if ((uVar4 & 0xff) != 0xff) {
      return 1;
    }
  }
  return 0;
}

