/* Ghidra pseudocode, not original source. Address: 0043f74f */

byte __fastcall FUN_0043f74f(int *param_1)

{
  byte bVar1;
  byte bVar2;
  undefined3 extraout_var;
  uint uVar3;
  
  bVar1 = FUN_0040727b(&DAT_004a1b68 + *param_1 * 0x48);
  bVar2 = FUN_004066e0(param_1,2);
  if (CONCAT31(extraout_var,bVar2) == 0) {
    if (*(byte *)((int)param_1 + 0x1d) < 4) {
      if (*(byte *)((int)param_1 + 0x1d) < 3) {
        bVar1 = FUN_0047fad0(bVar1,1);
      }
    }
    else {
      uVar3 = FUN_0047fab5(bVar1,2,0xff);
      bVar1 = (byte)uVar3;
    }
  }
  else {
    bVar1 = 0;
  }
  return bVar1;
}

