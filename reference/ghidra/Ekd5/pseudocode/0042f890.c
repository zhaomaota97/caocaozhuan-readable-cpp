/* Ghidra pseudocode, not original source. Address: 0042f890 */

char * __thiscall FUN_0042f890(void *this,undefined4 param_1,int param_2,uint param_3,uint param_4)

{
  byte bVar1;
  byte local_1c;
  char local_18;
  byte local_14;
  uint local_c;
  uint local_8;
  
  FUN_00481440((int)this + 8,0x18,0xc,FUN_0042fa40);
  *(undefined4 *)((int)this + 4) = param_1;
  local_8 = 0;
  while( true ) {
    local_1c = (byte)param_3;
    if (*(int *)(*(int *)((int)this + 4) + local_8 * 4) == 0) break;
    local_c = 0;
    while (*(char *)(*(int *)(*(int *)((int)this + 4) + local_8 * 4) + local_c) != '\0') {
      local_c = (uint)(byte)((byte)local_c + 1);
    }
    local_14 = (byte)local_c;
    if (local_c < (param_3 & 0xff)) {
      local_14 = local_1c;
    }
    param_3 = (uint)local_14;
    local_8 = (uint)(byte)((char)local_8 + 1);
  }
  local_18 = (char)local_8;
  if ((param_4 & 0xff) <= local_8) {
    local_18 = (char)param_4;
  }
  *(char *)this = local_18;
  if ((param_3 & 0xff) < 9) {
    local_1c = 8;
  }
  *(byte *)((int)this + 1) = local_1c;
  for (bVar1 = 0; bVar1 < 0xc; bVar1 = bVar1 + 1) {
    if (param_2 == 0) {
      *(undefined1 *)((int)this + bVar1 + 0x128) = 0;
    }
    else {
      *(undefined1 *)((int)this + bVar1 + 0x128) = *(undefined1 *)(param_2 + (uint)bVar1);
    }
  }
  return this;
}

