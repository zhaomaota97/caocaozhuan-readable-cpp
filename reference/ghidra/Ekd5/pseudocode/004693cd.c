/* Ghidra pseudocode, not original source. Address: 004693cd */

char * __thiscall FUN_004693cd(void *this,char *param_1,int param_2)

{
  if (param_2 == 0) {
    FUN_0047fc7d(param_1,&DAT_004b6910);
  }
  else if (param_2 < 1) {
    wsprintfA(param_1,&DAT_0048e73c,param_2,this);
  }
  else {
    wsprintfA(param_1,&DAT_0048e738,param_2,this);
  }
  return param_1;
}

