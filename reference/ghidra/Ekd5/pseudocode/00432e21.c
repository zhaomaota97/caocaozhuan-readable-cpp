/* Ghidra pseudocode, not original source. Address: 00432e21 */

void __thiscall FUN_00432e21(void *this,uint param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c950 + (param_1 & 0xff) * 4),0,4);
  FUN_0047e09b(*(byte **)((int)this + (param_1 & 0xff) * 0xc + 4),
               *(HGLOBAL *)((int)this + (param_1 & 0xff) * 0xc + 8),0x40,0x50,pbVar1);
  return;
}

