/* Ghidra pseudocode, not original source. Address: 004683ef */

void __thiscall FUN_004683ef(void *this,int param_1)

{
  byte local_10 [8];
  byte *local_8;
  
  if (param_1 < 0) {
    local_10[0] = 0xff;
    local_10[1] = 0;
    local_10[2] = 0;
    local_10[3] = 1;
    local_10[4] = 0;
    local_10[5] = 0;
    local_10[6] = 0;
    local_10[7] = 0;
    FUN_00468ebe(*(void **)((int)this + 0x50),local_10);
  }
  else {
    local_8 = (byte *)FUN_00463f9c(this,param_1);
    FUN_00468ebe(*(void **)((int)this + 0x50),local_8);
  }
  return;
}

