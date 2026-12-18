/* Ghidra pseudocode, not original source. Address: 004148fe */

undefined4 __cdecl FUN_004148fe(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  undefined3 extraout_var;
  undefined4 local_10;
  undefined4 local_c;
  
  uVar2 = FUN_004183f7(param_1,2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,0xe);
    local_10 = uVar4 & 0xffff;
    if ((uVar4 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,0x3e);
      local_c = uVar5 & 0xffff;
      if ((uVar5 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else if ((uVar2 & 0xffff) == 0xffff) {
        uVar3 = 1;
      }
      else {
        if ((uVar4 & 0xffff) == 0xffff) {
          local_10 = 0xff;
        }
        if ((uVar5 & 0xffff) == 0xffff) {
          local_c = 0;
        }
        bVar1 = FUN_0040b922();
        if (CONCAT31(extraout_var,bVar1) == 0) {
          FUN_0040c28c(uVar2 & 0xffff,local_10,local_c);
        }
        uVar3 = 1;
      }
    }
  }
  return uVar3;
}

