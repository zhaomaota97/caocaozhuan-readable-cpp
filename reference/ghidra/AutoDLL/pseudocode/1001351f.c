/* Ghidra pseudocode, not original source. Address: 1001351f */


uint __thiscall FUN_1001351f(void *this,int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint extraout_EAX;
  undefined1 in_ZF;
  ushort in_FPUControlWord;
  unkbyte10 extraout_ST0;
  undefined4 unaff_retaddr;
  
  uVar1 = __fload_withFB(this,(int)&param_1);
  if ((bool)in_ZF) {
    if (((uVar1 & 0xfffff) != 0) || (param_1 != 0)) {
      uVar1 = FUN_100142ec();
      goto LAB_100135c1;
    }
    uVar2 = 0;
    if ((uVar1 & 0x80000000) == 0) goto LAB_10013555;
  }
  else {
    if ((((param_2 & 0x7ff00000) == 0) && ((param_2 & 0xfffff) == 0)) && (param_1 == 0)) {
      uVar1 = 2;
      goto LAB_100135c1;
    }
    if ((param_2 & 0x80000000) == 0) {
      log2(extraout_ST0);
      uVar2 = param_2;
LAB_10013555:
      if (DAT_1001f888 != 0) {
        return uVar2;
      }
      uVar1 = __math_exit("log10",0x1b,unaff_retaddr,param_1,param_2);
      return uVar1;
    }
  }
  uVar1 = 1;
LAB_100135c1:
  if (DAT_1001f888 != 0) {
    return uVar1;
  }
  __startOneArgErrorHandling("log10",0x1b,in_FPUControlWord,unaff_retaddr,param_1,param_2);
  return extraout_EAX;
}

