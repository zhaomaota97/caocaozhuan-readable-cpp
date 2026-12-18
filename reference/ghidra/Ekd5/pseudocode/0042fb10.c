/* Ghidra pseudocode, not original source. Address: 0042fb10 */

undefined1 __cdecl FUN_0042fb10(int param_1,int param_2)

{
  byte bVar1;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_8;
  
  local_24 = 0;
  bVar1 = 0;
  local_20 = 0;
  for (local_28 = 0; local_28 < 3; local_28 = local_28 + 1) {
    if (bVar1 < *(byte *)(param_1 + local_28)) {
      local_20 = local_28;
      bVar1 = *(byte *)(param_1 + local_28);
    }
  }
  local_1c = 0xffff;
  local_14 = 0xffff;
  for (local_28 = 10; local_28 < 0xf6; local_28 = local_28 + 1) {
    local_8 = 0;
    local_18 = 0;
    local_2c = 0;
    bVar1 = 0;
    for (local_30 = 0; local_30 < 3; local_30 = local_30 + 1) {
      if ((int)((uint)*(byte *)(param_1 + local_30) -
               (uint)*(byte *)(param_2 + local_28 * 3 + local_30)) < 0) {
        local_34 = -((uint)*(byte *)(param_1 + local_30) -
                    (uint)*(byte *)(param_2 + local_28 * 3 + local_30));
      }
      else {
        local_34 = (uint)*(byte *)(param_1 + local_30) -
                   (uint)*(byte *)(param_2 + local_28 * 3 + local_30);
      }
      if (local_8 < local_34) {
        local_38 = local_34;
      }
      else {
        local_38 = local_8;
      }
      local_8 = local_38;
      local_18 = local_18 + local_34;
      if (bVar1 < *(byte *)(param_2 + local_28 * 3 + local_30)) {
        local_2c = local_30;
        bVar1 = *(byte *)(param_2 + local_28 * 3 + local_30);
      }
    }
    if (((local_8 <= local_1c) && (local_18 <= local_14)) && (local_20 == local_2c)) {
      local_24 = (undefined1)local_28;
      local_1c = local_8;
      local_14 = local_18;
    }
  }
  return local_24;
}

