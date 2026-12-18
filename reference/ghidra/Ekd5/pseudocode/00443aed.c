/* Ghidra pseudocode, not original source. Address: 00443aed */

void __thiscall FUN_00443aed(void *this,int param_1,int param_2)

{
  byte *pbVar1;
  byte *local_20;
  HGLOBAL local_1c;
  byte *local_18;
  
  FUN_0047d1f1(4,0x12,0);
  if (param_2 != 0) {
    pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x24000,0,4);
    FUN_0047e09b(*(byte **)((int)this + 0x78),(HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x270,
                 0x80,pbVar1);
  }
  if ((param_1 != 0) && (*(char *)(param_1 + 0xc) != -1)) {
    if (*(int *)(param_1 + 0x24) == 0x60) {
      local_18 = *(byte **)(param_1 + 0x20);
    }
    else {
      local_18 = (byte *)(*(int *)(param_1 + 0x20) + -0x10);
    }
    if (*(int *)(param_1 + 0x24) == 0x60) {
      local_1c = *(HGLOBAL *)((int)this + 0x80);
    }
    else {
      local_1c = (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10);
    }
    if (*(char *)(param_1 + 0xc) == '\x01') {
      local_20 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x1c000,0,4);
    }
    else {
      local_20 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20000,0,4);
    }
    FUN_0047e09b(local_18,local_1c,*(uint *)(param_1 + 0x24),*(int *)(param_1 + 0x24),local_20);
  }
  return;
}

