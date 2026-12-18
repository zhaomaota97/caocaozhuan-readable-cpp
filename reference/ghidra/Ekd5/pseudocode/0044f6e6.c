/* Ghidra pseudocode, not original source. Address: 0044f6e6 */

void __thiscall FUN_0044f6e6(void *this,void *param_1)

{
  LPVOID pvVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint local_10;
  byte *local_8;
  
  FUN_0042b81b(0xe);
  pvVar1 = (LPVOID)FUN_0047fa40(&DAT_004af490,0,0,4);
  FUN_00419184(param_1,0,pvVar1,0x5000);
  local_8 = FUN_0044f384(this,(undefined1 *)((int)pvVar1 + 0x23));
  for (local_10 = 0; local_10 < 0x73; local_10 = local_10 + 1) {
    local_8 = FUN_00442e26(&DAT_004b2c50 + local_10 * 0x24,local_8);
  }
  uVar3 = 0x640;
  puVar2 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0xc80,0,4);
  FUN_0047fcfd((undefined4 *)local_8,puVar2,uVar3);
  FUN_0042b81b(0);
  return;
}

