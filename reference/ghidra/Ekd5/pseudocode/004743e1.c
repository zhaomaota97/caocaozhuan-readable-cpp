/* Ghidra pseudocode, not original source. Address: 004743e1 */

undefined4 __fastcall FUN_004743e1(undefined4 *param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  
  iVar2 = CDAudioInitialize();
  if (iVar2 != 0) {
    uVar3 = CDAudioGetNumDrives();
    *param_1 = uVar3;
    do {
      uVar3 = CDAudioOpen(s_SOUSOU_0048b3f4);
      param_1[1] = uVar3;
      if (param_1[1] != -1) {
        return 1;
      }
      bVar1 = FUN_00474c11(&DAT_0048e7d4);
    } while (CONCAT31(extraout_var,bVar1) == 1);
  }
  return 0;
}

