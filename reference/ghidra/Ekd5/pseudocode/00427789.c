/* Ghidra pseudocode, not original source. Address: 00427789 */

void __cdecl FUN_00427789(uint param_1,uint param_2,ushort param_3,ushort param_4,ushort param_5)

{
  ushort uVar1;
  ushort uVar2;
  ushort *local_c;
  
  for (uVar1 = 0; uVar1 < param_4; uVar1 = uVar1 + 1) {
    local_c = &DAT_0049f1c0 + ((param_2 & 0xffff) + (uint)uVar1) * 0x50 + (param_1 & 0xffff);
    for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1) {
      *local_c = *local_c | param_5;
      local_c = local_c + 1;
    }
  }
  return;
}

