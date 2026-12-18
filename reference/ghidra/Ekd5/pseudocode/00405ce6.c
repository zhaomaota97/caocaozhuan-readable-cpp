/* Ghidra pseudocode, not original source. Address: 00405ce6 */

int __fastcall FUN_00405ce6(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = FUN_0043f631(*(int **)(param_1 + 0xc));
  uVar2 = FUN_0043f631((int *)(&DAT_004b2c50 + (uint)*(byte *)(param_1 + 1) * 0x24));
  if (uVar1 < uVar2 * 3) {
    if (uVar1 < uVar2 << 1) {
      if (uVar1 < uVar2) {
        iVar3 = CONCAT31((int3)(uVar1 >> 8),1);
      }
      else {
        iVar3 = ((uVar1 - uVar2) * 0x12) / uVar2 + 2;
      }
    }
    else {
      iVar3 = ((uVar1 + uVar2 * -2) * 0x50) / uVar2 + 0x14;
    }
  }
  else {
    iVar3 = CONCAT31((int3)(uVar2 * 3 >> 8),100);
  }
  return iVar3;
}

