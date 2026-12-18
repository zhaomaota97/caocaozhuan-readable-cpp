/* Ghidra pseudocode, not original source. Address: 00409caa */

void __fastcall FUN_00409caa(undefined4 *param_1)

{
  if (param_1[6] != 0) {
    FUN_00481020((undefined *)param_1[1]);
    FUN_00481020((undefined *)*param_1);
  }
  param_1[6] = 0;
  param_1[1] = 0;
  FUN_0040a4f0((int)param_1);
  *param_1 = 0;
  if (param_1[3] != 0) {
    DeleteObject((HGDIOBJ)param_1[3]);
    param_1[3] = 0;
  }
  if (param_1[4] != 0) {
    DeleteObject((HGDIOBJ)param_1[4]);
    param_1[4] = 0;
  }
  if (param_1[5] != 0) {
    DeleteObject((HGDIOBJ)param_1[5]);
    param_1[5] = 0;
  }
  return;
}

