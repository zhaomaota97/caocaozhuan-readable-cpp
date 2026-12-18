/* Ghidra pseudocode, not original source. Address: 004620ff */

void __cdecl FUN_004620ff(char *param_1,int param_2,undefined1 param_3)

{
  bool bVar1;
  byte bVar2;
  undefined3 extraout_var;
  undefined4 extraout_ECX;
  
  if (param_2 == 0xff) {
    FUN_0047fc7d(param_1,&DAT_0048e688);
  }
  else {
    bVar1 = FUN_0040c74c((uint)(&DAT_004a1140 + param_2 * 0x19));
    if (CONCAT31(extraout_var,bVar1) == 0) {
      FUN_004621bb(param_2,param_1);
    }
    else {
      bVar2 = FUN_0040c674(&DAT_004a1140 + param_2 * 0x19,
                           CONCAT31((int3)((uint)extraout_ECX >> 8),param_3));
      wsprintfA(param_1,&DAT_0048e68c,(uint)bVar2);
    }
  }
  return;
}

