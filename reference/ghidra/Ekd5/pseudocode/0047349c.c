/* Ghidra pseudocode, not original source. Address: 0047349c */

void __thiscall FUN_0047349c(void *this,uint param_1,uint param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  uint local_c;
  uint local_8;
  
  iVar1 = FUN_0047fa9e(param_1,1);
  iVar2 = FUN_0047fa9e(param_2,1);
  uVar5 = param_3 + 4;
  iVar3 = param_4 + 4;
  *(int *)((int)this + (uint)*(byte *)((int)this + 0x78) * 4) = iVar1;
  *(int *)((int)this + (uint)*(byte *)((int)this + 0x78) * 4 + 0x18) = iVar2;
  *(uint *)((int)this + (uint)*(byte *)((int)this + 0x78) * 4 + 0x30) = uVar5;
  *(int *)((int)this + (uint)*(byte *)((int)this + 0x78) * 4 + 0x48) = iVar3;
  *(uint *)((int)this + (uint)*(byte *)((int)this + 0x78) * 4 + 0x60) = uVar5 * iVar3;
  local_8 = 0;
  for (local_c = 0; local_c < *(byte *)((int)this + 0x78); local_c = local_c + 1) {
    local_8 = local_8 + *(int *)((int)this + local_c * 4 + 0x60);
  }
  if (*(byte *)((int)this + 0x78) < 6) {
    *(char *)((int)this + 0x78) = *(char *)((int)this + 0x78) + '\x01';
  }
  pcVar4 = (char *)FUN_0047fa40(&DAT_004aab68,local_8,0,4);
  FUN_0041e61f(iVar1,iVar2,uVar5,iVar3,pcVar4);
  return;
}

