/* Ghidra pseudocode, not original source. Address: 00413c56 */

undefined4 __cdecl FUN_00413c56(void *param_1)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined3 extraout_var;
  
  uVar3 = FUN_004183f7(param_1,2);
  if ((uVar3 & 0xffff) == 0x8000) {
    uVar4 = 5;
  }
  else {
    uVar5 = FUN_004183f7(param_1,0x27);
    if ((uVar5 & 0xffff) == 0x8000) {
      uVar4 = 5;
    }
    else {
      bVar1 = FUN_0040b922();
      if (CONCAT31(extraout_var,bVar1) == 0) {
        uVar4 = 1;
      }
      else {
        bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + (uVar3 & 0xffff) * 0x48));
        if (bVar2 != 0xff) {
          FUN_00418cb0(&DAT_004b2c50 + (uint)bVar2 * 0x24,(uint)((uVar5 & 0xffff) != 0));
        }
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}

