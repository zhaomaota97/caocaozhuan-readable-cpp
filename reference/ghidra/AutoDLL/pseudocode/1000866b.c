/* Ghidra pseudocode, not original source. Address: 1000866b */


uint __fastcall FUN_1000866b(int *param_1)

{
  undefined4 in_EAX;
  __acrt_ptd *p_Var1;
  uint uVar2;
  
  if (*param_1 == 0) {
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 0x16;
    uVar2 = FUN_1000a7dd();
    return uVar2 & 0xffffff00;
  }
  return CONCAT31((int3)((uint)in_EAX >> 8),1);
}

