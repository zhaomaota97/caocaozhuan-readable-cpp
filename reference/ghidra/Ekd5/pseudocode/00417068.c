/* Ghidra pseudocode, not original source. Address: 00417068 */

undefined4 __cdecl FUN_00417068(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined3 extraout_var;
  char local_c;
  
  uVar2 = FUN_004183f7(param_1,0x34);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,4);
    if (uVar4 == 0x80000000) {
      uVar3 = 5;
    }
    else {
      bVar1 = FUN_0040b922();
      if (((CONCAT31(extraout_var,bVar1) == 0) || ((uVar2 & 0xffff) == 0xffff)) ||
         ((uVar2 & 0xffff) == 2)) {
        uVar3 = 0;
      }
      else {
        local_c = (char)uVar4;
        if ((uVar2 & 0xffff) == 0) {
          if ((uVar4 & 0xff) <= DAT_004b3d0a + 1) {
            return 0;
          }
          DAT_004b3d0b = local_c;
        }
        else if ((uVar2 & 0xffff) == 1) {
          DAT_004b3d0b = DAT_004b3d0b + local_c;
        }
        FUN_00449eca(0x4b3d08);
        uVar3 = 1;
      }
    }
  }
  return uVar3;
}

