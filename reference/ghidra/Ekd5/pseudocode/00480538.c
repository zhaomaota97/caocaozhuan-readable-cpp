/* Ghidra pseudocode, not original source. Address: 00480538 */

void FUN_00480538(UINT param_1,int param_2)

{
  FUN_0047f96b();
  FUN_00480ff0(DAT_004bcbc8);
  if ((DAT_004bcbf8._1_1_ & 4) != 0) {
    FUN_0048061d();
  }
  if ((DAT_004bcbf8._1_1_ & 8) != 0) {
    FUN_0047d340();
    if (param_2 != 0) {
      FUN_0047d107();
    }
  }
  FUN_0047f304(param_1);
  return;
}

