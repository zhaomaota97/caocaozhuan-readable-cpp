/* Ghidra pseudocode, not original source. Address: 00481080 */

void __cdecl FUN_00481080(int param_1)

{
  SIZE_T SVar1;
  int *piVar2;
  
  SVar1 = FUN_00482bc0((undefined *)DAT_004bd890);
  if (SVar1 < (uint)((int)DAT_004bd88c + (4 - (int)DAT_004bd890))) {
    SVar1 = FUN_00482bc0((undefined *)DAT_004bd890);
    piVar2 = FUN_00482a20(DAT_004bd890,SVar1 + 0x10);
    if (piVar2 == (int *)0x0) {
      return;
    }
    DAT_004bd88c = piVar2 + ((int)DAT_004bd88c - (int)DAT_004bd890 >> 2);
    DAT_004bd890 = piVar2;
  }
  *DAT_004bd88c = param_1;
  DAT_004bd88c = DAT_004bd88c + 1;
  return;
}

