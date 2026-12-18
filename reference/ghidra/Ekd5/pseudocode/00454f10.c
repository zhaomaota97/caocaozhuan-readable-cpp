/* Ghidra pseudocode, not original source. Address: 00454f10 */

void __thiscall FUN_00454f10(void *this,uint param_1,int param_2)

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;
  byte local_18;
  byte bStack_17;
  uint local_14;
  uint local_10;
  
  puVar1 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  uVar2 = *(int *)((int)this + 4) / 0x30;
  local_10 = uVar2 & 0xff;
  uVar3 = *(int *)((int)this + 8) / 0x30;
  local_14 = uVar3 & 0xff;
  while( true ) {
    local_18 = (byte)*puVar1;
    if (-1 < (int)(char)local_18 - (int)(char)local_10) break;
    local_10 = (uint)(byte)((char)local_10 - 1);
  }
  while (*(int *)((int)this + 0x14) / 0x30 <= (int)(char)local_18 - (int)(char)local_10) {
    local_10 = (uint)(byte)((char)local_10 + 1);
  }
  while( true ) {
    bStack_17 = (byte)((ushort)*puVar1 >> 8);
    if (-1 < (int)(char)bStack_17 - (int)(char)local_14) break;
    local_14 = (uint)(byte)((char)local_14 - 1);
  }
  while (*(int *)((int)this + 0x18) / 0x30 <= (int)(char)bStack_17 - (int)(char)local_14) {
    local_14 = (uint)(byte)((char)local_14 + 1);
  }
  if (((uVar2 & 0xff) == local_10) && ((uVar3 & 0xff) == local_14)) {
    return;
  }
  if (param_2 == 0) {
    FUN_00454cef(this,local_10,local_14);
  }
  else {
    FUN_0045503f(this,local_18,bStack_17);
  }
  return;
}

