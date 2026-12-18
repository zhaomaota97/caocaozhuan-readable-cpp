/* Ghidra pseudocode, not original source. Address: 00443c1d */

void __thiscall
FUN_00443c1d(void *this,byte *param_1,HGLOBAL param_2,uint param_3,int param_4,byte *param_5,
            int param_6)

{
  undefined4 *local_10;
  
  if (param_1 < *(byte **)((int)this + 0x78)) {
    param_1 = *(byte **)((int)this + 0x78);
  }
  if (*(byte **)((int)this + 0x7c) <= param_1 + param_3) {
    param_1 = (byte *)((*(int *)((int)this + 0x7c) - param_3) + -1);
  }
  *(uint *)(param_6 + 0x24) = param_3;
  if (*(char *)(param_6 + 0xc) == '\x01') {
    local_10 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1c000,0,4);
  }
  else {
    local_10 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x20000,0,4);
  }
  FUN_0047fcfd((undefined4 *)param_5,local_10,0x4000);
  FUN_0047d1f1(4,0x12,0);
  FUN_0047e09b(param_1,param_2,param_3,param_4,param_5);
  return;
}

