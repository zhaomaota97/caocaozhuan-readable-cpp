/* Ghidra pseudocode, not original source. Address: 10011e00 */


undefined4 __cdecl FUN_10011e00(uint *param_1,uint param_2,uint param_3)

{
  __acrt_ptd *p_Var1;
  uint uVar2;
  
  uVar2 = param_3 & 0xfff7ffff;
  if ((param_2 & uVar2 & 0xfcf0fce0) != 0) {
    if (param_1 != (uint *)0x0) {
      uVar2 = FUN_10012da0(0,0);
      *param_1 = uVar2;
    }
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 0x16;
    FUN_1000a7dd();
    return 0x16;
  }
  if (param_1 != (uint *)0x0) {
    uVar2 = FUN_10012da0(param_2,uVar2);
    *param_1 = uVar2;
    return 0;
  }
  FUN_10012da0(param_2,uVar2);
  return 0;
}

