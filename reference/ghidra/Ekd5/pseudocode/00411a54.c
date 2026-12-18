/* Ghidra pseudocode, not original source. Address: 00411a54 */

undefined4 __cdecl FUN_00411a54(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  undefined3 extraout_var;
  int iVar6;
  undefined4 local_8;
  
  uVar2 = FUN_004183f7(param_1,2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,2);
    if ((uVar4 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,0x26);
      local_8 = uVar5 & 0xffff;
      if ((uVar5 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else if (((uVar2 & 0xffff) == 0xffff) || ((uVar4 & 0xffff) == 0xffff)) {
        uVar3 = 0;
      }
      else {
        bVar1 = FUN_0040b922();
        if (CONCAT31(extraout_var,bVar1) == 0) {
          uVar3 = 0;
        }
        else {
          if ((uVar5 & 0xffff) == 0xffff) {
            local_8 = 0;
          }
          iVar6 = FUN_0045afca(uVar2 & 0xffff,uVar4 & 0xffff,local_8);
          if (iVar6 == 0) {
            uVar3 = 0;
          }
          else {
            uVar3 = 1;
          }
        }
      }
    }
  }
  return uVar3;
}

