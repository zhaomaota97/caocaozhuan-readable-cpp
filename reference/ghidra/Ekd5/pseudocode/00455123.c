/* Ghidra pseudocode, not original source. Address: 00455123 */

void __thiscall FUN_00455123(void *this,byte param_1,byte param_2,uint param_3)

{
  undefined2 uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  undefined2 *puVar5;
  byte local_18;
  char local_10;
  char cStack_f;
  
  uVar3 = *(int *)((int)this + 0x14) / 0x30;
  uVar4 = *(int *)((int)this + 0x18) / 0x30;
  puVar5 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (param_3 & 0xff) * 0x24));
  uVar1 = *puVar5;
  bVar2 = FUN_0047fad0(param_1,(byte)((uVar3 & 0xff) / 2));
  local_18 = FUN_0047fad0(param_2,(byte)((uVar4 & 0xff) / 2));
  if ((uint)DAT_004b422c < (uint)bVar2 + (uVar3 & 0xff)) {
    bVar2 = DAT_004b422c - (char)uVar3;
  }
  if ((uint)DAT_004b422d < (uint)local_18 + (uVar4 & 0xff)) {
    local_18 = DAT_004b422d - (char)uVar4;
  }
  for (; local_10 = (char)uVar1, (int)local_10 - (int)(char)bVar2 < 0; bVar2 = bVar2 - 1) {
  }
  for (; (int)(uVar3 & 0xff) <= (int)local_10 - (int)(char)bVar2; bVar2 = bVar2 + 1) {
  }
  for (; cStack_f = (char)((ushort)uVar1 >> 8), (int)cStack_f - (int)(char)local_18 < 0;
      local_18 = local_18 - 1) {
  }
  for (; (int)(uVar4 & 0xff) <= (int)cStack_f - (int)(char)local_18; local_18 = local_18 + 1) {
  }
  FUN_00454cef(this,(uint)bVar2,(int)(char)local_18);
  return;
}

