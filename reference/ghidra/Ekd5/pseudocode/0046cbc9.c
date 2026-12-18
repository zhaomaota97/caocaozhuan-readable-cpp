/* Ghidra pseudocode, not original source. Address: 0046cbc9 */

void __fastcall FUN_0046cbc9(int param_1)

{
  if ((0 < DAT_004b68d4) && (DAT_004b68d4 = DAT_004b68d4 + -1, DAT_004b68d4 == 0)) {
    ImageList_Destroy(DAT_004b68d0);
    DAT_004b68d0 = (HIMAGELIST)0x0;
  }
  FUN_00464fef(param_1);
  return;
}

