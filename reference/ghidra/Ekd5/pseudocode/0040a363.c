/* Ghidra pseudocode, not original source. Address: 0040a363 */

int __fastcall FUN_0040a363(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int local_18;
  int local_14;
  
  if (((*param_1 == 0) || (param_1[1] == 0)) || (iVar1 = FUN_00409c11(param_1), iVar1 == 0)) {
    iVar1 = 0;
  }
  else {
    FUN_0040a4f0((int)param_1);
    uVar2 = FUN_00480ff0(0);
    uVar3 = FUN_00409c47(param_1);
    iVar1 = FUN_00480fe0(uVar3);
    param_1[2] = iVar1;
    FUN_00480ff0(uVar2);
    if (param_1[2] == 0) {
      FUN_00474bd7(&DAT_00486ef0);
    }
    else {
      uVar3 = FUN_00409c47(param_1);
      uVar4 = FUN_00409c11(param_1);
      iVar1 = FUN_00409bf2(param_1);
      iVar1 = iVar1 * (uint)*(ushort *)(*param_1 + 0xe) + 0xf;
      for (local_14 = 0; iVar5 = FUN_00409c11(param_1), local_14 < iVar5; local_14 = local_14 + 1) {
        for (local_18 = 0; local_18 < (int)(uVar3 / uVar4); local_18 = local_18 + 1) {
          iVar5 = param_1[1];
          iVar6 = FUN_00409c11(param_1);
          *(undefined1 *)
           (param_1[2] + local_18 + local_14 * ((int)(iVar1 + (iVar1 >> 0x1f & 0xfU)) >> 4) * 2) =
               *(undefined1 *)(iVar5 + local_18 + ((iVar6 - local_14) + -1) * (uVar3 / uVar4));
        }
      }
    }
    iVar1 = param_1[2];
  }
  return iVar1;
}

