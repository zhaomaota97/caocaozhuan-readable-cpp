/* Ghidra pseudocode, not original source. Address: 004265e0 */

void FUN_004265e0(int param_1,int param_2,uint param_3,uint param_4,undefined1 param_5)

{
  uint local_10;
  uint local_c;
  undefined1 *local_8;
  
  local_8 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,param_2 * 0x50 + 200000 + param_1,0,4);
  for (local_10 = 0; local_10 < param_4; local_10 = local_10 + 1) {
    for (local_c = 0; local_c < param_3; local_c = local_c + 1) {
      *local_8 = param_5;
      local_8 = local_8 + 1;
    }
    local_8 = local_8 + (0x50 - param_3);
  }
  return;
}

