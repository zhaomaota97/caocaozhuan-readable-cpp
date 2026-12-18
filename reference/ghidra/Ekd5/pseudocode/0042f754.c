/* Ghidra pseudocode, not original source. Address: 0042f754 */

void __cdecl FUN_0042f754(uint param_1)

{
  if (DAT_0048e7d0 != 0) {
    FUN_0042c600();
    FUN_004759bc(0);
    FUN_00474619(0x4b69b8);
    FUN_00474652((undefined4 *)&DAT_004b69b0);
    FUN_0042c557();
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0041e68f();
    if (param_1 == 1) {
      FUN_0041f862(1,0,0,0,0);
    }
    else if (param_1 < 4) {
      FUN_0041f862((ushort)param_1,0,1,0,0);
    }
    FUN_0041e222();
  }
  return;
}

