/* Ghidra pseudocode, not original source. Address: 00425fe0 */

void __fastcall FUN_00425fe0(undefined4 *param_1)

{
  *param_1 = DAT_004b6a68;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[6] = 0x140;
  param_1[7] = 0xf0;
  param_1[4] = 0x140;
  param_1[5] = 0xf0;
  ClientToScreen(DAT_004b6a68,(LPPOINT)(param_1 + 4));
  SetCursorPos(param_1[4],param_1[5]);
  SetCursor(DAT_00497ff0);
  return;
}

