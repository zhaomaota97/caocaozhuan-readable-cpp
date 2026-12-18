/* Ghidra pseudocode, not original source. Address: 0044f5be */

void __thiscall FUN_0044f5be(void *this,void *param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  char *pcVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  uint local_10;
  undefined4 *local_8;
  
  FUN_0042b81b(0xe);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004af490,0,0,4);
  *puVar2 = 5;
  uVar1 = FUN_004065d0(0x4a1b68);
  puVar2[1] = uVar1;
  puVar2[2] = *(char *)((int)this + 2) + '\x01';
  pcVar3 = (char *)FUN_0041c370(0x492f90);
  FUN_0047fc7d(puVar2 + 5,pcVar3);
  local_8 = (undefined4 *)FUN_0044f153(this,puVar2 + 0x23);
  for (local_10 = 0; local_10 < 0x73; local_10 = local_10 + 1) {
    local_8 = (undefined4 *)FUN_00442bf6(&DAT_004b2c50 + local_10 * 0x24,(undefined1 *)local_8);
  }
  uVar6 = 0x640;
  puVar5 = local_8;
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0xc80,0,4);
  FUN_0047fcfd(puVar4,puVar5,uVar6);
  FUN_0041929a(param_1,0,puVar2,(int)local_8 + (0x640 - (int)puVar2));
  FUN_0042b81b(0);
  return;
}

