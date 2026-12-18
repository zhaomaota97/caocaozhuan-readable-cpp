/* Ghidra pseudocode, not original source. Address: 004149f7 */

undefined4 __cdecl FUN_004149f7(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  byte local_8;
  
  uVar1 = FUN_004183f7(param_1,0x28);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x34);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,4);
      if (uVar4 == 0x80000000) {
        uVar2 = 5;
      }
      else {
        uVar1 = uVar1 & 0xffff;
        if (uVar1 == 0) {
          uVar3 = uVar3 & 0xffff;
          if (uVar3 == 0) {
            FUN_0040e1a0(&DAT_004b0770,uVar4);
          }
          else if (uVar3 == 1) {
            FUN_0040dbed(&DAT_004b0770,uVar4);
          }
          else {
            if (uVar3 != 2) {
              return 5;
            }
            FUN_0040dc23(&DAT_004b0770,uVar4);
          }
        }
        else {
          local_8 = (byte)uVar4;
          if (uVar1 == 1) {
            FUN_00418c70(&DAT_004b0770,local_8);
          }
          else if (uVar1 == 2) {
            uVar3 = uVar3 & 0xffff;
            if (uVar3 == 0) {
              if ((uVar4 & 0xff) < 0x65) {
                FUN_00418d00(&DAT_004b0770,local_8);
              }
            }
            else if (uVar3 == 1) {
              FUN_0040d2a9(&DAT_004b0770,local_8);
            }
            else if (uVar3 == 2) {
              FUN_0040d3ae(&DAT_004b0770,local_8);
            }
          }
        }
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

