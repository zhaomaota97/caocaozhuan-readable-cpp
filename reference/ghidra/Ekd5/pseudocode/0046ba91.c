/* Ghidra pseudocode, not original source. Address: 0046ba91 */

undefined4 __thiscall FUN_0046ba91(void *this,byte *param_1)

{
  byte bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  undefined3 extraout_var_00;
  undefined3 uVar3;
  
  bVar1 = FUN_00468448(this,param_1);
  uVar3 = extraout_var;
  if (bVar1 < 200) {
    *(byte *)((int)this + (uint)bVar1 * 8 + 0x58) = *param_1;
    *(byte *)((int)this + (uint)bVar1 * 8 + 0x59) = bVar1;
    *(byte *)((int)this + (uint)bVar1 * 8 + 0x5a) = param_1[2];
    *(byte *)((int)this + (uint)bVar1 * 8 + 0x5b) = param_1[3];
    *(undefined4 *)((int)this + (uint)bVar1 * 8 + 0x5c) = 1;
    if (*(int *)((int)this + 0x54) == -1) {
      uVar2 = FUN_0041c3c0((int)this);
      *(undefined4 *)((int)this + 0x54) = uVar2;
    }
    FUN_00463d83(this,CONCAT31((int3)((uint)this >> 8),*(undefined1 *)((int)this + 0x54)),
                 (int)this + (uint)bVar1 * 8 + 0x58);
    *(undefined4 *)((int)this + 0x54) = 0xffffffff;
    uVar3 = extraout_var_00;
  }
  return CONCAT31(uVar3,bVar1);
}

