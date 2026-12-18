/* Ghidra pseudocode, not original source. Address: 00405d69 */

int __fastcall FUN_00405d69(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined4 extraout_EDX;
  
  uVar1 = FUN_0043f67f(*(int **)(param_1 + 0xc));
  uVar2 = FUN_0043f67f((int *)(&DAT_004b2c50 + (uint)*(byte *)(param_1 + 1) * 0x24));
  iVar3 = FUN_00407a09(*(void **)(param_1 + 8),extraout_EDX,')');
  if (iVar3 == 0) {
    if (uVar1 < uVar2 * 3) {
      if (uVar1 < uVar2 << 1) {
        if (uVar1 < uVar2) {
          iVar3 = 1;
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
      iVar3 = 100;
    }
  }
  else {
    iVar3 = CONCAT31((int3)((uint)iVar3 >> 8),100);
  }
  return iVar3;
}

