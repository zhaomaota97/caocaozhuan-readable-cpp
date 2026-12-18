/* Ghidra pseudocode, not original source. Address: 00432e7d */

void __thiscall FUN_00432e7d(void *this,uint param_1)

{
  char *pcVar1;
  
  pcVar1 = (char *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c950 + (param_1 & 0xff) * 4),0,4);
  FUN_0047e251(*(int *)((int)this + (param_1 & 0xff) * 0xc + 4),
               *(int *)((int)this + (param_1 & 0xff) * 0xc + 8),0x40,0x50,pcVar1);
  return;
}

