/* Ghidra pseudocode, not original source. Address: 0045503f */

void __thiscall FUN_0045503f(void *this,byte param_1,byte param_2)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = *(int *)((int)this + 0x14) / 0x30;
  uVar4 = *(int *)((int)this + 0x18) / 0x30;
  bVar1 = FUN_0047fad0(param_1,(byte)((uVar3 & 0xff) / 2));
  bVar2 = FUN_0047fad0(param_2,(byte)((uVar4 & 0xff) / 2));
  if ((uint)DAT_004b422c < (uint)bVar1 + (uVar3 & 0xff)) {
    bVar1 = DAT_004b422c - (char)uVar3;
  }
  uVar3 = (uint)bVar2 + (uVar4 & 0xff);
  if (DAT_004b422d < uVar3) {
    uVar3 = (uint)DAT_004b422d - (uVar4 & 0xff);
    bVar2 = (byte)uVar3;
  }
  FUN_00454cef(this,CONCAT31((int3)(uVar3 >> 8),bVar1),(uint)bVar2);
  return;
}

