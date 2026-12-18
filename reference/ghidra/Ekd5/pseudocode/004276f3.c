/* Ghidra pseudocode, not original source. Address: 004276f3 */

void FUN_004276f3(void)

{
  short *psVar1;
  ushort uVar2;
  ushort uVar3;
  short *local_c;
  short local_8;
  
  local_c = DAT_0049cea4;
  local_8 = 0;
  for (uVar2 = 0; psVar1 = local_c, uVar2 < 0x32; uVar2 = uVar2 + 1) {
    for (uVar3 = 0; uVar3 < 0x50; uVar3 = uVar3 + 1) {
      *local_c = local_8;
      local_c = local_c + 1;
      local_8 = local_8 + 1;
    }
    local_c = psVar1 + 200;
  }
  return;
}

