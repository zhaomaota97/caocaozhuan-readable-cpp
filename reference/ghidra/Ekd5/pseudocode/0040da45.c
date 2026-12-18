/* Ghidra pseudocode, not original source. Address: 0040da45 */

undefined1 __thiscall FUN_0040da45(void *this,byte param_1)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined3 extraout_var;
  uint uVar4;
  
  bVar1 = FUN_0040dad3(this,param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar4 = FUN_0040c7a9(&DAT_004a1140 + (uint)param_1 * 0x19,0);
    FUN_0040dbed(this,uVar4);
    uVar3 = 0;
  }
  else {
    bVar2 = FUN_0040d9c4(param_1);
    _param_1 = (uint)bVar2;
    *(char *)((int)this + _param_1 + 0x26b) = *(char *)((int)this + _param_1 + 0x26b) + '\x01';
    uVar3 = *(undefined1 *)((int)this + _param_1 + 0x26b);
  }
  return uVar3;
}

