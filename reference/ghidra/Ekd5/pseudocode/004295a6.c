/* Ghidra pseudocode, not original source. Address: 004295a6 */

undefined4 __thiscall
FUN_004295a6(void *this,ushort param_1,ushort param_2,undefined2 param_3,short param_4,int param_5)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  undefined4 uVar4;
  ushort uVar5;
  undefined *local_8;
  
  uVar3 = FUN_004271c7(param_1,param_2,0,CONCAT22((short)((uint)this >> 0x10),param_3),param_4,1);
  if ((uVar3 & 0xffff) == 0) {
    if (param_5 == 0) {
      uVar4 = 1;
    }
    else {
      local_8 = &DAT_0049cf68;
      for (uVar5 = 0; uVar5 < 0x80; uVar5 = uVar5 + 1) {
        if (((uVar5 != DAT_0049cee4) && (uVar5 != DAT_00498078)) &&
           (uVar1 = FUN_00418e50((int)local_8), (uVar1 & 0x8000) != 0)) {
          uVar1 = FUN_0042aa20((int)local_8);
          uVar2 = FUN_0042add0((int)local_8);
          if (((((uVar1 < 0x5b) && (7 < uVar1)) &&
               ((uVar2 < 0x5b && ((7 < uVar2 && ((int)(uVar1 - 1) <= (int)(uint)param_1)))))) &&
              ((uint)param_1 < uVar1 + 2)) &&
             (((int)(uVar2 - 1) <= (int)(uint)param_2 && ((uint)param_2 < uVar2 + 2)))) {
            return 0xffff;
          }
        }
        local_8 = local_8 + 0x40;
      }
      uVar4 = 1;
    }
  }
  else {
    uVar4 = 0xffff;
  }
  return uVar4;
}

