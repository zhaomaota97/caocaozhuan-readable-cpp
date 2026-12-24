/* Ghidra pseudocode, not original source. Address: 100135f0 */


float10 __cdecl FUN_100135f0(int param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  float10 fVar3;
  
  uVar1 = FUN_10013b10();
  if ((param_2 & 0x7ff00000) != 0x7ff00000) {
    fVar3 = FUN_100144b0((double)CONCAT44(param_2,param_1));
    if (((double)fVar3 != (double)CONCAT44(param_2,param_1)) && ((uVar1 & 0x20) == 0)) {
      fVar3 = FUN_100144d0(0x10,0xc,CONCAT44(param_2,param_1),(double)fVar3,uVar1);
      return fVar3;
    }
    FUN_10013b10();
    return (float10)(double)fVar3;
  }
  iVar2 = FUN_10014ef0(param_1,param_2);
  if (((iVar2 != 1) && (iVar2 != 2)) && (iVar2 != 3)) {
    fVar3 = FUN_100144d0(8,0xc,CONCAT44(param_2,param_1),
                         (double)CONCAT44(param_2,param_1) + DAT_1001b498,uVar1);
    return fVar3;
  }
  FUN_10013b10();
  return (float10)(double)CONCAT44(param_2,param_1);
}

