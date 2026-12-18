/* Ghidra pseudocode, not original source. Address: 0045111c */

uint __fastcall
FUN_0045111c(undefined4 param_1,undefined4 param_2,void *param_3,int param_4,uint param_5)

{
  undefined4 local_c;
  
  if (param_4 == 0) {
    local_c = FUN_0040721b(param_3,param_2);
  }
  else if (param_4 == 1) {
    local_c = FUN_0040724a(param_3,param_2);
  }
  else if (param_4 == 2) {
    local_c = 100;
    if ((param_5 & 0xff) == 0xff) {
      param_5 = 100;
    }
  }
  else {
    local_c = 100;
  }
  return ((param_5 * 100) / local_c << 7) / 100;
}

