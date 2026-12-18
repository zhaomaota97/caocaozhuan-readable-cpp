/* Ghidra pseudocode, not original source. Address: 0042a2c4 */

void __thiscall FUN_0042a2c4(void *this,ushort param_1,short param_2)

{
  ushort uVar1;
  byte *pbVar2;
  undefined4 local_8;
  
  uVar1 = param_2 - 0x40;
  FUN_0042b040((int)this);
  FUN_0042ae60(this,param_1,uVar1);
  local_8 = (byte *)(uint)param_1;
  if ((param_1 & 0x8000) != 0) {
    local_8 = (byte *)(param_1 - 0xffff);
  }
  pbVar2 = (byte *)FUN_0042b010((int)this);
  FUN_0047e09b(local_8,(HGLOBAL)(uint)uVar1,0x30,0x40,pbVar2);
  FUN_0042789d(param_1,uVar1,0x30,0x40);
  return;
}

