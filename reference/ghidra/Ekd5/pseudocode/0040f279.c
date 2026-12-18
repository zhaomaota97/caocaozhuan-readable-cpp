/* Ghidra pseudocode, not original source. Address: 0040f279 */

void __cdecl FUN_0040f279(undefined4 *param_1,ushort *param_2,int param_3)

{
  int local_1c;
  ushort *local_18;
  uint local_14;
  int local_c;
  ushort *local_8;
  
  FUN_0047fcfd(param_1,(undefined4 *)param_2,param_3 << 4);
  if (param_3 == 1) {
    local_18 = param_2;
    for (local_1c = 0; local_1c < 0x10; local_1c = local_1c + 1) {
      *(byte *)local_18 = (byte)*local_18 | (byte)*local_18 << 1;
      local_18 = (ushort *)((int)local_18 + 1);
    }
    local_18 = param_2;
    for (local_1c = 0; local_1c < 0x10; local_1c = local_1c + 1) {
      *(byte *)local_18 = (byte)*local_18 | (byte)((int)(uint)(byte)*local_18 >> 1);
      local_18 = (ushort *)((int)local_18 + 1);
    }
    local_18 = param_2;
    for (local_1c = 0; local_1c < 0xf; local_1c = local_1c + 1) {
      *(byte *)local_18 = (byte)*local_18 | *(byte *)((int)local_18 + 1);
      local_18 = (ushort *)((int)local_18 + 1);
    }
    local_18 = (ushort *)((int)param_2 + 0xf);
    for (local_1c = 0; local_1c < 0xf; local_1c = local_1c + 1) {
      *(byte *)local_18 = (byte)*local_18 | *(byte *)((int)local_18 + -1);
      local_18 = (ushort *)((int)local_18 + -1);
    }
  }
  else {
    local_8 = param_2;
    for (local_c = 0; local_c < 0x10; local_c = local_c + 1) {
      *local_8 = *local_8 | *local_8 << 1;
      local_8 = local_8 + 1;
    }
    local_8 = param_2;
    for (local_c = 0; local_c < 0x10; local_c = local_c + 1) {
      local_14 = (uint)*local_8;
      *local_8 = *local_8 | (ushort)((int)local_14 >> 1) & 0xfffe | *local_8 << 0xf;
      local_8 = local_8 + 1;
    }
    local_8 = param_2;
    for (local_c = 0; local_c < 0xf; local_c = local_c + 1) {
      *local_8 = *local_8 | local_8[1];
      local_8 = local_8 + 1;
    }
    local_8 = param_2 + 0xf;
    for (local_c = 0; local_c < 0xf; local_c = local_c + 1) {
      *local_8 = *local_8 | local_8[-1];
      local_8 = local_8 + -1;
    }
  }
  return;
}

