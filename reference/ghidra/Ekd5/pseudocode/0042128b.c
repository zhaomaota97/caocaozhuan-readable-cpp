/* Ghidra pseudocode, not original source. Address: 0042128b */

uint __fastcall FUN_0042128b(byte *param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  int local_10;
  
  local_10 = 0;
  bVar1 = FUN_00425ab0((int)(&DAT_004af4c0 + (uint)*param_1 * 0x46));
  if (*(int *)(param_1 + 0x4a8) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = FUN_004065f0(*(void **)(param_1 + 4),0);
    uVar3 = FUN_0040681a(uVar3 & 0xff);
    if ((uVar3 & 0xff) == 2) {
      if (bVar1 < 2) {
        bVar1 = FUN_004065d0(*(int *)(param_1 + 4));
        iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
        bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + iVar4 * 0x48));
        local_10 = 3;
        if ((bVar2 <= bVar1) && (bVar2 < bVar1)) {
          local_10 = 2;
        }
      }
      else if (bVar1 == 2) {
        local_10 = 3;
      }
      uVar3 = FUN_004072bd(*(void **)(param_1 + 4),param_1);
      uVar3 = ((uVar3 & 0xff) * local_10) / 10;
    }
    else {
      uVar3 = 0;
    }
  }
  return uVar3;
}

