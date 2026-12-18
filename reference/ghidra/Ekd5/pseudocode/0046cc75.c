/* Ghidra pseudocode, not original source. Address: 0046cc75 */

undefined4 __thiscall FUN_0046cc75(void *this,LPSTR param_1,undefined1 param_2,undefined1 param_3)

{
  int iVar1;
  undefined4 local_c;
  
  iVar1 = (**(code **)(*(int *)this + 0x54))(param_2,param_3);
  if (iVar1 < 1) {
    wsprintfA(param_1,&DAT_0048e760);
    local_c = 0x100001e;
  }
  else if (iVar1 < 0xc) {
    if (iVar1 < 0xb) {
      if (iVar1 < 10) {
        if (iVar1 < 9) {
          wsprintfA(param_1,&DAT_0048e774);
          local_c = 0x1000075;
        }
        else {
          wsprintfA(param_1,&DAT_0048e770);
          local_c = 0x100003d;
        }
      }
      else {
        wsprintfA(param_1,&DAT_0048e76c);
        local_c = 0x100005b;
      }
    }
    else {
      wsprintfA(param_1,&DAT_0048e768);
      local_c = 0x1000026;
    }
  }
  else {
    wsprintfA(param_1,&DAT_0048e764);
    local_c = 0x1000024;
  }
  return local_c;
}

