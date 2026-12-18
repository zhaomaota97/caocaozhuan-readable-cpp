/* Ghidra pseudocode, not original source. Address: 0042666a */

undefined1 __fastcall FUN_0042666a(void *param_1)

{
  undefined1 uVar1;
  int *piVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  
  piVar2 = (int *)FUN_004261dd(param_1,DAT_004b6a68);
  uVar5 = (uint)(*piVar2 - *(int *)((int)param_1 + 0x38)) >> 3;
  iVar3 = FUN_004261dd(param_1,DAT_004b6a68);
  uVar6 = (uint)(*(int *)(iVar3 + 4) - *(int *)((int)param_1 + 0x3c)) >> 4;
  if (((uVar6 < 2) || (0x4f < uVar5)) || (0x1b < uVar6)) {
    uVar1 = 0xff;
  }
  else {
    puVar4 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,uVar6 * 0x50 + 200000 + uVar5,0,4);
    uVar1 = *puVar4;
  }
  return uVar1;
}

