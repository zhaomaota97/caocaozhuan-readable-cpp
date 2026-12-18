/* Ghidra pseudocode, not original source. Address: 00411b50 */

undefined4 __cdecl FUN_00411b50(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  undefined3 extraout_var;
  int iVar6;
  undefined1 local_10;
  undefined1 local_c;
  
  uVar2 = FUN_004183f7(param_1,2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,4);
    if (uVar4 == 0x80000000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,4);
      if (uVar5 == 0x80000000) {
        uVar3 = 5;
      }
      else {
        bVar1 = FUN_0040b922();
        if (CONCAT31(extraout_var,bVar1) == 0) {
          uVar3 = 0;
        }
        else if (((uVar2 & 0xffff) < 0x201) ||
                ((0x3ff < (uVar2 & 0xffff) && ((uVar2 & 0xffff) < 0x403)))) {
          local_10 = (byte)uVar5;
          local_c = (byte)uVar4;
          iVar6 = FUN_0045b371(uVar2 & 0xffff,local_c,local_10);
          if (iVar6 == 0) {
            uVar3 = 0;
          }
          else {
            uVar3 = 1;
          }
        }
        else {
          uVar3 = 0;
        }
      }
    }
  }
  return uVar3;
}

